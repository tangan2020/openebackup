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
#ifndef SMARTX_ADD_DISK_REQ_H
#define SMARTX_ADD_DISK_REQ_H
 
#include <string>
#include "protect_engines/smartx/common/Structs.h"
#include "SmartXRequest.h"

namespace SmartXPlugin {
class AddDiskRequest : public SmartXRequest {
public:
    AddDiskRequest() {}
    ~AddDiskRequest() {}
 
    void SetVmId(const std::string &vmId)
    {
        m_addDiskReq.m_where.m_id = vmId;
    }

    void AddMountNewCreateDiskReq(const std::string &name, int64_t size, std::string bus, int32_t boot)
    {
        MountNewCreateDisksParams paras;
        paras.m_vm_volume.m_name = name;
        paras.m_vm_volume.m_size = size;
        //---TODO: set bus type and boot---
        paras.m_bus = bus;        
        paras.m_boot = boot;
        m_addDiskReq.m_data.m_vmDisks.m_mountNewCreateDisks.push_back(paras);
    }

    void AddMountDiskReq(const std::string &vmVolumeId, const std::string &bus, int32_t boot)
    {
        MountDisksParams paras;
        paras.m_vm_volume_id = vmVolumeId;
        paras.m_bus = bus;
        paras.m_boot = boot;
        m_addDiskReq.m_data.m_vmDisks.m_mountDisks.push_back(paras);
    }

    int32_t GetAddDiskReqString()
    {
        if (!Module::JsonHelper::StructToJsonString(m_addDiskReq, m_body)) {
            ERRLOG("Convert AddDiskReq to string failed.");
            return VirtPlugin::FAILED;
        }
        return VirtPlugin::SUCCESS;
    }

    std::string GetVolumeId()
    {
        return m_addDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_vm_volume_id;
    }
    std::string GetVmId()
    {
        return m_addDiskReq.m_where.m_id;
    }

private:
    AddVmDiskRequest m_addDiskReq;
};
};
 
#endif