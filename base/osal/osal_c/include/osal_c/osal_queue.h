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

#ifndef AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_QUEUE_H
#define AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_QUEUE_H

#include <errno.h>
#include <stddef.h>
#include <stdint.h>

#if defined(__ZEPHYR__)
#include <zephyr/kernel.h>
#elif !defined(__linux__)
#include "FreeRTOS.h"
#include "queue.h"
#endif

#include "osal_c/osal_macros.h"
#include "osal_c/osal_mem.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Timeouts of osal_queue_send() / osal_queue_receive(), besides a time in milliseconds. */
#define OSAL_QUEUE_NO_WAIT   0u          /**< Return at once. */
#define OSAL_QUEUE_FOREVER   UINT32_MAX  /**< Wait without a timeout. */

/**
 * @brief Message queue handle, NULL when invalid.
 *
 * A FIFO of fixed-size messages, copied in and out by value. Any number of
 * threads can send and receive. Not for use from an interrupt.
 */
typedef struct osal_queue *osal_queue_t;

#if defined(__linux__)
#define OSAL_QUEUE_API
#else
#define OSAL_QUEUE_API OSAL_STATIC_INLINE
#endif

/**
 * @brief Create a message queue.
 *
 * The message size comes first, then the number of messages.
 *
 * @param[out] queue    The queue, to be released by osal_queue_destroy(). Valid only on success.
 * @param[in]  msg_size Size of each message in bytes.
 * @param[in]  max_msgs Number of messages the queue can hold.
 * @return 0 on success;
 *         @c -EINVAL if @p queue is NULL, or a size is 0 or too large;
 *         @c -ENOMEM if the memory could not be allocated;
 *         @c -EAGAIN if the system lacks other resources (Linux).
 */
OSAL_QUEUE_API int osal_queue_create(osal_queue_t *queue, size_t msg_size, uint32_t max_msgs);

/**
 * @brief Destroy a queue created by osal_queue_create(), dropping the messages left in it.
 *
 * No thread may be waiting on it.
 *
 * @param[in] queue Queue to destroy.
 * @return 0 on success;
 *         @c -EINVAL if @p queue is NULL;
 *         @c -EBUSY if a thread is waiting on it, the queue is then kept
 *         (Zephyr only, not detected elsewhere).
 */
OSAL_QUEUE_API int osal_queue_destroy(osal_queue_t queue);

/**
 * @brief Copy a message to the tail of a queue.
 *
 * @param[in] queue      Queue to send to.
 * @param[in] msg        Message to copy, @c msg_size bytes.
 * @param[in] timeout_ms Time to wait for room in milliseconds; @c OSAL_QUEUE_NO_WAIT does not wait,
 *                       @c OSAL_QUEUE_FOREVER waits forever.
 * @return 0 on success;
 *         @c -EAGAIN if the queue is full and @p timeout_ms is @c OSAL_QUEUE_NO_WAIT;
 *         @c -ETIMEDOUT if the queue is still full after @p timeout_ms;
 *         @c -EINVAL if @p queue or @p msg is NULL.
 */
OSAL_QUEUE_API int osal_queue_send(osal_queue_t queue, const void *msg, uint32_t timeout_ms);

/**
 * @brief Take the message at the head of a queue.
 *
 * @param[in]  queue      Queue to receive from.
 * @param[out] msg        Buffer for the message, @c msg_size bytes.
 * @param[in]  timeout_ms Time to wait for a message in milliseconds; @c OSAL_QUEUE_NO_WAIT does not wait,
 *                        @c OSAL_QUEUE_FOREVER waits forever.
 * @return 0 on success;
 *         @c -EAGAIN if the queue is empty and @p timeout_ms is @c OSAL_QUEUE_NO_WAIT;
 *         @c -ETIMEDOUT if the queue is still empty after @p timeout_ms;
 *         @c -EINVAL if @p queue or @p msg is NULL.
 */
OSAL_QUEUE_API int osal_queue_receive(osal_queue_t queue, void *msg, uint32_t timeout_ms);

/**
 * @brief Get the number of messages in a queue.
 *
 * @param[in] queue Queue to query.
 * @return The number of messages; 0 if @p queue is NULL.
 */
OSAL_QUEUE_API uint32_t osal_queue_count(osal_queue_t queue);

////////////////////////////////////////////////////////////////////////////////

// Linux: see posix/osal_queue.c

#if defined(__ZEPHYR__)

// The ring buffer follows in the same memory block.
struct osal_queue {
    struct k_msgq handle;
};

