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
            struct VpcNic
            { 
                std::vector<std::string> m_ip_addresses;
                std::string m_floating_ip_id;
                std::string m_vpc_subnet_id;
                std::string m_vpc_id;
                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip_addresses, ip_addresses)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_floating_ip_id, floating_ip_id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpc_subnet_id, vpc_subnet_id)
                END_SERIAL_MEMEBER
            };

           // VpcNic m_vpc_nic;
            std::string m_type;
            //QOS m_qos;
            //std::string m_subnet_mask;
            //std::string m_gateway;
            //std::string m_ip_address;
            //std::string m_nic_id;
            std::string m_connect_vlan_id;
            //bool m_mirror;
            std::string m_model;
            bool m_enabled;
            std::string m_mac_address;
            //td::string m_logical_id;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_enabled, enabled)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mac_address, mac_address)         
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_connect_vlan_id, connect_vlan_id)
            END_SERIAL_MEMEBER

            /*
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpc_nic, vpc_nic)            
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_subnet_mask, subnet_mask)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip_address, ip_address)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nic_id, nic_id)
            
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mirror, mirror)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model)            
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_logical_id, logical_id)    
            */
        };

        struct MountCDRomItem
        {
            bool m_boot;
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_boot, boot)   
            END_SERIAL_MEMEBER
        };    
        

        struct VMDisk
        {
            std::vector<MountDisksParams> m_mount_disks;
            //std::vector<MountNewCreateDisksParams> m_mount_new_create_disks;
            //std::vector<MountCDRomItem> m_mount_cd_roms;
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mount_disks, mount_disks)
            //SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mount_new_create_disks, mount_new_create_disks)
            //SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mount_cd_roms, mount_cd_roms)
            END_SERIAL_MEMEBER
        };

        std::string m_status;
        std::string m_firmware;
        bool m_ha;
        std::vector<VMNic> m_vm_nics;
        VMDisk m_vm_disks;
        int64_t m_memory = 4LL * 1024 * 1024 * 1024; // 默认4GB内存，单位为字节
        int32_t m_cpu_cores = 1;
        int32_t m_cpu_sockets = 1;
        std::string m_name;
        std::string m_cluster_id;
        std::string m_host_id;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_status, status)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_firmware, firmware)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ha, ha)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_nics, vm_nics)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_disks, vm_disks)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_memory, memory)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_cores, cpu_cores)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cpu_sockets, cpu_sockets)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster_id, cluster_id)
        if (!m_host_id.empty()) {
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_host_id, host_id)
        }
        END_SERIAL_MEMEBER
    };

    struct CreateNewVMRequests
    {
        std::vector<CreateNewVMRequestItem> m_reqs;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_reqs)
        END_SERIAL_MEMEBER
    }; ;

    class BuildNewVMRequest : public SmartXRequest
    {
    public:
        BuildNewVMRequest() = default;
        virtual ~BuildNewVMRequest() = default;

        void AddRequest(const CreateNewVMRequestItem &request)
        {
            m_requests.m_reqs.push_back(request);
        }        

        CreateNewVMRequests &GetRequests()
        {
            return m_requests;
        }

        int32_t BuildbodyOfBuildNewVmRequest()
        {
            Json::Value itemValue;
            if (!Module::JsonHelper::StructToJsonValue(m_requests, itemValue))
            {
                ERRLOG("Convert CreateNewVMRequestItem to json string failed!");
                return VirtPlugin::FAILED;
            }
            
            Json::FastWriter writer;
            m_body = writer.write(itemValue);
            DBGLOG("Convert CreateNewVMRequests to json string: [ %s ]", m_body.c_str());
            return VirtPlugin::SUCCESS;
        }

    private:
        CreateNewVMRequests m_requests;
    };
};

#endif