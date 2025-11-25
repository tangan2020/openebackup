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
#ifndef SMARTX_ASYNC_VM_TASK_RESPONSE_H
#define SMARTX_ASYNC_VM_TASK_RESPONSE_H

#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{
    struct AsyncVMTaskResponseItem
    {
        std::string m_taskId;

        struct Data
        {
            struct BackupPlan
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            };
            std::vector<BackupPlan> m_backupPlans;

            std::string m_biosUuid;
            std::string m_clockOffset;
            bool m_cloudInitSupported;

            struct Cluster
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            } m_cluster;

            struct Cpu
            {
                int32_t m_cores;
                int32_t m_sockets;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cores, cores)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sockets, sockets)
                END_SERIAL_MEMEBER
            } m_cpu;

            std::string m_cpuModel;
            double m_cpuUsage;
            std::string m_deletedAt;
            std::string m_description;
            std::string m_dnsServers;
            std::string m_entityAsyncStatus;

            struct EntityFilterResult
            {
                std::string m_id;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                END_SERIAL_MEMEBER
            };
            std::vector<EntityFilterResult> m_entityFilterResults;

            std::string m_firmware;

            struct Folder
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            } m_folder;

            struct GpuDevice
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            };
            std::vector<GpuDevice> m_gpuDevices;

            std::string m_guestCpuModel;
            std::string m_guestOsType;
            double m_guestSizeUsage;
            int64_t m_guestUsedSize;
            bool m_ha;
            std::string m_haPriority; // 新增字段

            struct Host
            {
                std::string m_id;
                std::string m_managementIp;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_managementIp, management_ip)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            } m_host;

            std::string m_hostname;
            std::string m_id;
            bool m_inRecycleBin;
            bool m_internal;
            std::string m_ioPolicy;
            std::string m_ips;

            struct IsolationPolicy
            {
                std::string m_id;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                END_SERIAL_MEMEBER
            } m_isolationPolicy;

            std::string m_kernelInfo;

            struct Label
            {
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

            std::string m_lastShutdownTime;
            std::string m_localCreatedAt;
            std::string m_localId;
            int64_t m_logicalSizeBytes;
            int64_t m_maxBandwidth;
            std::string m_maxBandwidthPolicy;
            int64_t m_maxIops;
            std::string m_maxIopsPolicy;
            int64_t m_memory;
            double m_memoryUsage;
            std::string m_name;
            bool m_nestedVirtualization;
            std::string m_nodeIp;
            std::string m_originalName;
            std::string m_os;
            std::vector<std::string> m_outUninstallUsb;

            struct PciNic
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            };
            std::vector<PciNic> m_pciNics;

            bool m_protected;
            int64_t m_provisionedSize;
            int64_t m_size;

            struct SnapshotPlan
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            } m_snapshotPlan;

            struct Snapshot
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            };
            std::vector<Snapshot> m_snapshots;

            std::string m_status;
            int64_t m_uniqueLogicalSize;
            int64_t m_uniqueSize;

            struct UsbDevice
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            };
            std::vector<UsbDevice> m_usbDevices;

            int64_t m_usedSize;
            double m_usedSizeUsage;
            int32_t m_vcpu;
            std::string m_videoType;

            struct VmDisk
            {
                std::string m_id;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                END_SERIAL_MEMEBER
            };
            std::vector<VmDisk> m_vmDisks;

            struct VmNic
            {
                std::string m_id;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                END_SERIAL_MEMEBER
            };
            std::vector<VmNic> m_vmNics;

            struct VmPlacementGroup
            {
                std::string m_id;
                std::string m_name;

                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
                END_SERIAL_MEMEBER
            };
            std::vector<VmPlacementGroup> m_vmPlacementGroup;

            std::string m_vmToolsStatus;
            std::string m_vmToolsVersion;
            std::string m_vmUsage;
            bool m_winOpt;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_backupPlans, backup_plans)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_biosUuid, bios_uuid)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_clockOffset, clock_offset)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cloudInitSupported, cloud_init_supported)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster, cluster)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu, cpu)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpuModel, cpu_model)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpuUsage, cpu_usage)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_deletedAt, deleted_at)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_description, description)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_dnsServers, dns_servers)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityFilterResults, entity_filter_results)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_firmware, firmware)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_folder, folder)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gpuDevices, gpu_devices)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guestCpuModel, guest_cpu_model)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guestOsType, guest_os_type)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guestSizeUsage, guest_size_usage)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guestUsedSize, guest_used_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ha, ha)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_haPriority, ha_priority) // 新增字段
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_host, host)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hostname, hostname)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_inRecycleBin, in_recycle_bin)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_internal, internal)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ioPolicy, io_policy)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ips, ips)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_isolationPolicy, isolation_policy)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_kernelInfo, kernel_info)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_lastShutdownTime, last_shutdown_time)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localCreatedAt, local_created_at)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localId, local_id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_logicalSizeBytes, logical_size_bytes)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidth, max_bandwidth)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthPolicy, max_bandwidth_policy)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIops, max_iops)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIopsPolicy, max_iops_policy)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memory, memory)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memoryUsage, memory_usage)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nestedVirtualization, nested_virtualization)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nodeIp, node_ip)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_originalName, original_name)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_os, os)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_outUninstallUsb, out_uninstall_usb)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_pciNics, pci_nics)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_protected, protected)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisionedSize, provisioned_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshotPlan, snapshot_plan)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshots, snapshots)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueLogicalSize, unique_logical_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueSize, unique_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usbDevices, usb_devices)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usedSize, used_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usedSizeUsage, used_size_usage)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vcpu, vcpu)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_videoType, video_type)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmDisks, vm_disks)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmNics, vm_nics)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmPlacementGroup, vm_placement_group)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmToolsStatus, vm_tools_status)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmToolsVersion, vm_tools_version)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmUsage, vm_usage)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_winOpt, win_opt)
            END_SERIAL_MEMEBER
        } m_data;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_taskId, task_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
        END_SERIAL_MEMEBER
    };

    struct AsyncVMTaskResponses
    {
        std::vector<AsyncVMTaskResponseItem> m_responses;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };

    class AsyncVMTaskResponse : public VirtPlugin::ResponseModel
    {
    public:
        AsyncVMTaskResponse() {};
        ~AsyncVMTaskResponse() {};

        bool Serial()
        {
            if (m_body.empty())
            {
                return false;
            }
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_powerResponses))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            return true;
        }

        std::string GetTaskId()
        {
            if (m_powerResponses.m_responses.size() > 0)
            {
                return m_powerResponses.m_responses[0].m_taskId;
            }
            return "";
        }

        AsyncVMTaskResponseItem GetResponse()
        {
            return m_powerResponses.m_responses.front();
        }

        std::string GetVmId()
        {
            if (m_powerResponses.m_responses.size() > 0)
            {
                return m_powerResponses.m_responses.front().m_data.m_id;
            }
            return "";
        }

    private:
        AsyncVMTaskResponses m_powerResponses;
    };

}; // END of namespace SmartXPlugin

#endif