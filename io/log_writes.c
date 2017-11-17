/*
 * Copyright (c) 2017 Intel Corporation.
 * All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it would be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write the Free Software Foundation,
 * Inc.,  51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "platform_defs.h"
#include "command.h"
#include "init.h"

static cmdinfo_t log_writes_cmd;

static int
mark_log(char *device, char *mark)
{
	char command[256];

	snprintf(command, 256, "dmsetup message %s 0 mark %s",
			device, mark);

	return system(command);
}

static int
log_writes_f(
	int			argc,
	char			**argv)
{
	char *device = NULL;
	char *mark = NULL;
	int c;

	while ((c = getopt(argc, argv, "d:m:")) != EOF) {
		switch (c) {
		case 'd':
			device = optarg;
			break;
		case 'm':
			mark = optarg;
			break;
		default:
			return command_usage(&log_writes_cmd);
		}
	}

	if (device == NULL || mark == NULL)
		return command_usage(&log_writes_cmd);

	return mark_log(device, mark);
}

void
log_writes_init(void)
{
	log_writes_cmd.name = "log_writes";
	log_writes_cmd.altname = "lw";
	log_writes_cmd.cfunc = log_writes_f;
	log_writes_cmd.flags = CMD_NOMAP_OK | CMD_NOFILE_OK | CMD_FOREIGN_OK;
	log_writes_cmd.argmin = 0;
	log_writes_cmd.argmax = -1;
	log_writes_cmd.args = _("-d device -m mark");
	log_writes_cmd.oneline =
		_("uses dmsetup to interact with the dm-log-writes module");

	add_command(&log_writes_cmd);
}
