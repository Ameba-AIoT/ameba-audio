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

#ifndef AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_COMPAT_H
#define AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_COMPAT_H

#if !defined(__linux__)

#include <limits.h>
#include <stdint.h>

#ifndef __ICCARM__
#include <machine/endian.h>
#endif

/* off64_t must be 64-bit; newlib off_t is only 32-bit */
typedef int64_t off64_t;

#ifndef SSIZE_MAX
#define SSIZE_MAX INT_MAX // Assume 32bit system
#endif

#ifndef ntohl
#define ntohl(x)  __ntohl(x)
#endif

#ifndef htonl
#define htonl(x)  __htonl(x)
#endif

#ifndef ntohs
#define ntohs(x)  __ntohs(x)
#endif

#ifndef htons
#define htons(x)  __htons(x)
#endif

#define typeof(x) __typeof(x)

#endif

#endif // AMEBA_BASE_OSAL_OSAL_C_INCLUDE_OSAL_C_OSAL_COMPAT_H
