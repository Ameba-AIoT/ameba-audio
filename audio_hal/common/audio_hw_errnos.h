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

#ifndef AMEBA_AUDIO_AUDIO_HAL_COMMON_AUDIO_HW_ERRNOS_H
#define AMEBA_AUDIO_AUDIO_HAL_COMMON_AUDIO_HW_ERRNOS_H

#include <errno.h>

#include "audio_hw_compat.h"

#ifdef __cplusplus
extern "C" {
#endif

/* All error codes are negative. */
enum {
	AUDIO_HW_OK                       = 0,

	AUDIO_HW_ERR_NO_MEMORY            = -ENOMEM,
	AUDIO_HW_ERR_INVALID_OPERATION    = -EPERM,        // not allowed in the current state
	AUDIO_HW_ERR_INVALID_PARAM        = -EINVAL,
	AUDIO_HW_ERR_NOT_FOUND            = -ENOENT,
	AUDIO_HW_ERR_PERMISSION_DENIED    = -EACCES,
	AUDIO_HW_ERR_NO_INIT              = -ENODEV,       // not created or not initialized
	AUDIO_HW_ERR_ALREADY_EXISTS       = -EEXIST,
	AUDIO_HW_ERR_DEAD_OBJECT          = -EPIPE,        // the peer object is gone
	AUDIO_HW_ERR_BAD_INDEX            = -ERANGE,
	AUDIO_HW_ERR_NO_DATA              = -ENODATA,
	AUDIO_HW_ERR_WOULD_BLOCK          = -EWOULDBLOCK,
	AUDIO_HW_ERR_TIMED_OUT            = -ETIMEDOUT,
	AUDIO_HW_ERR_CANCELED             = -ECANCELED,
	AUDIO_HW_ERR_BUSY                 = -EBUSY,
	AUDIO_HW_ERR_DEADLOCK             = -EDEADLK,
	AUDIO_HW_ERR_NOT_SUPPORT          = -EOPNOTSUPP,
	AUDIO_HW_ERR_INTERNAL             = -EIO,          // failed without a more specific reason

	AUDIO_HW_ERR_UNKNOWN_ERROR        = (-2147483647 - 1), // INT32_MIN value
};

#ifdef __cplusplus
}
#endif

#endif // AMEBA_AUDIO_AUDIO_HAL_COMMON_AUDIO_HW_ERRNOS_H