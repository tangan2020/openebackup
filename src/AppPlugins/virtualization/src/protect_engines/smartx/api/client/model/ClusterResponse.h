#ifndef __SMARTX_CLUSTER_RESPONSE_H__
#define __SMARTX_CLUSTER_RESPONSE_H__

#include <string>
#include <vector>
#include <map>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{
    // Application信息结构体
    struct ApplicationInfo
    {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };

    // ConsistencyGroup信息结构体
    struct ConsistencyGroupInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Datacenter信息结构体
    struct DatacenterSimpleInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // EverouteCluster信息结构体
    struct EverouteClusterInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Host信息结构体
    struct HostSimpleInfo
    {
        std::string m_id;
        std::string m_management_ip;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_management_ip, management_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Label信息结构体
    struct ClusterLabelInfo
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

    // MetroAvailabilityChecklist相关结构体
    struct MetroChecklistItem
    {
        std::vector<std::string> m_critical;
        std::vector<std::string> m_info;
        std::string m_key;
        //std::string m_labels;
        std::vector<std::string> m_notice;
        std::string m_status;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_critical, critical)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_info, info)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
//        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_notice, notice)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
        END_SERIAL_MEMEBER
    };

    struct MetroZoneInfo
    {
        int32_t m_critical;
        int32_t m_info;
        std::vector<MetroChecklistItem> m_items;
        int32_t m_notice;
        std::string m_status;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_critical, critical)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_info, info)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_items, items)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_notice, notice)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
        END_SERIAL_MEMEBER
    };

    struct MetroAvailabilityChecklist
    {
        MetroZoneInfo m_primaryZone;
        MetroZoneInfo m_primaryZoneAndWitness;
        MetroZoneInfo m_secondaryZone;
        MetroZoneInfo m_secondaryZoneAndWitness;
        MetroZoneInfo m_witness;
        MetroZoneInfo m_zoneAndZone;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_primaryZone, primaryZone)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_primaryZoneAndWitness, primaryZoneAndWitness)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_secondaryZone, secondaryZone)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_secondaryZoneAndWitness, secondaryZoneAndWitness)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_witness, witness)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_zoneAndZone, zoneAndZone)
        END_SERIAL_MEMEBER
    };

    // Settings信息结构体
    struct SettingsInfo
    {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };

    // VDS信息结构体
    struct VdsInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // VM Folder信息结构体
    struct VmFolderInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // VM Template信息结构体
    struct VmTemplateInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // VM信息结构体
    struct VmSimpleInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Witness信息结构体
    struct WitnessInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };

    // Zone信息结构体
    struct ZoneInfo
    {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };

    // VcenterAccount信息结构体
    struct VcenterAccountInfo
    {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };

    // Cluster详细信息结构体
    struct ClusterDetailInfo
    {
        std::string m_application_highest_version;
        std::vector<ApplicationInfo> m_applications;
        std::string m_architecture;
        bool m_auto_converge;
        std::string m_connect_state;
        std::vector<ConsistencyGroupInfo> m_consistency_groups;
        std::string m_current_cpu_model;
        std::vector<DatacenterSimpleInfo> m_datacenters;
        std::string m_disconnected_date;
        std::string m_disconnected_reason;
        std::vector<std::string> m_dns;
        std::string m_entityAsyncStatus;
        EverouteClusterInfo m_everoute_cluster;
        int64_t m_failure_data_space;
        bool m_has_metrox;
        int32_t m_host_num;
        std::vector<HostSimpleInfo> m_hosts;
        std::string m_hypervisor;
        std::string m_id;
        std::string m_ip;
        bool m_is_all_flash;
        std::string m_iscsi_vip;
        std::vector<ClusterLabelInfo> m_labels;
        std::string m_license_expire_date;
        std::string m_license_serial;
        std::string m_license_sign_date;
        std::string m_license_type;
        std::string m_local_id;
        std::string m_maintenance_end_date;
        std::string m_maintenance_start_date;
        std::string m_management_vip;
        int32_t m_max_chunk_num;
        int64_t m_max_physical_data_capacity;
        int64_t m_max_physical_data_capacity_per_node;
        MetroAvailabilityChecklist m_metro_availability_checklist;
        std::string m_mgt_gateway;
        std::string m_mgt_netmask;
        int64_t m_migration_data_size;
        int64_t m_migration_speed;
        std::string m_name;
        std::string m_ntp_mode;
        std::vector<std::string> m_ntp_servers;
        bool m_nvme_over_rdma_enabled;
        bool m_nvme_over_tcp_enabled;
        bool m_nvmf_enabled;
        bool m_pmem_enabled;
        int32_t m_provisioned_cpu_cores;
        int32_t m_provisioned_cpu_cores_for_active_vm;
        int32_t m_provisioned_for_active_vm_ratio;
        int64_t m_provisioned_memory_bytes;
        int32_t m_provisioned_ratio;
        bool m_rdma_enabled;
        std::vector<std::string> m_recommended_cpu_models;
        int64_t m_recover_data_size;
        int64_t m_recover_speed;
        int32_t m_reserved_cpu_cores_for_system_service;
        int32_t m_running_vm_num;
        SettingsInfo m_settings;
        std::string m_software_edition;
        int32_t m_stopped_vm_num;
        bool m_stretch;
        int32_t m_suspended_vm_num;
        int64_t m_total_cache_capacity;
        int32_t m_total_cpu_cores;
        int64_t m_total_cpu_hz;
        std::vector<std::string> m_total_cpu_models;
        int32_t m_total_cpu_sockets;
        int64_t m_total_data_capacity;
        int64_t m_total_memory_bytes;
        std::string m_type;
        std::string m_upgrade_tool_version;
        int64_t m_used_cpu_hz;
        int64_t m_used_data_space;
        int64_t m_used_memory_bytes;
        int64_t m_valid_data_space;
        VcenterAccountInfo m_vcenterAccount;
        std::vector<VdsInfo> m_vdses;
        std::string m_version;
        bool m_vhost_enabled;
        std::vector<VmFolderInfo> m_vm_folders;
        int32_t m_vm_num;
        std::vector<VmTemplateInfo> m_vm_templates;
        std::vector<VmSimpleInfo> m_vms;
        WitnessInfo m_witness;
        std::vector<ZoneInfo> m_zones;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_application_highest_version, application_highest_version)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_applications, applications)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_architecture, architecture)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_auto_converge, auto_converge)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_connect_state, connect_state)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_consistency_groups, consistency_groups)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_current_cpu_model, current_cpu_model)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_datacenters, datacenters)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_disconnected_date, disconnected_date)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_disconnected_reason, disconnected_reason)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_dns, dns)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_everoute_cluster, everoute_cluster)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_failure_data_space, failure_data_space)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_has_metrox, has_metrox)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_host_num, host_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hosts, hosts)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hypervisor, hypervisor)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip, ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_is_all_flash, is_all_flash)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iscsi_vip, iscsi_vip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_license_expire_date, license_expire_date)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_license_serial, license_serial)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_license_sign_date, license_sign_date)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_license_type, license_type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_id, local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maintenance_end_date, maintenance_end_date)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maintenance_start_date, maintenance_start_date)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_management_vip, management_vip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_chunk_num, max_chunk_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_physical_data_capacity, max_physical_data_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_physical_data_capacity_per_node, max_physical_data_capacity_per_node)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_metro_availability_checklist, metro_availability_checklist)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mgt_gateway, mgt_gateway)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mgt_netmask, mgt_netmask)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_migration_data_size, migration_data_size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_migration_speed, migration_speed)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ntp_mode, ntp_mode)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ntp_servers, ntp_servers)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nvme_over_rdma_enabled, nvme_over_rdma_enabled)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nvme_over_tcp_enabled, nvme_over_tcp_enabled)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nvmf_enabled, nvmf_enabled)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_pmem_enabled, pmem_enabled)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisioned_cpu_cores, provisioned_cpu_cores)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisioned_cpu_cores_for_active_vm, provisioned_cpu_cores_for_active_vm)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisioned_for_active_vm_ratio, provisioned_for_active_vm_ratio)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisioned_memory_bytes, provisioned_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_provisioned_ratio, provisioned_ratio)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_rdma_enabled, rdma_enabled)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_recommended_cpu_models, recommended_cpu_models)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_recover_data_size, recover_data_size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_recover_speed, recover_speed)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_reserved_cpu_cores_for_system_service, reserved_cpu_cores_for_system_service)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_running_vm_num, running_vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_settings, settings)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_software_edition, software_edition)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_stopped_vm_num, stopped_vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_stretch, stretch)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_suspended_vm_num, suspended_vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cache_capacity, total_cache_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_cores, total_cpu_cores)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_hz, total_cpu_hz)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_models, total_cpu_models)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_sockets, total_cpu_sockets)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_data_capacity, total_data_capacity)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_memory_bytes, total_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_upgrade_tool_version, upgrade_tool_version)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_cpu_hz, used_cpu_hz)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_data_space, used_data_space)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_memory_bytes, used_memory_bytes)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_valid_data_space, valid_data_space)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vcenterAccount, vcenterAccount)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vdses, vdses)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_version, version)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vhost_enabled, vhost_enabled)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_folders, vm_folders)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_num, vm_num)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_templates, vm_templates)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vms, vms)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_witness, witness)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_zones, zones)
        END_SERIAL_MEMEBER
    };

    // Cluster响应数组类型
    struct ClusterDetailInfoList {
        std::vector<ClusterDetailInfo> m_responses;
    
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };
    class ClusterResponse : public VirtPlugin::ResponseModel
    {
    public:
        ClusterResponse() {}
        ~ClusterResponse() {}

        bool Serial()
        {
            if (m_body.empty())
            {
                return false;
            }
            DBGLOG("ClusterResponse body: %s", m_body.c_str());
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_data))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            DBGLOG("Cluster in Datacenter id:%s, name:%s", 
                    m_data.m_responses.front().m_datacenters.front().m_id.c_str(), 
                    m_data.m_responses.front().m_datacenters.front().m_name.c_str());
            return true;
        }

        ClusterDetailInfoList GetClusterInfo()
        {
            return m_data;
        }

    private:
        ClusterDetailInfoList m_data;
    };
}
#endif