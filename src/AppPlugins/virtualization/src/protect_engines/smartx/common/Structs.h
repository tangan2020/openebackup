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
#ifndef SMARTX_STRUCTS_H
#define SMARTX_STRUCTS_H
#include <vector>
#include <string>
#include <common/JsonHelper.h>
#include <common/Structs.h>

namespace SmartXPlugin {

struct LoginRequestBody {
    std::string m_username;
    std::string m_source;
    std::string m_password;
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_username, username)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_source, source)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_password, password)
    END_SERIAL_MEMEBER
};

struct SmartXVersionInfo {
    std::string m_productName;
    std::string m_copyrightInformation;
    std::string m_officialWebsite;
    std::string m_productVersion;
    std::string m_productDesc1;
    std::string m_productDesc2;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_productName, productName)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_copyrightInformation, copyrightInformation)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_officialWebsite, officialWebsite)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_productVersion, productVersion)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_productDesc1, productDesc1)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_productDesc2, productDesc2)
    END_SERIAL_MEMEBER
};

struct PortGroup {
    std::string m_id;
    std::string m_name;
    int32_t m_vlanId = 0;
    std::string m_dvswitchId;
    std::string m_dvswitchName;
    std::string m_networkStrategy;
    int32_t m_portNum = 0;
    bool m_distributedFlag;
    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlanId, vlanId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_dvswitchId, dvswitchId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_dvswitchName, dvswitchName)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_networkStrategy, networkStrategy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_portNum, portNum)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_distributedFlag, distributedFlag)
    END_SERIAL_MEMEBER;
};

struct VolExist {
    bool m_exist {false};

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_exist, exist)
    END_SERIAL_MEMEBER;
};

struct VolExistInfo {
    VolExist m_data;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
    END_SERIAL_MEMEBER;
};

enum class CNWareStorageType {
    DEFAULT = 0,
    FC = 1,
    ISCSI = 2,
    NFS = 3,
    DISTRIBUTED = 4,
    LOCAL = 5,
    FS_SHARE = 6
};

struct DomainDiskDevicesResp {
    std::string m_bus;                // 总线类型
    std::string m_dev;                // 设备号
    std::string m_sourceFile;         // 源文件
    int32_t m_bootOrder;              // 引导顺序
    int64_t m_capacity = 1;           // 可用容量
    std::string m_volId;              // 卷ID
    std::string m_storagePoolId;      // 存储池ID
    std::string m_storagePoolName;    // 存储池名称
    // 1.fc存储 2.iscsi存储 3.nfs存储 4.分布式存储 5.本地存储 6.fs共享存储
    int32_t m_storagePoolType = static_cast<int>(CNWareStorageType::DEFAULT);
    std::string m_preallocation;      // 制备类型 1.off(精简置备) 2.falloc(厚置备延迟置零) 3.full(厚置备置零)
    bool m_shareable = false;         // 是否是共享卷
    bool m_status = false;            // 磁盘状态
    int32_t m_cache = 4;              // 缓存方式
    int32_t m_busType = 1;            // 总线 1.高速硬盘 2.IDE硬盘 3.SCSI硬盘 4.SATA硬盘 5.USB硬盘(arm 和mips平台 只有scsi磁盘)
    int32_t m_diskType = 1;           // 卷类型
    int32_t m_driverType;             // 存储格式 1.智能 2.高速
    bool m_isEncrypt = false;         // 是否加密
    int64_t m_ioHangTimeout = 1800000;  // io超时时间
    int64_t m_readBytesSecond = 0;    // IO读速率
    int64_t m_readIops = 0;           // 读IOPS
    int64_t m_writeBytesSecond = 0;   // IO写速率
    int64_t m_writeIops = 0;          // 写IOPS

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_dev, dev)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sourceFile, sourceFile)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bootOrder, bootOrder)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_capacity, capacity)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_volId, volId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_shareable, shareable)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_preallocation, preallocation)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_storagePoolId, storagePoolId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_storagePoolName, storagePoolName)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_storagePoolType, storagePoolType)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cache, cache)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_busType, busType)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_diskType, diskType)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_driverType, driverType)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_isEncrypt, isEncrypt)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ioHangTimeout, ioHangTimeout)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_readBytesSecond, readBytesSecond)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_readIops, readIops)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_writeBytesSecond, writeBytesSecond)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_writeIops, writeIops)
    END_SERIAL_MEMEBER;
};

