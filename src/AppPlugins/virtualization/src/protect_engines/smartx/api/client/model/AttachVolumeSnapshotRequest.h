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
#ifndef SMARTX_ATTACH_VOLUME_SNAPSHOT_DISK_REQ_H
#define SMARTX_ATTACH_VOLUME_SNAPSHOT_DISK_REQ_H
 
#include <string>
#include "SmartXRequest.h"
#include "common/Structs.h"

namespace SmartXPlugin {


class AttachVolumeSnapshotRequest : public SmartXRequest {
public:
    AttachVolumeSnapshotRequest() {}
    ~AttachVolumeSnapshotRequest() {}
 
    void SetVmId(const std::string &vmId)
    {
        m_mountDiskReq.m_where.m_id = vmId;
    }

    void SetMountDiskReq(const std::string &volumeId, bool bootOrder = 1)
    {
        m_mountDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_vm_volume_id = volumeId;
        m_mountDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_bus = "virtio";
        m_mountDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_boot = bootOrder;
    }

    int32_t MountDiskReqToJson()
    {
        if (!Module::JsonHelper::StructToJsonString(m_mountDiskReq, m_body)) {
            ERRLOG("Convert snapinfo to json string failed!");
            return VirtPlugin::FAILED;
        }
        return VirtPlugin::SUCCESS;
    }

    std::string GetVolumeId()
    {
        return m_mountDiskReq.m_data.m_vmDisks.m_mountDisks[0].m_vm_volume_id;
    }
    std::string GetVmId()
    {
        return m_mountDiskReq.m_where.m_id;
    }
 
private:
    AddVmDiskRequest m_mountDiskReq;
};
};
 
#endif