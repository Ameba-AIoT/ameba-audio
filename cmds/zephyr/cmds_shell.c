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

/*
 * Zephyr shell entry points for the commands under cmds/.
 *
 * Each command source ends with the same two constructs, for example
 * cmds/aplay/aplay.c:746-752:
 *
 *     DEFINE_CMD_WRAPPER(aplay, aplay_handler, 5);     -> aplay_cmd_thread()
 *     CMD_TABLE_DATA_SECTION
 *     const COMMAND_TABLE aplay_cmd_table[] = {{ "aplay", aplay_cmd_thread }};
 *
 * On FreeRTOS the Ameba monitor walks the .cmd.table.data section and calls the
 * handler with the command name already stripped (shell_ram.c:61 passes
 * argc - 1, argv + 1). Zephyr's shell has no such section and passes
 * argv[0] = "<cmd>", so each wrapper below strips argv[0] the same way and the
 * command sources stay unmodified.
 *
 * <cmd>_cmd_thread() spawns its own worker task and returns immediately, so
 * these handlers do not block the shell.
 */
#include <errno.h>
#include <stdint.h>

#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>

#include "ameba_soc.h"

/* DEFINE_CMD_WRAPPER generates these; they are not in any header. */
#if defined(CONFIG_AMEBA_AUDIO_APLAY_CMD)
extern uint32_t aplay_cmd_thread(uint16_t argc, uint8_t *argv[]);
#endif
#if defined(CONFIG_AMEBA_AUDIO_AMIXER_CMD)
extern uint32_t amixer_cmd_thread(uint16_t argc, uint8_t *argv[]);
#endif

/* The command sources return TRUE/FALSE, not an errno. */
#define AMEBA_AUDIO_SHELL_CMD(name, thread_fn)                                                     \
	static int sh_##name(const struct shell *sh, size_t argc, char **argv)                     \
	{                                                                                          \
		ARG_UNUSED(sh);                                                                    \
		return (thread_fn((uint16_t)(argc - 1), (uint8_t **)(argv + 1)) == TRUE)            \
			       ? 0                                                                 \
			       : -EIO;                                                             \
	}

#if defined(CONFIG_AMEBA_AUDIO_APLAY_CMD)
AMEBA_AUDIO_SHELL_CMD(aplay, aplay_cmd_thread)
SHELL_CMD_REGISTER(aplay, NULL,
		   "Play a tone through AudioTrack. "
		   "e.g. aplay -r 48000 -c 2 -f 16 -F 1000 -d 5",
		   sh_aplay);
#endif

#if defined(CONFIG_AMEBA_AUDIO_AMIXER_CMD)
AMEBA_AUDIO_SHELL_CMD(amixer, amixer_cmd_thread)
SHELL_CMD_REGISTER(amixer, NULL,
		   "Volume and mute through AudioControl. "
		   "e.g. amixer -v 50. Hardware volume is unsupported here "
		   "(no codec behind the I2S port); the software volume works.",
		   sh_amixer);
#endif
