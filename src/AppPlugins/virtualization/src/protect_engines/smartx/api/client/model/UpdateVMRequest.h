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
#ifndef SMARTX_UPDATE_VM_INFO_REQUEST_H
#define SMARTX_UPDATE_VM_INFO_REQUEST_H

#include <string>
#include "SmartXRequest.h"

namespace SmartXPlugin {
    struct VmInfoForUpdate { 
        int32_t m_vcpu;
        std::string m_ha_priority;
        bool m_ha;
        std::string m_memory_unit;
        int64_t m_memory;
        int32_t m_cpu_cores;
        int32_t m_cpu_sockets;
        std::string m_description;
        std::string m_name;
    
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vcpu, vcpu)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ha_priority, ha_priority)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ha, ha)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memory_unit, memory_unit)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memory, memory)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_cores, cpu_cores)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_sockets, cpu_sockets)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_description, description)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };
class UpdateVMRequest : public SmartXRequest {
public:
UpdateVMRequest() {}
    ~UpdateVMRequest() {}

    void SetVmId(const std::string &vmId)
    {
        m_vmId = vmId;
    }

    void SetParam(const std::string &key, const std::string &value)
    {
        m_key = key;
        m_value = value;
    }

    bool BuildBody()
    {
        if (!m_vmId.empty() && !m_key.empty() && !m_value.empty())
            m_body = "{ \"where\": { \"id\": \"" + m_vmId + "\" }, \"data\": { \""+ m_key + "\": " + m_value + " } }";
        else
            m_body = "{}";
        return true;
    }

    std::string GetVmId()
    {
        return m_vmId;
    }

private:
    std::string m_vmId;
    std::string m_key;
    std::string m_value;
};
};

#endif