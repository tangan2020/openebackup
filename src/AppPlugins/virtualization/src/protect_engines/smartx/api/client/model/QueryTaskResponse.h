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
#ifndef SMARTX_QUERY_TASK_RESPONSE_H
#define SMARTX_QUERY_TASK_RESPONSE_H

#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {


    struct QueryTaskResponseItem {
        struct Args {
            // args字段，可根据需要添加具体字段
            BEGIN_SERIAL_MEMEBER
            // 根据实际需要添加参数字段
            END_SERIAL_MEMEBER
        } m_args;
        
        struct Cluster {
            std::string m_id;
            std::string m_name;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_cluster;
        
        std::string m_description;
        std::string m_errorCode;
        std::string m_errorMessage;
        std::string m_finishedAt;
        std::string m_id;
        bool m_internal;
        std::string m_key;
        std::string m_localCreatedAt;
        int32_t m_progress;
        std::string m_resourceId;
        std::string m_resourceMutation;
        std::string m_resourceRollbackError;
        int32_t m_resourceRollbackRetryCount;
        bool m_resourceRollbacked;
        std::string m_resourceType;
        std::string m_snapshot;
        std::string m_startedAt;
        std::string m_status;
        
        struct Step {
            int32_t m_current;
            bool m_finished;
            std::string m_key;
            int32_t m_perSecond;
            int32_t m_total;
            std::string m_unit;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_current, current)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_finished, finished)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_perSecond, per_second)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total, total)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_unit, unit)
            END_SERIAL_MEMEBER
        };
        std::vector<Step> m_steps;
        
        std::string m_type;
        
        struct User {
            std::string m_id;
            std::string m_name;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_user;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_args, args)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster, cluster)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_description, description)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_errorCode, error_code)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_errorMessage, error_message)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_finishedAt, finished_at)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_internal, internal)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localCreatedAt, local_created_at)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_progress, progress)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resourceId, resource_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resourceMutation, resource_mutation)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resourceRollbackError, resource_rollback_error)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resourceRollbackRetryCount, resource_rollback_retry_count)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resourceRollbacked, resource_rollbacked)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resourceType, resource_type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshot, snapshot)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_startedAt, started_at)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_steps, steps)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_user, user)
        END_SERIAL_MEMEBER
    };
    

    struct SmartXQueryTaskResponses {
        std::vector<QueryTaskResponseItem> m_responses;
    
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };

class QueryTaskResponse : public VirtPlugin::ResponseModel {
public:
    QueryTaskResponse() {}
    ~QueryTaskResponse() {}

    bool Serial()
    {
        if (m_body.empty()) {
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_taskInfo)) {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        return true;
    }

    

    SmartXQueryTaskResponses& GetInfo()
    {
        return m_taskInfo;
    }

    std::string GetTaskDescription()
    {
        return m_taskInfo.m_responses[0].m_description;
    }

    int32_t GetTaskStatus()
    {
        if (m_taskInfo.m_responses[0].m_status == "EXECUTING") {
            return static_cast<int32_t>(SmartXTaskStatus::SMARTX_TASK_EXECUTING); // 任务执行中
        } else if (m_taskInfo.m_responses[0].m_status == "PENDING") {
            return static_cast<int32_t>(SmartXTaskStatus::SMARTX_TASK_PENDING); // 任务排队中
        } else if (m_taskInfo.m_responses[0].m_status == "SUCCESSED") {
            return static_cast<int32_t>(SmartXTaskStatus::SMARTX_TASK_SUCCESSED); // 任务成功
        } else if (m_taskInfo.m_responses[0].m_status == "FAILED") {
            return static_cast<int32_t>(SmartXTaskStatus::SMARTX_TASK_FAILED); // 任务失败
        } else {
            return 0; // 未知状态
        }
    }

    std::string GetTaskStepDesc()
    {
        if (!m_taskInfo.m_responses[0].m_steps.empty()) {
            return m_taskInfo.m_responses[0].m_steps[0].m_key + (m_taskInfo.m_responses[0].m_steps.back().m_finished ? "(Finished)" : "(Unfinished)");
        }
        return "No Steps Info";
    }

    std::string GetErrString()
    {
        if (m_taskInfo.m_responses.empty())
        {
            return "No Task Info";
        }
        return m_taskInfo.m_responses[0].m_errorMessage;
    }

private:
SmartXQueryTaskResponses m_taskInfo;
};
};

#endif