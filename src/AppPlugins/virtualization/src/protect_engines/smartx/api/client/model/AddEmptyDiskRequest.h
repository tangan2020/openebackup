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
#ifndef SMARTX_ADD_EMPTY_DISK_REQ_H
#define SMARTX_ADD_EMPTY_DISK_REQ_H
 
#include <string>
#include "protect_engines/smartx/common/Structs.h"
#include "SmartXRequest.h"
#include "GetVMDiskInfoResponse.h"

namespace SmartXPlugin {
class AddEmptyDiskRequest : public SmartXRequest {
public:
    AddEmptyDiskRequest() {}
    ~AddEmptyDiskRequest() {}
 
    void SetVmId(const std::string &vmId)
    {
        m_addDiskReq.m_where.m_id = vmId;
    }

    void SetMountNewCreateDiskReq(const std::string &volumeId, bool bootOrder = 1)
    {
        m_addDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_vmVolumeId = volumeId;
        m_addDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_bus = "virtio";
        m_addDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_boot = bootOrder;
    }

    int32_t GetAddDiskReqString()
    {
        std::string addDiskReqStr;
        if (!Module::JsonHelper::StructToJsonString(m_addDiskReq, m_body)) {
            ERRLOG("Convert AddDiskReq to string failed.");
            return VirtPlugin::FAILED;
        }
        return VirtPlugin::SUCCESS;
    }

    std::string GetVolumeId()
    {
        return m_addDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_vmVolumeId;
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