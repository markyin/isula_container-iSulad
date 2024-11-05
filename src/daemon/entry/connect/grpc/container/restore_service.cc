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
 * Description: implement grpc container restore service functions
 ******************************************************************************/
#include "restore_service.h"

void ContainerRestoreService::SetThreadName()
{
    SetOperationThreadName("ContRestore");
}

Status ContainerRestoreService::Authenticate(ServerContext *context)
{
    return AuthenticateOperation(context, "container_restore");
}

bool ContainerRestoreService::WithServiceExecutorOperator(service_executor_t *cb)
{
    return cb->container.restore != nullptr;
}

int ContainerRestoreService::FillRequestFromgRPC(const containers::RestoreRequest *request, void *contReq) 
{
    auto *tmpreq = static_cast<container_create_request *>(util_common_calloc_s(sizeof(container_create_request)));
    if (tmpreq == nullptr) {
        ERROR("Out of memory");
        return -1;
    }

    // if (!request->id().empty()) {
    //     // tmpreq->id = util_strdup_s(request->id().c_str());
    // }

    if (!request->restore_archive().empty()) {
        tmpreq->restore_archive = util_strdup_s(request->restore_archive().c_str());
        // COMMAND_ERROR("res arc: %s" , tmpreq->restore_archive);
    }
    if (!request->customconfig().empty()) {
        tmpreq->customconfig = util_strdup_s(request->customconfig().c_str());
        // COMMAND_ERROR("cus con: %s" , tmpreq->customconfig);
    }
    // tmpreq->keep_running = request->keep_running();

    *static_cast<container_create_request **>(contReq) = tmpreq;

    return 0;
}


void ContainerRestoreService::ServiceRun(service_executor_t *cb, void *containerReq, void *containerRes)
{
    (void)cb->container.restore(static_cast<container_create_request *>(containerReq),
                                   static_cast<container_create_response **>(containerRes));
}

void ContainerRestoreService::FillResponseTogRPC(void *containerRes, containers::RestoreResponse *gresponse)
{
    const container_create_response *response = static_cast<const container_create_response *>(containerRes);
        if (response == nullptr) {
        gresponse->set_cc(ISULAD_ERR_MEMOUT);
        return;
    }

    gresponse->set_cc(response->cc);
    if (response->errmsg != nullptr) {
        gresponse->set_errmsg(response->errmsg);
    }

    if (response->id != nullptr) {
        gresponse->set_id(response->id);
    }
    // ResponseToGrpc(response, gresponse);
}

void ContainerRestoreService::CleanUp(void *containerReq, void *containerRes)
{
    free_container_create_request(static_cast<container_create_request *>(containerReq));
    free_container_create_response(static_cast<container_create_response *>(containerRes));
}
