#ifndef __SMARTX_HOST_RESPONSE_H__
#define __SMARTX_HOST_RESPONSE_H__

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{
    // Cluster信息结构体
    struct HostClusterInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Disk信息结构体
    struct DiskInfoHost
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // GPU设备信息结构体
    struct GpuDeviceInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // HostState信息结构体
    struct HostStateInfo
    {
        std::string m_enter_maintenance_time;
        std::string m_maintenance_job_id;
        std::string m_state;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_enter_maintenance_time, enter_maintenance_time)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maintenance_job_id, maintenance_job_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_state, state)
        END_SERIAL_MEMEBER
    };

    // IPMI信息结构体
    struct IpmiInfo
    {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };

    // Label信息结构体
    struct HostLabelInfo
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

    // NIC信息结构体
    struct HostNicInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // PMEM DIMM信息结构体
    struct PmemDimmInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // USB设备信息结构体
    struct UsbDeviceInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // VM信息结构体
    struct VmSimpleInfoHost
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // VSphere ESXi账户信息结构体
    struct VSphereEsxiAccountInfo
    {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };

    // Zone信息结构体
    struct ZoneSimpleInfo
    {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };

    // Host详细信息结构体
    struct HostDetailInfo
    {
        std::string m_access_ip;
        int32_t m_allocable_cpu_cores_for_vm_exclusive;
        int64_t m_allocatable_memory_bytes;
        std::string m_chunk_id;
        HostClusterInfo m_cluster;
        std::vector<std::string> m_compatible_cpu_models;
        std::string m_cpu_brand;
        std::vector<int32_t> m_cpu_fan_speed;
        std::string m_cpu_fan_speed_unit;
        int64_t m_cpu_hz_per_core;
        std::string m_cpu_model;
        std::vector<int32_t> m_cpu_temperature_celsius;
        std::string m_cpu_vendor;
        std::string m_data_ip;
        std::vector<DiskInfoHost> m_disks;
        std::string m_entityAsyncStatus;
        int64_t m_failure_data_space;
        std::vector<GpuDeviceInfo> m_gpu_devices;
        int64_t m_hdd_data_capacity;
        int32_t m_hdd_disk_count;
        HostStateInfo m_host_state;
        std::string m_hypervisor_ip;
        std::string m_id;
        std::string m_iommu;
        IpmiInfo m_ipmi;
        bool m_is_os_in_raid1;
        std::vector<HostLabelInfo> m_labels;
        std::string m_local_id;
        bool m_lsm_cap_disk_safe_umount;
        std::string m_management_ip;
        std::string m_model;
        std::string m_name;
        bool m_nested_virtualization;
        int32_t m_nic_count;
        std::vector<HostNicInfo> m_nics;
        std::string m_node_topo_local_id;
        int64_t m_os_memory_bytes;
        std::string m_os_version;
        int64_t m_pmem_dimm_capacity;
        int32_t m_pmem_dimm_count;
        std::vector<PmemDimmInfo> m_pmem_dimms;
        int32_t m_pmem_disk_count;
        int32_t m_provisioned_cpu_cores;
        int64_t m_provisioned_memory_bytes;
        int64_t m_running_pause_vm_memory_bytes;
        int32_t m_running_vm_num;
        int32_t m_scvm_cpu;
        int64_t m_scvm_memory;
        std::string m_scvm_name;
        std::string m_serial;
        int64_t m_ssd_data_capacity;
        int32_t m_ssd_disk_count;
        std::string m_state;
        std::string m_status;
        int32_t m_stopped_vm_num;
        int32_t m_suspended_vm_num;
        int64_t m_total_cache_capacity;
        int32_t m_total_cpu_cores;
        int64_t m_total_cpu_hz;
        int32_t m_total_cpu_sockets;
        int64_t m_total_data_capacity;
        int64_t m_total_memory_bytes;
        std::vector<UsbDeviceInfo> m_usb_devices;
        int64_t m_used_cpu_hz;
        int64_t m_used_data_space;
        int64_t m_used_memory_bytes;
        int32_t m_vm_num;
        std::string m_vmotion_ip;
        std::vector<VmSimpleInfoHost> m_vms;
        VSphereEsxiAccountInfo m_vsphereEsxiAccount;
        bool m_with_faster_ssd_as_cache;
        ZoneSimpleInfo m_zone;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_access_ip, access_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_allocable_cpu_cores_for_vm_exclusive, allocable_cpu_cores_for_vm_exclusive)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_allocatable_memory_bytes, allocatable_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_chunk_id, chunk_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster, cluster)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_compatible_cpu_models, compatible_cpu_models)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_brand, cpu_brand)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_fan_speed, cpu_fan_speed)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_fan_speed_unit, cpu_fan_speed_unit)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_hz_per_core, cpu_hz_per_core)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_model, cpu_model)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_temperature_celsius, cpu_temperature_celsius)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_vendor, cpu_vendor)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data_ip, data_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_disks, disks)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_failure_data_space, failure_data_space)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gpu_devices, gpu_devices)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hdd_data_capacity, hdd_data_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hdd_disk_count, hdd_disk_count)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_host_state, host_state)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hypervisor_ip, hypervisor_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iommu, iommu)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ipmi, ipmi)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_is_os_in_raid1, is_os_in_raid1)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_id, local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_lsm_cap_disk_safe_umount, lsm_cap_disk_safe_umount)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_management_ip, management_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nested_virtualization, nested_virtualization)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nic_count, nic_count)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nics, nics)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_node_topo_local_id, node_topo_local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_os_memory_bytes, os_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_os_version, os_version)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_pmem_dimm_capacity, pmem_dimm_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_pmem_dimm_count, pmem_dimm_count)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_pmem_dimms, pmem_dimms)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_pmem_disk_count, pmem_disk_count)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisioned_cpu_cores, provisioned_cpu_cores)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisioned_memory_bytes, provisioned_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_running_pause_vm_memory_bytes, running_pause_vm_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_running_vm_num, running_vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_scvm_cpu, scvm_cpu)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_scvm_memory, scvm_memory)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_scvm_name, scvm_name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_serial, serial)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ssd_data_capacity, ssd_data_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ssd_disk_count, ssd_disk_count)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_state, state)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_stopped_vm_num, stopped_vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_suspended_vm_num, suspended_vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cache_capacity, total_cache_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_cores, total_cpu_cores)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_hz, total_cpu_hz)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_sockets, total_cpu_sockets)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_data_capacity, total_data_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_memory_bytes, total_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usb_devices, usb_devices)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_cpu_hz, used_cpu_hz)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_data_space, used_data_space)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_memory_bytes, used_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_num, vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmotion_ip, vmotion_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vms, vms)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vsphereEsxiAccount, vsphereEsxiAccount)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_with_faster_ssd_as_cache, with_faster_ssd_as_cache)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_zone, zone)
        END_SERIAL_MEMEBER
    };

    // Host响应数组类型
    struct HostDetailInfoList {
        std::vector<HostDetailInfo> m_responses;
    
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };
    class HostResponse : public VirtPlugin::ResponseModel
    {
    public:
        HostResponse() {}
        ~HostResponse() {}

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

        HostDetailInfoList GetHostInfo()
        {
            return m_data;
        }

    private:
        HostDetailInfoList m_data;
    };
}
#endif