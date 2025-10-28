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
#ifndef SMARTX_CREATE_SNAPSHOT_RES_H
#define SMARTX_CREATE_SNAPSHOT_RES_H


#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {
struct TaskIdToCreateSnapshot {
    std::string mTaskId;
 
    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(mTaskId, taskId);
    END_SERIAL_MEMEBER;
};

struct VmSnapshotCreationResponse {
    std::string m_taskId;
    // 这里需要定义一个嵌套结构体来表示 data 字段
    struct Data {
        std::string m_clockOffset;
        struct Cluster {
            std::string m_id;
            std::string m_name;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_cluster;
        std::string m_consistentType;
        struct Cpu {
            int32_t m_cores;
            int32_t m_sockets;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cores, cores)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sockets, sockets)
            END_SERIAL_MEMEBER
        } m_cpu;
        std::string m_cpuModel;
        std::string m_description;
        std::string m_entityAsyncStatus;
        std::string m_firmware;
        bool m_ha;
        std::string m_id;
        std::string m_ioPolicy;
        struct Label {
            std::string m_id;
            std::string m_key;
            std::string m_value;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_value, value)
            END_SERIAL_MEMEBER
        };
        std::vector<Label> m_labels;
        std::string m_localCreatedAt;
        std::string m_localId;
        int64_t m_maxBandwidth;
        std::string m_maxBandwidthPolicy;
        int64_t m_maxIops;
        std::string m_maxIopsPolicy;
        int64_t m_memory;
        std::string m_name;
        int64_t m_size;
        struct SnapshotGroup {
            std::string m_id;
            std::string m_name;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_snapshotGroup;
        int32_t m_vcpu;
        struct Vm {
            std::string m_id;
            std::string m_name;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_vm;
        struct VmDisk {
            int32_t m_boot;
            std::string m_bus;
            bool m_disabled;
            std::string m_diskName;
            std::string m_elfImageLocalId;
            std::string m_imageName;
            int32_t m_index;
            int32_t m_key;
            int64_t m_maxBandwidth;
            std::string m_maxBandwidthPolicy;
            int64_t m_maxIops;
            std::string m_maxIopsPolicy;
            std::string m_path;
            int64_t m_size;
            std::string m_snapshotLocalId;
            std::string m_storagePolicyUuid;
            std::string m_svtImageLocalId;
            std::string m_type;
            std::string m_vmVolumeLocalId;
            std::string m_vmVolumeSnapshotUuid;
            std::string m_vmVolumeTemplateUuid;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_boot, boot)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_disabled, disabled)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_diskName, diskName)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elfImageLocalId, elfImageLocalId)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_imageName, imageName)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_index, index)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidth, maxBandwidth)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthPolicy, maxBandwidthPolicy)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIops, maxIops)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIopsPolicy, maxIopsPolicy)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_path, path)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshotLocalId, snapshotLocalId)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_storagePolicyUuid, storagePolicyUuid)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_svtImageLocalId, svtImageLocalId)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmVolumeLocalId, vmVolumeLocalId)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmVolumeSnapshotUuid, vmVolumeSnapshotUuid)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmVolumeTemplateUuid, vmVolumeTemplateUuid)
            END_SERIAL_MEMEBER
        };
        std::vector<VmDisk> m_vmDisks;
        struct VmNic {
            bool m_enabled;
            std::string m_gateway;
            int32_t m_index;
            std::string m_ipAddress;
            std::string m_macAddress;
            bool m_mirror;
            std::string m_model;
            std::string m_subnetMask;
            struct Vlan {
                std::string m_name;
                std::vector<std::string> m_networkIds;
                std::string m_vdsOvs;
                int32_t m_vlanId;
                std::string m_vlanLocalId;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_networkIds, networkIds)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vdsOvs, vdsOvs)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlanId, vlanId)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlanLocalId, vlanLocalId)
                END_SERIAL_MEMEBER
            } m_vlan;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_enabled, enabled)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gateway, gateway)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_index, index)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ipAddress, ipAddress)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_macAddress, macAddress)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mirror, mirror)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_subnetMask, subnetMask)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlan, vlan)
            END_SERIAL_MEMEBER
        };
        std::vector<VmNic> m_vmNics;
        bool m_winOpt;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_clockOffset, clock_offset)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster, cluster)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_consistentType, consistent_type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu, cpu)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpuModel, cpu_model)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_description, description)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_firmware, firmware)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ha, ha)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ioPolicy, io_policy)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localCreatedAt, local_created_at)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localId, local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidth, max_bandwidth)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthPolicy, max_bandwidth_policy)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIops, max_iops)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIopsPolicy, max_iops_policy)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memory, memory)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshotGroup, snapshot_group)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vcpu, vcpu)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm, vm)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmDisks, vm_disks)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmNics, vm_nics)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_winOpt, win_opt)
        END_SERIAL_MEMEBER
    } m_data;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_taskId, task_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
    END_SERIAL_MEMEBER
};
// 定义 VmSnapshotCreationResponses 为数组
struct VmSnapshotCreationResponses{
    std::vector<VmSnapshotCreationResponse> m_responses;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER_ARRAY(m_responses)
    END_SERIAL_MEMEBER
};
 
class CreateSnapshotResponse : public VirtPlugin::ResponseModel {
public:
    CreateSnapshotResponse() {}
    ~CreateSnapshotResponse() {}
 
    bool Serial()
    {
        if (m_body.empty()) {
            ERRLOG("Body is empty");
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_responses)) {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        return true;
    }
 
    VmSnapshotCreationResponses& GetResponses()
    {
        return m_responses;
    }

    std::string GetTaskId()
    {
        return m_responses.m_responses[0].m_taskId;
    }

    std::string GetSnapshortId()
    {
        return m_responses.m_responses[0].m_data.m_id;
    }
private:
    VmSnapshotCreationResponses m_responses;
};
};

#endif