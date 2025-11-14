/*
* This file is a part of the open-eBackup project.
* This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
* If a copy of the MPL was not distributed with this file, You can obtain one at
* http://mozilla.org/MPL/2.0/.
*
* Copyright (c) [2024] Huawei Technologies Co.,Ltd.
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*/
#ifndef SMARTX_DELETE_DISK_RESPONSE_H
#define SMARTX_DELETE_DISK_RESPONSE_H

#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {
    struct DeleteTaskResponseItem {
        std::string m_taskId;
        struct Data {
            std::string m_id;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        } m_data;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_taskId, task_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
        END_SERIAL_MEMEBER
    };

    struct DeleteTaskResponseResponses
    {
        std::vector<DeleteTaskResponseItem> m_responses;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };
class DeleteTaskResponse : public VirtPlugin::ResponseModel {
public:
    DeleteTaskResponse() {}
    ~DeleteTaskResponse() {}

    bool Serial()
    {
        if (m_body.empty()) {
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_taskRsp)) {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        return true;
    }

    std::string GetTaskId()
    {
        if (m_taskRsp.m_responses.empty()) {
            return "";
        }
        return m_taskRsp.m_responses[0].m_taskId;
    }

private:
DeleteTaskResponseResponses m_taskRsp;
};
};

#endif