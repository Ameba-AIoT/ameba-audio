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

#ifndef AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_CONDITION_H
#define AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_CONDITION_H

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>

#if defined(__linux__)
#include <pthread.h>
#elif defined(__ZEPHYR__)
#include <zephyr/kernel.h>
#endif

#include "osal_c/osal_macros.h"
#include "osal_c/osal_mutex.h"

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(__linux__) && !defined(__ZEPHYR__)
/** Maximum number of threads that can wait on one condition at a time (FreeRTOS). */
#define OSAL_COND_MAX_WAITERS 4
#endif

/**
 * @brief Condition variable, embedded by value.
 *
 * Always used together with an osal_mutex_t that protects the waited-for state.
 * Wake-ups may be spurious, so wait in a loop that re-checks that state.
 */
typedef struct osal_cond_t {
#if defined(__linux__)
    pthread_cond_t handle;
#elif defined(__ZEPHYR__)
    struct k_condvar handle;
#else
    void *xTasksWaiting[OSAL_COND_MAX_WAITERS];
#endif
} osal_cond_t;

#if defined(__linux__) || defined(__ZEPHYR__)
#define OSAL_COND_API OSAL_STATIC_INLINE
#else
#define OSAL_COND_API
#endif

/**
 * @brief Initialize a condition variable. Must be called before any other osal_cond_* call.
 *
 * @param[in] cond Condition variable to initialize.
 * @return 0 on success;
 *         @c -EINVAL if @p cond is NULL;
 *         @c -ENODEV if the kernel cannot set up the object (Zephyr);
 *         @c -ENOMEM or @c -EAGAIN if the system lacks resources (Linux).
 */
OSAL_COND_API int osal_cond_init(osal_cond_t *cond);

/**
 * @brief Destroy a condition variable initialized by osal_cond_init().
 *
 * No thread may be waiting on it.
 *
 * @param[in] cond Condition variable to destroy.
 * @return 0 on success;
 *         @c -EINVAL if @p cond is NULL;
 *         @c -EBUSY if a thread is waiting on it (Linux only, not detected elsewhere).
 */
OSAL_COND_API int osal_cond_destroy(osal_cond_t *cond);

/**
 * @brief Wait on a condition variable without a timeout.
 *
 * Atomically releases @p mutex, which the caller must hold, and blocks until
 * signalled. When the function returns, for any result, the caller holds
 * @p mutex exactly as it did before the call.
 *
 * @param[in] cond  Condition variable to wait on.
 * @param[in] mutex Mutex held by the caller.
 * @return 0 when woken;
 *         @c -EINVAL if @p cond or @p mutex is NULL;
 *         @c -EBUSY if @c OSAL_COND_MAX_WAITERS threads already wait on @p cond
 *         (FreeRTOS only; returns at once, @p mutex still held);
 *         @c -EPERM if the caller does not hold @p mutex (Linux error-checking
 *         mutex and FreeRTOS; returns at once without waiting).
 */
OSAL_COND_API int osal_cond_wait(osal_cond_t *cond, osal_mutex_t *mutex);

/**
 * @brief Wait on a condition variable for at most @p usec microseconds.
 *
 * Same as osal_cond_wait(), with a timeout; on a timeout too, the caller holds
 * @p mutex again when the function returns. FreeRTOS rounds @p usec down to
 * whole ticks, with a minimum of one tick.
 *
 * @param[in] cond  Condition variable to wait on.
 * @param[in] mutex Mutex held by the caller.
 * @param[in] usec  Timeout in microseconds; negative waits forever.
 * @return 0 when woken;
 *         @c -ETIMEDOUT if @p usec elapsed first;
 *         @c -EINVAL if @p cond or @p mutex is NULL;
 *         @c -EBUSY if @c OSAL_COND_MAX_WAITERS threads already wait on @p cond
 *         (FreeRTOS only; returns at once, @p mutex still held);
 *         @c -EPERM if the caller does not hold @p mutex (Linux error-checking
 *         mutex and FreeRTOS; returns at once without waiting).
 */
OSAL_COND_API int osal_cond_wait_relative(osal_cond_t *cond, osal_mutex_t *mutex, int64_t usec);

/**
 * @brief Wake one thread waiting on a condition variable.
 *
 * Does nothing if no thread is waiting. On FreeRTOS the highest-priority waiter
 * is woken.
 *
 * @param[in] cond Condition variable to signal.
 * @return 0 on success;
 *         @c -EINVAL if @p cond is NULL;
 *         @c -ENODEV if the kernel rejects the object (Zephyr).
 */
