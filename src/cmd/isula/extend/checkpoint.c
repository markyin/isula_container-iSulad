/******************************************************************************
 * Copyright (c) Huawei Technologies Co., Ltd. 2019. All rights reserved.
 * iSulad licensed under the Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan PSL v2.
 * You may obtain a copy of Mulan PSL v2 at:
 *     http://license.coscl.org.cn/MulanPSL2
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FIT FOR A PARTICULAR
 * PURPOSE.
 * See the Mulan PSL v2 for more details.
 * Author: lihaocheng
 * Start: 2024-03-14
 * Description: provide container checkpoint functions
 ******************************************************************************/
#include "checkpoint.h"

#include <limits.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "utils.h"
#include "client_arguments.h"
#include "isula_libutils/log.h"
#include "isula_connect.h"
#include "connect.h"

const char g_cmd_checkpoint_desc[] = "checkpoint container";
const char g_cmd_checkpoint_usage[] = "checkpoint [OPTIONS] [ID|NAME]";

struct client_arguments g_cmd_checkpoint_args = {};

static int client_checkpoint(const struct client_arguments *args)
{
    int ret = 0;
    isula_connect_ops *ops = NULL;
    struct isula_checkpoint_request request;
    struct isula_checkpoint_response *response = NULL;
    client_connect_config_t config = { 0 };

    (void)memset(&request, 0, sizeof(request));
    response = util_common_calloc_s(sizeof(struct isula_checkpoint_response));
    if (response == NULL) {
        ERROR("Resume: Out of memory");
        return -1;
    }

    request.name = args->name;
    request.target_file = args->file;
    request.keep_running = true;
    // request.

    ops = get_connect_client_ops();
    if (ops == NULL || !ops->container.checkpoint) {
        ERROR("Unimplemented checkpoint op");
        ret = -1;
        goto out;
    }

    config = get_connect_config(args);
    ret = ops->container.checkpoint(&request, response, &config);
    if (ret != 0) {
        client_print_error(response->cc, response->server_errono, response->errmsg);
    }
out:
    // isula_checkpoint_request_free(request);
    isula_checkpoint_response_free(response);
    return ret;
}


int cmd_checkpoint_main(int argc, const char **argv)
{
    int i = 0;
    struct isula_libutils_log_config lconf = { 0 };
    isula_libutils_default_log_config(argv[0], &lconf);

    command_t cmd;
    if (client_arguments_init(&g_cmd_checkpoint_args)) {
        COMMAND_ERROR("Client arguments init failed");
        exit(ECOMMON);
    }
    g_cmd_checkpoint_args.progname = argv[0];

    struct command_option options[] = { LOG_OPTIONS(lconf) COMMON_OPTIONS(g_cmd_checkpoint_args)
        {CMD_OPT_TYPE_STRING, false, "export", 'e', &(g_cmd_checkpoint_args.file), "Export checkpoint to a file", NULL},
    };

    command_init(&cmd, options, sizeof(options) / sizeof(options[0]), argc, (const char **)argv, g_cmd_checkpoint_desc,
                 g_cmd_checkpoint_usage);
    if (command_parse_args(&cmd, &g_cmd_checkpoint_args.argc, &g_cmd_checkpoint_args.argv)) {
        exit(EINVALIDARGS);
    }

    if (isula_libutils_log_enable(&lconf)) {
        COMMAND_ERROR("Log init failed");
        exit(ECOMMON);
    }

    if (g_cmd_checkpoint_args.argc != 1) {
        COMMAND_ERROR("Checkpoint requires exactly 1 container name");
        exit(EINVALIDARGS);
    }

    if (g_cmd_checkpoint_args.file == NULL) {
        COMMAND_ERROR("Missing export file, use -e option");
        exit(EINVALIDARGS);
    }

    if (g_cmd_checkpoint_args.file[0] != '/') {
        int sret;
        char cwd[PATH_MAX] = { 0 };
        char file[PATH_MAX] = { 0 };
        if (!getcwd(cwd, sizeof(cwd))) {
            CMD_SYSERROR("Get cwd failed");
            exit(ECOMMON);
        }
        sret = snprintf(file, sizeof(file), "%s/%s", cwd, g_cmd_checkpoint_args.file);
        if (sret < 0 || (size_t)sret >= sizeof(file)) {
            COMMAND_ERROR("Filename too long");
            exit(EINVALIDARGS);
        }
        g_cmd_checkpoint_args.file = file;
    }

    g_cmd_checkpoint_args.name = g_cmd_checkpoint_args.argv[i];

    if (client_checkpoint(&g_cmd_checkpoint_args)) {
        COMMAND_ERROR("Container \"%s\" checkpoint failed", g_cmd_checkpoint_args.name);
        exit(ECOMMON);
    }

    printf("Container Checkpointed: %s\n", g_cmd_checkpoint_args.name);
    exit(EXIT_SUCCESS);
}
