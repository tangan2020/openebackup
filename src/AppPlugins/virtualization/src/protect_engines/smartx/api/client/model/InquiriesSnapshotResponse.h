#ifndef __SMARTX_INQUIRIES_SNAPSHOT_RESPONSE_H__
#define __SMARTX_INQUIRIES_SNAPSHOT_RESPONSE_H__

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {

// 存储池信息结构体
struct ClusterInfomation {
    std::string m_id;
    std::string m_name;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
    END_SERIAL_MEMEBER;
};

// 虚拟机CPU配置信息
struct VMCPUConfig {
    int m_cores = 0;
    int m_sockets = 0;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cores, cores);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sockets, sockets);
    END_SERIAL_MEMEBER;
};

// 标签信息结构体
struct LabelInfomation {
    std::string m_id;
    std::string m_key;
    std::string m_value;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_value, value);
    END_SERIAL_MEMEBER;
};

// 快照组信息结构体
struct SnapshotGroupInfo {
    std::string m_id;
    std::string m_name;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
    END_SERIAL_MEMEBER;
};

// 虚拟机信息结构体
struct VMInfomation {
    std::string m_id;
    std::string m_name;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
    END_SERIAL_MEMEBER;
};

// 虚拟机磁盘信息结构体
struct VMDiskInfo {
    int m_boot = 0;
    std::string m_bus;
    bool m_disabled = false;
    std::string m_disk_name;
    std::string m_elf_image_local_id;
    std::string m_image_name;
    int m_index = 0;
    int m_key = 0;
    int m_max_bandwidth = 0;
    std::string m_max_bandwidth_policy;
    int m_max_iops = 0;
    std::string m_max_iops_policy;
    std::string m_path;
    int64_t m_size = 0;
    std::string m_snapshot_local_id;
    std::string m_storage_policy_uuid;
    std::string m_svt_image_local_id;
    std::string m_type;
    std::string m_vm_volume_local_id;
    std::string m_vm_volume_snapshot_uuid;
    std::string m_vm_volume_template_uuid;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_boot, boot);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_disabled, disabled);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_disk_name, disk_name);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elf_image_local_id, elf_image_local_id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_image_name, image_name);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_index, index);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_bandwidth, max_bandwidth);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_bandwidth_policy, max_bandwidth_policy);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_iops, max_iops);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_iops_policy, max_iops_policy);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_path, path);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshot_local_id, snapshot_local_id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_storage_policy_uuid, storage_policy_uuid);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_svt_image_local_id, svt_image_local_id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_volume_local_id, vm_volume_local_id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_volume_snapshot_uuid, vm_volume_snapshot_uuid);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_volume_template_uuid, vm_volume_template_uuid);
    END_SERIAL_MEMEBER;
};

// VLAN网络信息结构体
struct SnapVlanInfo {
    std::string m_name;
    std::vector<std::string> m_network_ids;
    std::string m_vds_ovs;
    int m_vlan_id = 0;
    std::string m_vlan_local_id;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_network_ids, network_ids);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vds_ovs, vds_ovs);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlan_id, vlan_id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlan_local_id, vlan_local_id);
    END_SERIAL_MEMEBER;
};

// 虚拟机网卡信息结构体
struct VMNicInfo {
    bool m_enabled = true;
    std::string m_gateway;
    int m_index = 0;
    std::string m_ip_address;
    std::string m_mac_address;
    bool m_mirror = false;
    std::string m_model;
    std::string m_subnet_mask;
    SnapVlanInfo m_vlan;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_enabled, enabled);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gateway, gateway);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_index, index);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip_address, ip_address);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mac_address, mac_address);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mirror, mirror);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_subnet_mask, subnet_mask);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlan, vlan);
    END_SERIAL_MEMEBER;
};

// 查询快照响应信息主结构体
struct InquiriesSnapshotDetailInfo {
    std::string m_clock_offset;
    ClusterInfomation m_cluster;
    std::string m_consistent_type;
    VMCPUConfig m_cpu;
    std::string m_cpu_model;
    std::string m_description;
    std::string m_entityAsyncStatus;
    std::string m_firmware;
    bool m_ha = false;
    std::string m_id;
    std::string m_io_policy;
    std::vector<LabelInfomation> m_labels;
    std::string m_local_created_at;
    std::string m_local_id;
    int m_max_bandwidth = 0;
    std::string m_max_bandwidth_policy;
    int m_max_iops = 0;
    std::string m_max_iops_policy;
    int m_memory = 0;
    std::string m_name;
    int64_t m_size = 0;
    SnapshotGroupInfo m_snapshot_group;
    int m_vcpu = 0;
    VMInfomation m_vm;
    std::vector<VMDiskInfo> m_vm_disks;
    std::vector<VMNicInfo> m_vm_nics;
    bool m_win_opt = false;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_clock_offset, clock_offset);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster, cluster);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_consistent_type, consistent_type);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu, cpu);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_model, cpu_model);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_description, description);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_firmware, firmware);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ha, ha);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_io_policy, io_policy);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_created_at, local_created_at);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_id, local_id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_bandwidth, max_bandwidth);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_bandwidth_policy, max_bandwidth_policy);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_iops, max_iops);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_max_iops_policy, max_iops_policy);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memory, memory);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshot_group, snapshot_group);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vcpu, vcpu);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm, vm);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_disks, vm_disks);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_nics, vm_nics);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_win_opt, win_opt);
    END_SERIAL_MEMEBER;
};

struct InquiriesSnapshotDetailInfoList {
    std::vector<InquiriesSnapshotDetailInfo> m_responses;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMEBER_ARRAY(m_responses);
    END_SERIAL_MEMEBER;
};

// 查询快照响应类
class InquiriesSnapshotResponse : public VirtPlugin::ResponseModel {
public:
    InquiriesSnapshotResponse() {}
    ~InquiriesSnapshotResponse() {}

    bool Serial()
    {
        if (m_body.empty()) {
            ERRLOG("Body is empty");
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_content)) {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        return true;
    }

    InquiriesSnapshotDetailInfo GetInquiriesSnapshotDetailInfo()
    {
        return m_content.m_responses[0];
    }

private:
InquiriesSnapshotDetailInfoList m_content;
};

} // namespace SmartXPlugin

#endif // __SMARTX_INQUIRIES_SNAPSHOT_RESPONSE_H__