struct DomainDiskInfoResponse {
    std::vector<struct DomainDiskDevicesResp> m_diskDevices;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_diskDevices, diskDevices)
    END_SERIAL_MEMEBER;
};

struct InterfacePortPair {
    VirtPlugin::BridgeInterfaceInfo m_bridge;
    PortGroup m_portGroup;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bridge, bridge)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_portGroup, portGroup)
    END_SERIAL_MEMEBER;
};

struct InterfacePortPairList {
    std::vector<InterfacePortPair> m_detail;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_detail, detail)
    END_SERIAL_MEMEBER;
};

enum SmartXType {
    Organization,
    Datacenter,
    Cluster,
    Host,
    VM,
    Disk,
    All
};

enum class SmartXDiskStatus {
    NORMAL = 1,
    ABNORMAL = 2
};

struct SmartXDiskUserList {
    std::string m_domainName;
    std::string m_domainId;
    std::string m_bus;
    std::string m_dev;
    std::string m_hide;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_domainName, domainName);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_domainId, domainId);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_dev, dev);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hide, hide);
    END_SERIAL_MEMEBER;
};

struct SmartXDiskInfo {
    std::string m_id = "";
    std::string m_name;
    std::string m_hostId;
    std::string m_path;
    uint32_t m_status = static_cast<int>(SmartXDiskStatus::ABNORMAL);
    uint64_t m_capacity = 0;
    std::string mStoragePoolId;
    std::vector<SmartXDiskUserList> m_userList;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hostId, hostId);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_path, path);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_capacity, capacity);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_userList, userList);
    SERIAL_MEMBER_TO_SPECIFIED_NAME(mStoragePoolId, storagePoolId);
    END_SERIAL_MEMEBER;
};

struct SmartXDiskData {
    SmartXDiskInfo m_data;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data);
    END_SERIAL_MEMEBER;
};

struct BridgeInterfaces {
    std::string m_bridge;
    bool m_isEnabled;
    uint32_t m_bootOrder;
    std::string m_interfaceId;
    std::string m_portGroupId;
    std::string m_portGroupName;
    std::string m_portGroupType;
    std::string m_ip;
    bool m_isVhostDriver = false;
    uint32_t m_queues = 0;
    std::string m_mac;
    uint32_t m_model = 0;
    uint32_t m_mtu = 0;
    uint32_t m_networkType = 0;
    bool m_noIpMacSpoofing = false;
    std::string m_vfName;
    std::string m_vlanId;
    std::string m_networkStrategy;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bridge, bridge)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_isEnabled, isEnabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bootOrder, bootOrder)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_interfaceId, interfaceId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_portGroupId, portGroupId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_portGroupName, portGroupName)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_portGroupType, portGroupType)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip, ip)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_isVhostDriver, isVhostDriver)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_queues, queues)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mac, mac)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mtu, mtu)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_networkType, networkType)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_noIpMacSpoofing, noIpMacSpoofing)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vfName, vfName)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlanId, vlanId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_networkStrategy, networkStrategy)
    END_SERIAL_MEMEBER
};

struct BridgeInterfacesArray {
    std::vector<BridgeInterfaces> m_bridgeInterfaces;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bridgeInterfaces, bridgeInterfaces);
    END_SERIAL_MEMEBER;
};

struct VswitchsRes {
    std::string m_id;
    std::string m_hostId;
    uint32_t m_slots;
    std::string m_name;
    std::string m_mode;
    std::string m_pnics;
    std::string m_ip;
    uint32_t m_status;
    std::string m_vswitchType;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_hostId, hostId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_slots, slots)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mode, mode)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_pnics, pnics)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip, ip)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vswitchType, vswitchType)
    END_SERIAL_MEMEBER
};

enum class VolSource {
    OLD_DISK = 0,
    CREATE_NEW_DISK
};

