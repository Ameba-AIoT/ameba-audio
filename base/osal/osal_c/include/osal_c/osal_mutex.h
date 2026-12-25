/*
 * Copyright (c) 2026 Realtek Semiconductor Corp.
 * All rights reserved.
 *
 * Licensed under the Realtek License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License from Realtek
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MUTEX_H
#define AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MUTEX_H

#include <errno.h>

#if defined(__linux__)
#include <pthread.h>
#elif defined(__ZEPHYR__)
#include <stdbool.h>
#include <zephyr/kernel.h>
#else
#include "FreeRTOS.h"
#include "semphr.h"
#endif

#include "osal_c/osal_macros.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Mutex object, embedded by value.
 *
 * The mutex is NOT recursive: a thread must not lock a mutex it already holds.
 * On Zephyr the underlying k_mutex is recursive, so there a second
 * osal_mutex_lock() / osal_mutex_try_lock() by the owner succeeds instead of
 * blocking or failing, and osal_cond_wait() then releases only one level and
 * deadlocks. Do not rely on either behaviour.
 */
typedef struct osal_mutex_t {
#if defined(__linux__)
    pthread_mutex_t handle;
#elif defined(__ZEPHYR__)
    // k_mutex is not handle, use `ready` for check
    struct k_mutex handle;
    bool ready;
#else
    SemaphoreHandle_t handle;
#endif
} osal_mutex_t;

#define OSAL_DECLARE_MUTEX(mutex) osal_mutex_t mutex

/**
 * @brief Initialize a mutex. Must be called before any other osal_mutex_* call.
 *
 * Initializing a mutex that is already initialized is undefined.
 *
 * @param[in] mutex Mutex to initialize.
 * @return 0 on success;
 *         @c -EINVAL if @p mutex is NULL;
 *         @c -ENODEV if the kernel cannot set up the mutex object (Zephyr);
 *         @c -ENOMEM if the OS could not allocate the mutex (FreeRTOS, Linux);
 *         @c -EAGAIN if the system lacks other resources (Linux).
 */
OSAL_STATIC_INLINE int osal_mutex_init(osal_mutex_t *mutex);

/**
 * @brief Destroy a mutex initialized by osal_mutex_init().
 *
 * The mutex must not be locked. Destroying it twice fails instead of
 * releasing it twice.
 *
 * @param[in] mutex Mutex to destroy.
 * @return 0 on success;
 *         @c -EINVAL if @p mutex is NULL;
 *         @c -ENODEV if @p mutex is not initialized or already destroyed (Zephyr, FreeRTOS);
 *         @c -EBUSY if @p mutex is locked (Linux only, not detected elsewhere).
 */
OSAL_STATIC_INLINE int osal_mutex_destroy(osal_mutex_t *mutex);

/**
 * @brief Lock a mutex, blocking until it is owned by the caller.
 *
 * @param[in] mutex Mutex to lock.
 * @return 0 on success;
 *         @c -EINVAL if @p mutex is NULL;
 *         @c -ENODEV if @p mutex is not initialized (Zephyr, FreeRTOS);
 *         @c -EDEADLK if the caller already owns it (Linux error-checking mutex only);
 *         @c -ETIMEDOUT if the kernel returns without the mutex (Zephyr, FreeRTOS).
 */
OSAL_STATIC_INLINE int osal_mutex_lock(osal_mutex_t *mutex);

/**
 * @brief Try to lock a mutex without blocking.
 *
 * @param[in] mutex Mutex to lock.
 * @return 0 if the caller now owns @p mutex;
 *         @c -EBUSY if another thread holds it;
 *         @c -EINVAL if @p mutex is NULL;
 *         @c -ENODEV if @p mutex is not initialized (Zephyr, FreeRTOS).
 */
OSAL_STATIC_INLINE int osal_mutex_try_lock(osal_mutex_t *mutex);

/**
 * @brief Unlock a mutex owned by the caller.
 *
 * On FreeRTOS an unlock by a thread that does not own a locked mutex is caught
 * by the kernel's configASSERT and does not return.
 *
 * @param[in] mutex Mutex to unlock.
 * @return 0 on success;
 *         @c -EPERM if @p mutex is not locked, or is locked by
 *         another thread (Zephyr; Linux only for an error-checking mutex);
 *         @c -EINVAL if @p mutex is NULL;
 *         @c -ENODEV if @p mutex is not initialized (Zephyr, FreeRTOS).
 */
OSAL_STATIC_INLINE int osal_mutex_unlock(osal_mutex_t *mutex);

////////////////////////////////////////////////////////////////////////////////

#if defined(__linux__)

OSAL_STATIC_INLINE
int osal_mutex_init(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    return -pthread_mutex_init(&mutex->handle, NULL);
}

OSAL_STATIC_INLINE
int osal_mutex_destroy(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    return -pthread_mutex_destroy(&mutex->handle);
}

OSAL_STATIC_INLINE
int osal_mutex_lock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    return -pthread_mutex_lock(&mutex->handle);
}

OSAL_STATIC_INLINE
int osal_mutex_try_lock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    return -pthread_mutex_trylock(&mutex->handle);
}

OSAL_STATIC_INLINE
int osal_mutex_unlock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    return -pthread_mutex_unlock(&mutex->handle);
}

////////////////////////////////////////////////////////////////////////////////

#elif defined(__ZEPHYR__)

OSAL_STATIC_INLINE
int osal_mutex_init(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (k_mutex_init(&mutex->handle) != 0) return -ENODEV;
    mutex->ready = true;
    return 0;
}

OSAL_STATIC_INLINE
int osal_mutex_destroy(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->ready) return -ENODEV;
    mutex->ready = false;
    return 0;
}

OSAL_STATIC_INLINE
int osal_mutex_lock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->ready) return -ENODEV;
    return (k_mutex_lock(&mutex->handle, K_FOREVER) == 0) ? 0 : -ETIMEDOUT;
}

OSAL_STATIC_INLINE
int osal_mutex_try_lock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->ready) return -ENODEV;
    return (k_mutex_lock(&mutex->handle, K_NO_WAIT) == 0) ? 0 : -EBUSY;
}

OSAL_STATIC_INLINE
int osal_mutex_unlock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->ready) return -ENODEV;
    return (k_mutex_unlock(&mutex->handle) == 0) ? 0 : -EPERM;
}

////////////////////////////////////////////////////////////////////////////////

#else // FreeRTOS

OSAL_STATIC_INLINE
int osal_mutex_init(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    mutex->handle = xSemaphoreCreateMutex();
    return (mutex->handle) ? 0 : -ENOMEM;
}

OSAL_STATIC_INLINE
int osal_mutex_destroy(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->handle) return -ENODEV;
    vSemaphoreDelete(mutex->handle);
    mutex->handle = NULL;
    return 0;
}

OSAL_STATIC_INLINE
int osal_mutex_lock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->handle) return -ENODEV;
    return (xSemaphoreTake(mutex->handle, portMAX_DELAY) == pdTRUE) ? 0 : -ETIMEDOUT;
}

OSAL_STATIC_INLINE
int osal_mutex_try_lock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->handle) return -ENODEV;
    return (xSemaphoreTake(mutex->handle, 0) == pdTRUE) ? 0 : -EBUSY;
}

OSAL_STATIC_INLINE
int osal_mutex_unlock(osal_mutex_t *mutex) {
    if (!mutex) return -EINVAL;
    if (!mutex->handle) return -ENODEV;
    return (xSemaphoreGive(mutex->handle) == pdTRUE) ? 0 : -EPERM;
}

#endif

#ifdef __cplusplus
}
#endif

#endif // AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MUTEX_H
