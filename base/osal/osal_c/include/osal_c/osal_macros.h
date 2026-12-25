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

#ifndef AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MACROS_H
#define AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_MACROS_H

/**
 * Common definition of static inline for both C and C++
 */
#ifndef OSAL_STATIC_INLINE
#define OSAL_STATIC_INLINE static inline
#endif

/**
 * constexpr in C++, nothing in C: lets C++ evaluate inline helpers at compile time
 */
#ifndef OSAL_CONSTEXPR
#ifdef __cplusplus
#define OSAL_CONSTEXPR constexpr
#else
#define OSAL_CONSTEXPR
#endif
#endif

#define OSAL_UNUSED(x) ((void)(x))

#endif // AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_OSAL_MACROS_H
