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
 * Create: 2024-03-14
 * Description: provide container checkpoint command line definitions
 ******************************************************************************/
#ifndef CMD_ISULA_EXTEND_CHECKPOINT_H
#define CMD_ISULA_EXTEND_CHECKPOINT_H

#include <stdbool.h>
#include <stddef.h>

#include "client_arguments.h"
#include "command_parser.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const char g_cmd_checkpoint_desc[];
extern const char g_cmd_checkpoint_usage[];
extern struct client_arguments g_cmd_checkpoint_args;
int cmd_checkpoint_main(int argc, const char **argv);

#ifdef __cplusplus
}
#endif

#endif
