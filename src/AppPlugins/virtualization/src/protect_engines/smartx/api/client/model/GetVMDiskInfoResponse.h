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
#ifndef SMARTX_GET_VM_DISK_INFO_RESPONSE_H
#define SMARTX_GET_VM_DISK_INFO_RESPONSE_H

#include <string>
#include <common/JsonHelper.h>
#include "common/Structs.h"
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {
// 磁盘信息结构体
struct DiskInfo {
    int32_t m_boot;
    std::string m_bus;
    std::string m_cloudInitImageName;
    std::string m_cloudInitImagePath;
    std::string m_device;
    bool m_disabled;
    
    struct ElfImage {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_elfImage;
    
    std::string m_id;
    int32_t m_key;
    int64_t m_maxBandwidth;
    std::string m_maxBandwidthPolicy;
    int64_t m_maxIops;
    std::string m_maxIopsPolicy;
    std::string m_serial;
    
    struct SvtImage {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_svtImage;
    
    std::string m_type;
    std::string m_unsafeImagePath;
    std::string m_unsafeImageUuid;
    std::string m_unsafeProvision;
    
    struct Vm {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_vm;
    
    struct VmVolume {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_vmVolume;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_boot, boot)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cloudInitImageName, cloud_init_image_name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cloudInitImagePath, cloud_init_image_path)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_device, device)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_disabled, disabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elfImage, elf_image)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidth, max_bandwidth)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthPolicy, max_bandwidth_policy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIops, max_iops)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIopsPolicy, max_iops_policy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_serial, serial)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_svtImage, svt_image)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_unsafeImagePath, unsafe_image_path)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_unsafeImageUuid, unsafe_image_uuid)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_unsafeProvision, unsafe_provision)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm, vm)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmVolume, vm_volume)
    END_SERIAL_MEMEBER
};

// 定义磁盘信息数组类型
struct DiskInfoList {
    std::vector<DiskInfo> m_responses;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER_ARRAY(m_responses)
    END_SERIAL_MEMEBER
};
class GetVMDiskInfoResponse : public VirtPlugin::ResponseModel {
public:
    GetVMDiskInfoResponse() {}
    ~GetVMDiskInfoResponse() {}

    bool Serial()
    {
        if (m_body.empty())
        {
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_disksInfos))
        {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        return true;
    }

    DiskInfoList GetInfo()
    {
        return m_disksInfos;
    }

private:
    DiskInfoList m_disksInfos;
};
};

#endif