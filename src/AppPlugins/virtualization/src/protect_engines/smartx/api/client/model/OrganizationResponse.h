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
#ifndef __SMARTX_ORGANIZATION_RESPONSE_H__
#define __SMARTX_ORGANIZATION_RESPONSE_H__

#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{

    // Datacenter信息结构体
    struct DatacenterInfo
    {
        std::string m_id;
        std::string m_name;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Organization信息结构体
    struct OrganizationInfo
    {
        std::vector<DatacenterInfo> m_datacenters;
        std::string m_id;
        std::string m_name;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_datacenters, datacenters)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Organization响应数组类型
    struct OrganizationInfoList {
        std::vector<OrganizationInfo> m_responses;
    
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };
    class OrganizationResponse : public VirtPlugin::ResponseModel
    {
    public:
        OrganizationResponse() {}
        ~OrganizationResponse() {}

        bool Serial()
        {
            if (m_body.empty())
            {
                return false;
            }
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_data))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            return true;
        }

        OrganizationInfoList GetOrganizationInfo()
        {
            return m_data;
        }

    private:
        OrganizationInfoList m_data;
    };
    
}
#endif