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
 * Description: provide container restore functions
 ******************************************************************************/
#include "restore.h"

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
#include "create.h"
#include "isula_container_spec.h"
// #ifdef ENABLE_NATIVE_NETWORK
// #include "utils_port.h"
// #endif

// isula_container_config_t *request_pack_custom_conf(const struct client_arguments *args);
const char g_cmd_restore_desc[] = "Restore a container from checkpoint";
const char g_cmd_restore_usage[] = "restore [OPTIONS] -i /path/to/checkpoint.tar [COMMAND]";

struct client_arguments g_cmd_restore_args = {};

static int client_restore(struct client_arguments *args)
{
    int ret = 0;
    isula_connect_ops *ops = NULL;
    struct isula_restore_request request;
    struct isula_restore_response *response = NULL;
    isula_container_config_t *container_spec = NULL;
    client_connect_config_t config = { 0 };
    // isula_host_config_t *host_spec = NULL;

    (void)memset(&request, 0, sizeof(request));
    response = util_common_calloc_s(sizeof(struct isula_restore_response));
    if (response == NULL) {
        ERROR("Resume: Out of memory");
        return -1;
    }

    request.target_file = args->file;
    container_spec = call_request_pack_custom_conf(args);
    if (container_spec == NULL) {
        ret = EINVALIDARGS;
        goto out;
    }

    if (generate_container_config(container_spec, &request.container_spec_json) != 0) {
        ret = EINVALIDARGS;
        goto out;
    }

    ops = get_connect_client_ops();
    if (ops == NULL || !ops->container.restore) {
        ERROR("Unimplemented restore op");
        ret = -1;
        goto out;
    }

    config = get_connect_config(args);
    ret = ops->container.restore(&request, response, &config);
    if (ret != 0) {
        client_print_error(response->cc, response->server_errono, response->errmsg);
        goto out;
    }

    if (response->id != NULL) {
        free(args->name);
        args->name = util_strdup_s(response->id);
    } else {
        ERROR("Container id restore failed.");
        ret = ESERVERERROR;
        goto out;
    }

    goto out;

out:
    isula_container_config_free(container_spec);
    isula_restore_response_free(response);
    return ret;
}

int cmd_restore_main(int argc, const char **argv)
{
    struct isula_libutils_log_config lconf = { 0 };
    isula_libutils_default_log_config(argv[0], &lconf);

    command_t cmd;
    if (client_arguments_init(&g_cmd_restore_args)) {
        COMMAND_ERROR("Client arguments init failed");
        exit(ECOMMON);
    }

    g_cmd_restore_args.progname = argv[0];
    struct command_option options[] = { LOG_OPTIONS(lconf) COMMON_OPTIONS(g_cmd_restore_args)
        {CMD_OPT_TYPE_STRING, false, "input", 'i', &(g_cmd_restore_args.file), "Path to checkpoint tarball", NULL},
    };

    command_init(&cmd, options, sizeof(options) / sizeof(options[0]), argc, (const char **)argv, g_cmd_restore_desc,
                 g_cmd_restore_usage);
    if (command_parse_args(&cmd, &g_cmd_restore_args.argc, &g_cmd_restore_args.argv)) {
        exit(EINVALIDARGS);
    }

    if (isula_libutils_log_enable(&lconf)) {
        COMMAND_ERROR("Log init failed");
        exit(ECOMMON);
    }

    if (g_cmd_restore_args.file == NULL) {
        COMMAND_ERROR("Missing input checkpoint file, use -i option");
        exit(EINVALIDARGS);
    }

    if (access(g_cmd_restore_args.file, F_OK) != 0) {
        COMMAND_ERROR("Checkpoint file %s doesn't exist", g_cmd_restore_args.file);
        exit(ECOMMON);
    }

    if (client_restore(&g_cmd_restore_args)) {
        COMMAND_ERROR("Container restore failed");
        exit(ECOMMON);
    }

    printf("Container Restored: %s\n", g_cmd_restore_args.name);
    exit(EXIT_SUCCESS);
}
