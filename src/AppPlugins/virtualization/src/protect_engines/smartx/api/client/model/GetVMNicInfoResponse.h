#ifndef SMARTX_GET_VM_NIC_INFO_RESPONSE_H
#define SMARTX_GET_VM_NIC_INFO_RESPONSE_H

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/Structs.h"
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {

// NIC信息结构体
struct NicInfo {
    double m_egress_rate_limit_burst_in_bit;
    bool m_egress_rate_limit_enabled;
    double m_egress_rate_limit_max_rate_in_bitps;
    bool m_enabled;
    std::string m_gateway;
    std::string m_id;
    double m_ingress_rate_limit_burst_in_bit;
    bool m_ingress_rate_limit_enabled;
    double m_ingress_rate_limit_max_rate_in_bitps;
    std::string m_interface_id;
    std::string m_ip_address;
    std::string m_local_id;
    std::string m_mac_address;
    bool m_mirror;
    std::string m_model;
    
    struct Nic {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_nic;
    
    int32_t m_order;
    std::string m_subnet_mask;
    std::string m_type;
    
    struct Vlan {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_vlan;
    
    struct Vm {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_vm;
    
    struct VpcNic {
        struct FloatingIp {
            std::string m_external_ip;
            
            struct ExternalIp {
                std::string m_edge_gateway_id;
                std::string m_external_ip;
                
                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_edge_gateway_id, edge_gateway_id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_external_ip, external_ip)
                END_SERIAL_MEMEBER
            };
            
            std::vector<ExternalIp> m_external_ips;
            std::string m_id;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_external_ip, external_ip)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_external_ips, external_ips)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        } m_floating_ip;
        
        std::string m_id;
        std::vector<std::string> m_ip_addresses;
        std::string m_local_id;
        
        struct Vpc {
            std::string m_id;
            std::string m_name;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_vpc;
        
        struct VpcSubnet {
            std::string m_id;
            std::string m_name;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_vpc_subnet;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_floating_ip, floating_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip_addresses, ip_addresses)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_id, local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpc, vpc)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpc_subnet, vpc_subnet)
        END_SERIAL_MEMEBER
    } m_vpc_nic;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_egress_rate_limit_burst_in_bit, egress_rate_limit_burst_in_bit)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_egress_rate_limit_enabled, egress_rate_limit_enabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_egress_rate_limit_max_rate_in_bitps, egress_rate_limit_max_rate_in_bitps)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_enabled, enabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gateway, gateway)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ingress_rate_limit_burst_in_bit, ingress_rate_limit_burst_in_bit)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ingress_rate_limit_enabled, ingress_rate_limit_enabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ingress_rate_limit_max_rate_in_bitps, ingress_rate_limit_max_rate_in_bitps)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_interface_id, interface_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ip_address, ip_address)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_id, local_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mac_address, mac_address)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mirror, mirror)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nic, nic)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_order, order)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_subnet_mask, subnet_mask)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlan, vlan)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm, vm)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpc_nic, vpc_nic)
    END_SERIAL_MEMEBER
};

// 定义NIC信息数组类型
struct NicInfoList {
    std::vector<NicInfo> m_responses;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER_ARRAY(m_responses)
    END_SERIAL_MEMEBER
};

class GetVMNicInfoResponse : public VirtPlugin::ResponseModel {
public:
    GetVMNicInfoResponse() {}
    ~GetVMNicInfoResponse() {}

    bool Serial()
    {
        if (m_body.empty())
        {
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_nicsInfos))
        {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        DBGLOG("GetVMNicInfoResponse: --[%s]--", m_body.c_str());
        DBGLOG("GetVMNicInfoResponse: MAC:[%s]", m_nicsInfos.m_responses.front().m_mac_address.c_str());
        DBGLOG("GetVMNicInfoResponse: localId:[%s]", m_nicsInfos.m_responses.front().m_local_id.c_str());
        return true;
    }

    NicInfoList GetInfo()
    {
        return m_nicsInfos;
    }

private:
    NicInfoList m_nicsInfos;
};

};

#endif