OSAL_STATIC_INLINE
int osal_queue_create(osal_queue_t *queue, size_t msg_size, uint32_t max_msgs) {
    if (!queue || !msg_size || !max_msgs) return -EINVAL;
    if (max_msgs > (SIZE_MAX - sizeof(struct osal_queue)) / msg_size) return -EINVAL;
    osal_queue_t q = (osal_queue_t)osal_malloc(sizeof(*q) + msg_size * max_msgs);
    if (!q) return -ENOMEM;
    k_msgq_init(&q->handle, (char *)(q + 1), msg_size, max_msgs);
    *queue = q;
    return 0;
}

OSAL_STATIC_INLINE
int osal_queue_destroy(osal_queue_t queue) {
    if (!queue) return -EINVAL;
    // -EBUSY: a thread is still in the kernel wait queue inside this block
    if (k_msgq_cleanup(&queue->handle) != 0) return -EBUSY;
    osal_free(queue);
    return 0;
}

OSAL_STATIC_INLINE
int osal_queue_send(osal_queue_t queue, const void *msg, uint32_t timeout_ms) {
    if (!queue || !msg) return -EINVAL;
    k_timeout_t timeout = (timeout_ms == OSAL_QUEUE_FOREVER) ? K_FOREVER : K_MSEC(timeout_ms);
    if (k_msgq_put(&queue->handle, msg, timeout) == 0) return 0;
    return timeout_ms ? -ETIMEDOUT : -EAGAIN;
}

OSAL_STATIC_INLINE
int osal_queue_receive(osal_queue_t queue, void *msg, uint32_t timeout_ms) {
    if (!queue || !msg) return -EINVAL;
    k_timeout_t timeout = (timeout_ms == OSAL_QUEUE_FOREVER) ? K_FOREVER : K_MSEC(timeout_ms);
    if (k_msgq_get(&queue->handle, msg, timeout) == 0) return 0;
    return timeout_ms ? -ETIMEDOUT : -EAGAIN;
}

OSAL_STATIC_INLINE
uint32_t osal_queue_count(osal_queue_t queue) {
    return queue ? k_msgq_num_used_get(&queue->handle) : 0;
}

////////////////////////////////////////////////////////////////////////////////

#elif !defined(__linux__) // FreeRTOS

// osal_queue_t is the QueueHandle_t itself, struct osal_queue is never defined.

OSAL_STATIC_INLINE
TickType_t osal_queue_ticks(uint32_t timeout_ms) {
    if (timeout_ms == OSAL_QUEUE_FOREVER) return portMAX_DELAY;
    // 64-bit: pdMS_TO_TICKS() overflows after 71 minutes on FreeRTOS v10
    TickType_t ticks = (TickType_t)((uint64_t)timeout_ms * configTICK_RATE_HZ / 1000);
    return (ticks == 0 && timeout_ms > 0) ? 1 : ticks;
}

OSAL_STATIC_INLINE
int osal_queue_create(osal_queue_t *queue, size_t msg_size, uint32_t max_msgs) {
    if (!queue || !msg_size || !max_msgs) return -EINVAL;
    // xQueueCreate() asserts on an overflow instead of failing
    if (max_msgs > (SIZE_MAX - sizeof(StaticQueue_t)) / msg_size) return -EINVAL;
    *queue = (osal_queue_t)xQueueCreate(max_msgs, msg_size);
    return *queue ? 0 : -ENOMEM;
}

OSAL_STATIC_INLINE
int osal_queue_destroy(osal_queue_t queue) {
    if (!queue) return -EINVAL;
    vQueueDelete((QueueHandle_t)queue);
    return 0;
}

OSAL_STATIC_INLINE
int osal_queue_send(osal_queue_t queue, const void *msg, uint32_t timeout_ms) {
    if (!queue || !msg) return -EINVAL;
    if (xQueueSendToBack((QueueHandle_t)queue, msg, osal_queue_ticks(timeout_ms)) == pdTRUE) return 0;
    return timeout_ms ? -ETIMEDOUT : -EAGAIN;
}

OSAL_STATIC_INLINE
int osal_queue_receive(osal_queue_t queue, void *msg, uint32_t timeout_ms) {
    if (!queue || !msg) return -EINVAL;
    if (xQueueReceive((QueueHandle_t)queue, msg, osal_queue_ticks(timeout_ms)) == pdTRUE) return 0;
    return timeout_ms ? -ETIMEDOUT : -EAGAIN;
}

OSAL_STATIC_INLINE
uint32_t osal_queue_count(osal_queue_t queue) {
    return queue ? (uint32_t)uxQueueMessagesWaiting((QueueHandle_t)queue) : 0;
}

#endif

#ifdef __cplusplus
}
#endif

#endif // AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_QUEUE_H
