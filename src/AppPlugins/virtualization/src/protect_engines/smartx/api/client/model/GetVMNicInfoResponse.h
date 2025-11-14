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
    int64_t m_egressRateLimitBurstInBit;
    bool m_egressRateLimitEnabled;
    int64_t m_egressRateLimitMaxRateInBitps;
    bool m_enabled;
    std::string m_gateway;
    std::string m_id;
    int64_t m_ingressRateLimitBurstInBit;
    bool m_ingressRateLimitEnabled;
    int64_t m_ingressRateLimitMaxRateInBitps;
    std::string m_interfaceId;
    std::string m_ipAddress;
    std::string m_localId;
    std::string m_macAddress;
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
    std::string m_subnetMask;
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
            std::string m_externalIp;
            
            struct ExternalIp {
                std::string m_edgeGatewayId;
                std::string m_externalIp;
                
                BEGIN_SERIAL_MEMEBER
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_edgeGatewayId, edge_gateway_id)
                SERIAL_MEMBER_TO_SPECIFIED_NAME(m_externalIp, external_ip)
                END_SERIAL_MEMEBER
            };
            
            std::vector<ExternalIp> m_externalIps;
            std::string m_id;
            
            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_externalIp, external_ip)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_externalIps, external_ips)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        } m_floatingIp;
        
        std::string m_id;
        std::vector<std::string> m_ipAddresses;
        std::string m_localId;
        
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
        } m_vpcSubnet;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_floatingIp, floating_ip)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ipAddresses, ip_addresses)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localId, local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpc, vpc)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpcSubnet, vpc_subnet)
        END_SERIAL_MEMEBER
    } m_vpcNic;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_egressRateLimitBurstInBit, egress_rate_limit_burst_in_bit)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_egressRateLimitEnabled, egress_rate_limit_enabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_egressRateLimitMaxRateInBitps, egress_rate_limit_max_rate_in_bitps)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_enabled, enabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_gateway, gateway)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ingressRateLimitBurstInBit, ingress_rate_limit_burst_in_bit)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ingressRateLimitEnabled, ingress_rate_limit_enabled)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ingressRateLimitMaxRateInBitps, ingress_rate_limit_max_rate_in_bitps)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_interfaceId, interface_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ipAddress, ip_address)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localId, local_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_macAddress, mac_address)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mirror, mirror)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_model, model)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_nic, nic)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_order, order)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_subnetMask, subnet_mask)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vlan, vlan)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm, vm)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vpcNic, vpc_nic)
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