struct SmartXError {
    int64_t m_errorCode;
    std::string m_message;
    std::string m_exception;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_errorCode, errorCode)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_message, message)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_exception, exception)
    END_SERIAL_MEMEBER
};
/*
struct HostInfo {
    std::string clusterId;
    std::string clusterName;
    std::string id;
    std::string ip;
    std::string cpuArchitecture; //* 主机CPU架构: x86_64 aarch64 mips64el sw_64 loongarch64 
    std::string hostname;
    std::string name;
    bool isMaintain {false};
    bool isConnected {false};
    int32_t cpuThreads;
    int32_t cpuCores;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER(clusterId)
    SERIAL_MEMEBER(clusterName)
    SERIAL_MEMEBER(id)
    SERIAL_MEMEBER(ip)
    SERIAL_MEMEBER(cpuArchitecture)
    SERIAL_MEMEBER(hostname)
    SERIAL_MEMEBER(name)
    SERIAL_MEMEBER(isMaintain)
    SERIAL_MEMEBER(isConnected)
    SERIAL_MEMEBER(cpuThreads)
    SERIAL_MEMEBER(cpuCores)
    END_SERIAL_MEMEBER
};*/
struct HostResource {
    double cpuRate = 0.0;
    double memoryRate = 0.0;
    double storageRate = 0.0;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER(cpuRate)
    SERIAL_MEMEBER(memoryRate)
    SERIAL_MEMEBER(storageRate)
    END_SERIAL_MEMEBER
};

struct BaseInfo {
    std::string m_name;
    std::string m_vmHostName;
    std::string m_remark;
    std::string m_osType;
    std::string m_osVersion;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmHostName, vmHostName)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_remark, remark)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_osType, osType)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_osVersion, osVersion)
    END_SERIAL_MEMEBER
};

//--------------SmartX New structs----------------


// 添加虚拟盘相关
enum class VmDiskIoRestrictType {
    DYNAMIC = 0,
    FORCED = 1
};

enum class BPSUnit {
    Bps = 0,
    KBps = 1,
    MBps = 2,
    GBps = 3,
    TBps = 4
};

enum class Bus {
    IDE = 0,
    SCSI = 1,
    USB = 2,
    VIRTIO = 3
};

// 挂载虚拟盘参数结构体
struct MountDisksParams {
    std::string m_vmVolumeId;
    int32_t m_index;
    int32_t m_key;
    std::string m_bus;
    int32_t m_boot;
    int32_t m_maxBandwidthPolicy;
    int32_t m_maxBandwidthUnit;
    int64_t m_maxBandwidth;
    int32_t m_maxIopsPolicy;
    int64_t m_maxIops;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmVolumeId, vm_volume_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_index, index)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_boot, boot)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthPolicy, max_bandwidth_policy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthUnit, max_bandwidth_unit)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidth, max_bandwidth)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIopsPolicy, max_iops_policy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIops, max_iops)
    END_SERIAL_MEMEBER
};

// 创建并挂载新虚拟盘参数结构体
struct MountNewCreateDisksParams {
    struct VmVolume {
        int32_t m_index;
        int32_t m_key;
        std::string m_bus;
        int32_t m_boot;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_index, index)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bus, bus)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_boot, boot)
        END_SERIAL_MEMEBER
    } m_vmVolume;
    
    int32_t m_maxBandwidthPolicy;
    int32_t m_maxBandwidthUnit;
    int64_t m_maxBandwidth;
    int32_t m_maxIopsPolicy;
    int64_t m_maxIops;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmVolume, vm_volume)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthPolicy, max_bandwidth_policy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidthUnit, max_bandwidth_unit)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxBandwidth, max_bandwidth)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIopsPolicy, max_iops_policy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_maxIops, max_iops)
    END_SERIAL_MEMEBER
};

struct LoginErrorPropsLogin {
    std::string m_message;
    std::string m_code;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_message, message)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_code, code)
    END_SERIAL_MEMEBER
};

struct LoginErrorProps {
    LoginErrorPropsLogin m_login;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_login, login)
    END_SERIAL_MEMEBER
};

struct LoginErrorResponseBody {
    std::string m_path;
    std::string m_operationName;
    int32_t m_status = 0;
    std::string m_message;
    std::string m_stack;
    LoginErrorProps m_props;

    std::string GetErrCode()
    {
        return m_props.m_login.m_code;
    }

    std::string GetErrString()
    {
        return m_message;
    }
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_path, path)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_operationName, operationName)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_message, message)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_stack, stack)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_props, props)
    END_SERIAL_MEMEBER
};


