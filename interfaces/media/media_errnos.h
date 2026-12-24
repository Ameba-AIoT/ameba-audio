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

#ifndef AMEBA_AUDIO_INTERFACES_MEDIA_MEDIA_ERRNOS_H
#define AMEBA_AUDIO_INTERFACES_MEDIA_MEDIA_ERRNOS_H

#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif

/* All error codes are negative. */
enum {
    AMEDIA_OK                       = 0,

    AMEDIA_ERR_NO_MEMORY            = -ENOMEM,
    AMEDIA_ERR_INVALID_OPERATION    = -EPERM,        // not allowed in the current state
    AMEDIA_ERR_INVALID_PARAM        = -EINVAL,
    AMEDIA_ERR_NOT_FOUND            = -ENOENT,
    AMEDIA_ERR_PERMISSION_DENIED    = -EACCES,
    AMEDIA_ERR_NO_INIT              = -ENODEV,       // not created or not initialized
    AMEDIA_ERR_ALREADY_EXISTS       = -EEXIST,
    AMEDIA_ERR_DEAD_OBJECT          = -EPIPE,        // the peer object is gone
    AMEDIA_ERR_BAD_INDEX            = -ERANGE,
    AMEDIA_ERR_NO_DATA              = -ENODATA,
    AMEDIA_ERR_WOULD_BLOCK          = -EWOULDBLOCK,
    AMEDIA_ERR_TIMED_OUT            = -ETIMEDOUT,
    AMEDIA_ERR_CANCELED             = -ECANCELED,
    AMEDIA_ERR_BUSY                 = -EBUSY,
    AMEDIA_ERR_DEADLOCK             = -EDEADLK,
    AMEDIA_ERR_NOT_SUPPORT          = -EOPNOTSUPP,
    AMEDIA_ERR_INTERNAL             = -EIO,          // failed without a more specific reason

    AMEDIA_ERR_UNKNOWN_ERROR        = (-2147483647 - 1), // INT32_MIN value
};

#ifdef __cplusplus
}
#endif

#endif // AMEBA_AUDIO_INTERFACES_MEDIA_MEDIA_ERRNOS_H
