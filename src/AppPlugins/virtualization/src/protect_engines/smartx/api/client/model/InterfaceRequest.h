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
#ifndef __SMARTX_INTERFACE_REQUEST__
#define __SMARTX_INTERFACE_REQUEST__

#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {
struct InterfaceReq {
    struct WHERE
    {
        std::string id;
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER(id)
        END_SERIAL_MEMEBER
    } where;

    struct DATA
    {
        int32_t nic_index;
        bool enabled;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER(nic_index)
        SERIAL_MEMEBER(enabled)
        END_SERIAL_MEMEBER
    } data;
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER(where)
    SERIAL_MEMEBER(data)
    END_SERIAL_MEMEBER
};

class InterfaceRequest : public SmartXRequest {
public:
    InterfaceRequest() {};
    ~InterfaceRequest() {};

    void SetInterfaceReq(const std::string &vmId, const int32_t &nicIndex, const bool &isEnabled)
    {
        m_interface.data.nic_index = nicIndex;
        m_interface.data.enabled = isEnabled;
        m_interface.where.id = vmId;
    }

    int32_t BuildBody()
        {
            Json::Value itemValue;
            if (!Module::JsonHelper::StructToJsonValue(m_interface, itemValue))
            {
                ERRLOG("Convert InterfaceRequest to json string failed!");
                return VirtPlugin::FAILED;
            }
            
            Json::FastWriter writer;
            m_body = writer.write(itemValue);
            DBGLOG("Convert InterfaceRequest to json string: --[ %s ]--", m_body.c_str());
            return VirtPlugin::SUCCESS;
        }

private:
    InterfaceReq m_interface;
};
};
#endif