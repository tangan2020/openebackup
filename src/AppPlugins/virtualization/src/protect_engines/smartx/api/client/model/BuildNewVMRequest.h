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
#ifndef SMARTX_BUILD_NEW_VM_REQUEST_H
#define SMARTX_BUILD_NEW_VM_REQUEST_H

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "SmartXRequest.h"
#include "common/Constants.h"

namespace SmartXPlugin
{

    struct CreateNewVMRequestItem
    {
        struct VMNic
        {
            
            // 网络接口信息,不必须，先不填
            BEGIN_SERIAL_MEMEBER
            END_SERIAL_MEMEBER
        };

        struct MountDiskItem
        {
            std::string m_vm_volume_id;
            std::string m_bus;//IDE, SCSI, VIRTIO
            int32_t m_boot;//bootorder

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_volume_id, vm_volume_id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_boot, boot)
            END_SERIAL_MEMEBER
            
        };
        

        struct VMDisk
        {
            std::vector<MountDiskItem> m_mountDisks;
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mountDisks, mount_disks)
            END_SERIAL_MEMEBER
        };

        std::string m_status;
        std::string m_firmware;
        bool m_ha;
        std::vector<VMNic> m_vmNics;
        VMDisk m_vmDisks;
        int64_t m_memory = 4LL * 1024 * 1024 * 1024; // 默认4GB内存，单位为字节
        int32_t m_cpuCores = 1;
        int32_t m_cpuSockets = 1;
        std::string m_name;
        std::string m_clusterId;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_firmware, firmware)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ha, ha)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmNics, vm_nics)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmDisks, vm_disks)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memory, memory)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpuCores, cpu_cores)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpuSockets, cpu_sockets)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_clusterId, cluster_id)
        END_SERIAL_MEMEBER
    };

    typedef std::vector<CreateNewVMRequestItem> CreateNewVMRequests;

    class BuildNewVMRequest : public SmartXRequest
    {
    public:
        BuildNewVMRequest() = default;
        virtual ~BuildNewVMRequest() = default;

        void AddRequest(const CreateNewVMRequestItem &request)
        {
            m_requests.push_back(request);
        }

        void SetClusterId(const std::string &clusterId)
        {
            m_requests[0].m_clusterId = clusterId;
        }

        void SetMachineName(const std::string &name)
        {
            m_requests[0].m_name = name;
        }

        CreateNewVMRequests &GetDomainInfo()
        {
            return m_requests;
        }

        int32_t AddDomainRequestToJson()
        {
            Json::Value tempBody;
            Json::Value arrayValue(Json::arrayValue);

            // 遍历 vector 中的每个元素并序列化
            for (auto &item : m_requests)
            {
                Json::Value itemValue;
                if (!Module::JsonHelper::StructToJsonValue(item, itemValue))
                {
                    ERRLOG("Convert CreateNewVMRequestItem to json string failed!");
                    return VirtPlugin::FAILED;
                }
                arrayValue.append(itemValue);
            }

            tempBody = arrayValue;

            Json::FastWriter writer;
            m_body = writer.write(tempBody);
            DBGLOG("Convert CreateNewVMRequests to json string %s!", m_body.c_str());
            return VirtPlugin::SUCCESS;
        }

    private:
        CreateNewVMRequests m_requests;
    };
};

#endif