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
#ifndef SMARTX_LOGIN_SUCCESS_RES_H
#define SMARTX_LOGIN_SUCCESS_RES_H

#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{
    struct LoginData
    {
        std::string m_token;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_token, token)
        END_SERIAL_MEMEBER
    };

    struct LoginSuccessResponseItem
    {
        std::string m_task_id;
        LoginData m_data;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_task_id, task_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
        END_SERIAL_MEMEBER
    };
    class LoginSuccessResponse : public VirtPlugin::ResponseModel
    {
    public:
        LoginSuccessResponse() {}
        ~LoginSuccessResponse() {}

        bool Serial()
        {
            if (m_body.empty())
            {
                return false;
            }
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_succResp))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            return true;
        }

        std::string GetTaskId()
        {
            return m_succResp.m_task_id;
        }

        std::string GetToken()
        {
            return m_succResp.m_data.m_token;
        }

    private:
        LoginSuccessResponseItem m_succResp;
    };
};

#endif