OSAL_COND_API int osal_cond_signal(osal_cond_t *cond);

/**
 * @brief Wake every thread waiting on a condition variable.
 *
 * Does nothing if no thread is waiting.
 *
 * @param[in] cond Condition variable to broadcast.
 * @return 0 on success;
 *         @c -EINVAL if @p cond is NULL.
 */
OSAL_COND_API int osal_cond_broadcast(osal_cond_t *cond);

////////////////////////////////////////////////////////////////////////////////

#if defined(__linux__)

OSAL_STATIC_INLINE
int osal_cond_init(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    pthread_condattr_t attr;
    int ret = pthread_condattr_init(&attr);
    if (ret != 0) return -ret;
    ret = pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
    if (ret == 0) ret = pthread_cond_init(&cond->handle, &attr);
    pthread_condattr_destroy(&attr);
    return -ret;
}

OSAL_STATIC_INLINE
int osal_cond_destroy(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    return -pthread_cond_destroy(&cond->handle);
}

OSAL_STATIC_INLINE
int osal_cond_wait(osal_cond_t *cond, osal_mutex_t *mutex) {
    if (!cond || !mutex) return -EINVAL;
    return -pthread_cond_wait(&cond->handle, &mutex->handle);
}

OSAL_STATIC_INLINE
int osal_cond_wait_relative(osal_cond_t *cond, osal_mutex_t *mutex, int64_t usec) {
    if (!cond || !mutex) return -EINVAL;

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    // On 32-bit devices, tv_sec is 32-bit, but `reltime` is 64-bit.
    int64_t reltime_sec = usec / 1000000;

    ts.tv_nsec += (long)((usec % 1000000) * 1000);
    if (reltime_sec < INT64_MAX && ts.tv_nsec >= 1000000000) {
        ts.tv_nsec -= 1000000000;
        ++reltime_sec;
    }

    int64_t time_sec = ts.tv_sec;
    if (time_sec > INT64_MAX - reltime_sec) {
        time_sec = INT64_MAX;
    } else {
        time_sec += reltime_sec;
    }

    ts.tv_sec = (time_sec > LONG_MAX) ? LONG_MAX : (long)time_sec;

    return -pthread_cond_timedwait(&cond->handle, &mutex->handle, &ts);
}

OSAL_STATIC_INLINE
int osal_cond_signal(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    return -pthread_cond_signal(&cond->handle);
}

OSAL_STATIC_INLINE
int osal_cond_broadcast(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    return -pthread_cond_broadcast(&cond->handle);
}

////////////////////////////////////////////////////////////////////////////////

#elif defined(__ZEPHYR__)

OSAL_STATIC_INLINE
int osal_cond_init(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    return (k_condvar_init(&cond->handle) == 0) ? 0 : -ENODEV;
}

OSAL_STATIC_INLINE
int osal_cond_destroy(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    // k_condvar owns no resources to release
    return 0;
}

OSAL_STATIC_INLINE
int osal_cond_wait_relative(osal_cond_t *cond, osal_mutex_t *mutex, int64_t usec) {
    if (!cond || !mutex) return -EINVAL;
    k_timeout_t timeout = (usec < 0) ? K_FOREVER : K_USEC(usec);
    // 0: woken; -EAGAIN: timed out. The kernel holds the mutex again in both cases.
    return (k_condvar_wait(&cond->handle, &mutex->handle, timeout) == 0) ? 0 : -ETIMEDOUT;
}

OSAL_STATIC_INLINE
int osal_cond_wait(osal_cond_t *cond, osal_mutex_t *mutex) {
    return osal_cond_wait_relative(cond, mutex, -1);
}

OSAL_STATIC_INLINE
int osal_cond_signal(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    return (k_condvar_signal(&cond->handle) == 0) ? 0 : -ENODEV;
}

OSAL_STATIC_INLINE
int osal_cond_broadcast(osal_cond_t *cond) {
    if (!cond) return -EINVAL;
    // returns the number of threads woken, never negative
    k_condvar_broadcast(&cond->handle);
    return 0;
}

#endif

#ifdef __cplusplus
}
#endif

#undef OSAL_COND_API

#endif // AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_CONDITION_H
