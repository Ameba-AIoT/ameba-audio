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

#ifndef AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MEM_H
#define AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MEM_H

#include <stddef.h>
#include <stdlib.h>

#include "osal_c/osal_macros.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Allocate @p size bytes, uninitialized.
 *
 * @param[in] size Number of bytes.
 * @return The memory, or NULL if it could not be allocated.
 */
OSAL_STATIC_INLINE
void *osal_malloc(size_t size) {
    return malloc(size);
}

/**
 * @brief Allocate @p size bytes, zero-filled.
 *
 * @param[in] size Number of bytes.
 * @return The memory, or NULL if it could not be allocated.
 */
OSAL_STATIC_INLINE
void *osal_calloc(size_t size) {
    return calloc(1, size);
}

/**
 * @brief Resize memory from osal_malloc() / osal_calloc() / osal_realloc().
 *
 * @param[in] p    Memory to resize; NULL behaves like osal_malloc().
 * @param[in] size New size in bytes.
 * @return The resized memory, or NULL if it could not be resized (@p p is then left unchanged).
 */
OSAL_STATIC_INLINE
void *osal_realloc(void *p, size_t size) {
    return realloc(p, size);
}

/**
 * @brief Free memory from osal_malloc() / osal_calloc() / osal_realloc().
 *
 * @param[in] p Memory to free; NULL does nothing.
 */
OSAL_STATIC_INLINE
void osal_free(void *p) {
    free(p);
}

#ifdef __cplusplus
}
#endif

#endif // AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MEM_H
