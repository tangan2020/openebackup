#ifndef SMARTX_GET_VLAN_RESPONSE_H
#define SMARTX_GET_VLAN_RESPONSE_H

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/Structs.h"
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{

    // VLAN信息结构体
    struct VlanInfo
    {
        // Label结构体
        struct VlanLabel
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

        // VDS结构体
        struct Vds
        {
            std::string m_id;
            std::string m_name;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        };

        // VM NIC结构体
        struct VmNic
        {
            std::string m_id;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        };
        std::string m_entity_async_status;
        std::string m_gateway_ip;
        std::string m_gateway_subnetmask;
        std::string m_id;
        std::vector<VlanLabel> m_labels;
        std::string m_local_id;
        std::string m_mode_type;
        std::string m_name;
        std::vector<std::string> m_network_ids;
        int64_t m_qos_burst;
        int64_t m_qos_max_bandwidth;
        int64_t m_qos_min_bandwidth;
        int64_t m_qos_priority;
        std::string m_subnetmask;
        std::string m_type;
        Vds m_vds;
        int32_t m_vlan_id;
        std::vector<VmNic> m_vm_nics;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entity_async_status, entityAsyncStatus)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gateway_ip, gateway_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gateway_subnetmask, gateway_subnetmask)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_id, local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mode_type, mode_type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_network_ids, network_ids)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_qos_burst, qos_burst)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_qos_max_bandwidth, qos_max_bandwidth)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_qos_min_bandwidth, qos_min_bandwidth)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_qos_priority, qos_priority)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_subnetmask, subnetmask)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vds, vds)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlan_id, vlan_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_nics, vm_nics)
        END_SERIAL_MEMEBER
    };

    // VLAN信息数组类型
    struct VlanInfoList
    {
        std::vector<VlanInfo> m_responses;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };

    class GetVlanResponse : public VirtPlugin::ResponseModel
    {
    public:
        GetVlanResponse() {}
        ~GetVlanResponse() {}

        bool Serial()
        {
            if (m_body.empty())
            {
                return false;
            }
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_vlanInfos))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            DBGLOG("GetVlanResponse: --[%s]--", m_body.c_str());
            DBGLOG("GetVlanResponse: ID:[%s]", m_vlanInfos.m_responses.front().m_id.c_str());
            return true;
        }

        VlanInfoList GetInfo()
        {
            return m_vlanInfos;
        }

    private:
        VlanInfoList m_vlanInfos;
    };

};

#endif