struct LoginResponseBody {
    int64_t m_errorCode = 0;
    std::string m_message;
    std::string m_exception;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_errorCode, errorCode)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_message, message)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_exception, exception)
    END_SERIAL_MEMEBER
};

// 添加虚拟盘响应结构体
struct AddVmDiskResponse {
    std::string m_taskId;
    
    struct Data {
        struct BackupPlan {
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
        
        struct Cluster {
            std::string m_id;
            std::string m_name;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_cluster;
        
        struct Cpu {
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
        
        struct EntityFilterResult {
            std::string m_id;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        };
        std::vector<EntityFilterResult> m_entityFilterResults;
        std::string m_firmware;
        
        struct Folder {
            std::string m_id;
            std::string m_name;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_folder;
        
        struct GpuDevice {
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
        
        struct Host {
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
        
        struct IsolationPolicy {
            std::string m_id;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        } m_isolationPolicy;
        
        std::string m_kernelInfo;
        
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
        
        struct PciNic {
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
        
        struct SnapshotPlan {
            std::string m_id;
            std::string m_name;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_snapshotPlan;
        
        struct Snapshot {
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
        
        struct UsbDevice {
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
        
        struct VmDisk {
            std::string m_id;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        };
        std::vector<VmDisk> m_vmDisks;
        
        struct VmNic {
            std::string m_id;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        };
        std::vector<VmNic> m_vmNics;
        
        struct VmPlacementGroup {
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

// 定义添加虚拟盘响应数组类型
struct AddVmDiskResponses{
    std::vector<AddVmDiskResponse> m_responses;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_responses, responses)
    END_SERIAL_MEMEBER
};



// 卷信息结构体
struct VolumeInfo {
    struct Cluster {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_cluster;
    
    std::string m_description;
    std::string m_elfStoragePolicy;
    std::string m_entityAsyncStatus;
    double m_guestSizeUsage;
    int64_t m_guestUsedSize;
    std::string m_id;
    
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
    
    struct Lun {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_lun;
    
    bool m_mounting;
    std::string m_name;
    std::string m_path;
    bool m_sharing;
    int64_t m_size;
    std::string m_type;
    int64_t m_uniqueLogicalSize;
    int64_t m_uniqueSize;
    int64_t m_usedSize;
    double m_usedSizeUsage;
    
    struct VmDisk {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    };
    std::vector<VmDisk> m_vmDisks;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster, cluster)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_description, description)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elfStoragePolicy, elf_storage_policy)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guestSizeUsage, guest_size_usage)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guestUsedSize, guest_used_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localCreatedAt, local_created_at)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localId, local_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_lun, lun)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mounting, mounting)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_path, path)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sharing, sharing)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueLogicalSize, unique_logical_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueSize, unique_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usedSize, used_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usedSizeUsage, used_size_usage)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmDisks, vm_disks)
    END_SERIAL_MEMEBER
};

// 定义卷信息数组类型
typedef std::vector<VolumeInfo> VolumeInfoList;


struct DetachDiskOnVMData {
    struct Data {
        std::vector<std::string> m_diskIds;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_diskIds, disk_ids)
        END_SERIAL_MEMEBER
    } m_data;
    
    struct Where {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    } m_where;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_where, where)
    END_SERIAL_MEMEBER
};

// 虚拟盘结构体
struct VmDisks {
    std::vector<MountDisksParams> m_mountDisks;
    std::vector<MountNewCreateDisksParams> m_mountNewCreateDisks;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mountDisks, mount_disks)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mountNewCreateDisks, mount_new_create_disks)
    END_SERIAL_MEMEBER
};

// 添加虚拟盘请求结构体
struct AddVmDiskRequest {
    struct Data {
        struct VmDisks m_vmDisks;        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmDisks, vm_disks)
        END_SERIAL_MEMEBER
    } m_data;
    
    struct Where {
        std::string m_id;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        END_SERIAL_MEMEBER
    } m_where;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_where, where)
    END_SERIAL_MEMEBER
};

enum class SmartXTaskStatus {
    SMARTX_TASK_EXECUTING      = 1,
    SMARTX_TASK_PENDING     = 2,
    SMARTX_TASK_SUCCESSED      = 3,
    SMARTX_TASK_FAILED       = 4,
};

}
#endif