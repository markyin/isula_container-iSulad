/******************************************************************************
 * Copyright (c) Huawei Technologies Co., Ltd. 2022. All rights reserved.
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
 * Description: implement grpc container checkpoint service functions
 ******************************************************************************/
#include "checkpoint_service.h"

void ContainerCheckpointService::SetThreadName()
{
    SetOperationThreadName("ContCheckpoint");
}

Status ContainerCheckpointService::Authenticate(ServerContext *context)
{
    return AuthenticateOperation(context, "container_checkpoint");
}

bool ContainerCheckpointService::WithServiceExecutorOperator(service_executor_t *cb)
{
    return cb->container.checkpoint != nullptr;
}

int ContainerCheckpointService::FillRequestFromgRPC(const containers::CheckpointRequest *request, void *contReq) 
{
    auto *tmpreq = static_cast<container_checkpoint_request *>(util_common_calloc_s(sizeof(container_checkpoint_request)));
    if (tmpreq == nullptr) {
        ERROR("Out of memory");
        return -1;
    }

    if (!request->id().empty()) {
        tmpreq->id = util_strdup_s(request->id().c_str());
    }

    if (!request->target_file().empty()) {
        tmpreq->target_file = util_strdup_s(request->target_file().c_str());
    }

    tmpreq->keep_running = request->keep_running();

    *static_cast<container_checkpoint_request **>(contReq) = tmpreq;

    return 0;
}


void ContainerCheckpointService::ServiceRun(service_executor_t *cb, void *containerReq, void *containerRes)
{
    (void)cb->container.checkpoint(static_cast<container_checkpoint_request *>(containerReq),
                                   static_cast<container_checkpoint_response **>(containerRes));
}

void ContainerCheckpointService::FillResponseTogRPC(void *containerRes, containers::CheckpointResponse *gresponse)
{
    const container_checkpoint_response *response = static_cast<const container_checkpoint_response *>(containerRes);

    // Assuming you have a function named ResponseToGrpc for converting container_checkpoint_response to gRPC response
    ResponseToGrpc(response, gresponse);
}

void ContainerCheckpointService::CleanUp(void *containerReq, void *containerRes)
{
    free_container_checkpoint_request(static_cast<container_checkpoint_request *>(containerReq));
    free_container_checkpoint_response(static_cast<container_checkpoint_response *>(containerRes));
}
