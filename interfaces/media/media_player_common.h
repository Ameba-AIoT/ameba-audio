/*
 * Copyright (c) 2021 Realtek, LLC.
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

/**
 * @addtogroup Media
 * @{
 *
 * @brief Declares constants and enums for media framework.
 *
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file media_player_common.h
 *
 * @brief Provides status, errors, info variables for media framework.
 *
 *
 * @since 1.0
 * @version 1.0
 */

#ifndef AMEBA_FWK_MEDIA_PLAYBACK_MEDIA_MEDIA_PLAYER_COMMON_H
#define AMEBA_FWK_MEDIA_PLAYBACK_MEDIA_MEDIA_PLAYER_COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines all the player states.
 *
 * @since 1.0
 * @version 1.0
 */
enum MediaPlayerStates {
    /** Used to indicate an idle state */
    MEDIA_PLAYER_IDLE = 0,
    /** Used to indicate player is preparing */
    MEDIA_PLAYER_PREPARING = 1,
    /** Used to indicate player prepared */
    MEDIA_PLAYER_PREPARED = 2,
    /** Used to indicate player started */
    MEDIA_PLAYER_STARTED = 3,
    /** Used to indicate player paused */
    MEDIA_PLAYER_PAUSED = 4,
    /** Used to indicate player stopped */
    MEDIA_PLAYER_STOPPED = 5,
    /** Used to indicate player completed */
    MEDIA_PLAYER_PLAYBACK_COMPLETE = 6,
    /** Used to indicate seek player completed */
    MEDIA_PLAYER_REWIND_COMPLETE = 7,
    /** Used to indicate player error */
    MEDIA_PLAYER_ERROR = 8,
};

/**
 * @brief Defines the player errors.
 *
 * @since 1.0
 * @version 1.0
 */
enum MediaPlayerErrors {
    /** Used to indicate a player error */
    MEDIA_PLAYER_ERROR_UNKNOWN = 0,
};

/**
 * @brief Defines the extra information of a player.
 *
 * @since 1.0
 * @version 1.0
 */
enum MediaPlayerInfos {
    /** Player is temporarily pausing playback internally in order to buffer more data. */
    MEDIA_PLAYER_INFO_BUFFERING_START = 0,
    /** Player is resuming playback after filling buffers. */
    MEDIA_PLAYER_INFO_BUFFERING_END = 1,
    /** Player buffered data percentage update. */
    MEDIA_PLAYER_INFO_BUFFERING_INFO_UPDATE = 2,
    /** The media is not seekable (e.g live stream). */
    MEDIA_PLAYER_INFO_NOT_REWINDABLE = 3,
};

/**
 * @brief Defines the global config keys of MediaPlayer_SetConfig(), all values are int32_t.
 *
 * @since 1.0
 * @version 1.0
 */
enum MediaPlayerConfigKey {
    /** Extractor probe mode, 0: normal probe; 1: fast probe. */
    MEDIA_PLAYER_CONFIG_PROBE_MODE = 0,
    /** Streaming playback starts when buffered audio reaches this duration, in ms. */
    MEDIA_PLAYER_CONFIG_BUFFERING_INITIAL_MS = 1,
    /** Streaming playback resumes from buffering when buffered audio reaches this duration, in ms. */
    MEDIA_PLAYER_CONFIG_BUFFERING_RESUME_MS = 2,
    /** Max buffered audio duration of streaming, in ms; must be larger than the two above. */
    MEDIA_PLAYER_CONFIG_MAX_BUFFER_DURATION_MS = 3,
    /** HTTP download buffer size in bytes, halved until it can be allocated. */
    MEDIA_PLAYER_CONFIG_HTTP_BUFFER_SIZE = 4,
    /** HTTP prepare timeout (connect and get the response header), in ms; prepare fails after it. */
    MEDIA_PLAYER_CONFIG_HTTP_PREPARE_TIMEOUT_MS = 5,
    /** HTTP socket connect timeout, in ms. */
    MEDIA_PLAYER_CONFIG_HTTP_CONNECT_TIMEOUT_MS = 6,
    /** HTTP socket send timeout, in ms; do not set it too small. */
    MEDIA_PLAYER_CONFIG_HTTP_SEND_TIMEOUT_MS = 7,
    /** HTTP socket receive timeout, in ms; do not set it too small. */
    MEDIA_PLAYER_CONFIG_HTTP_RECV_TIMEOUT_MS = 8,
    /** How long a read waits for HTTP data before failing, in ms. */
    MEDIA_PLAYER_CONFIG_HTTP_READ_RETRY_MS = 9,

    MEDIA_PLAYER_CONFIG_MAX,
};

#ifdef __cplusplus
}
#endif

#endif // AMEBA_FWK_MEDIA_PLAYBACK_MEDIA_MEDIA_PLAYER_COMMON_H
/** @} */