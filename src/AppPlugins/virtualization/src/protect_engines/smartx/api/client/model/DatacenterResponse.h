#ifndef __SMARTX_DATACENTER_RESPONSE_H__
#define __SMARTX_DATACENTER_RESPONSE_H__

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{
    // Cluster信息结构体
    struct ClusterInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER;
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
        END_SERIAL_MEMEBER;
    };

    // Label信息结构体
    struct LabelInfo
    {
        std::string m_id;
        std::string m_key;
        std::string m_value;
        
        BEGIN_SERIAL_MEMEBER;
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_key, key);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_value, value);
        END_SERIAL_MEMEBER;
    };

    // Organization信息结构体
    struct OrganizationSimpleInfo
    {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER;
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
        END_SERIAL_MEMEBER;
    };

    // Datacenter信息结构体
    struct DatacenterDetailInfo
    {
        int32_t m_cluster_num;
        std::vector<ClusterInfo> m_clusters;
        int64_t m_failure_data_space;
        int32_t m_host_num;
        std::string m_id;
        std::vector<LabelInfo> m_labels;
        std::string m_name;
        OrganizationSimpleInfo m_organization;
        int64_t m_total_cpu_hz;
        int64_t m_total_data_capacity;
        int64_t m_total_memory_bytes;
        int64_t m_used_cpu_hz;
        int64_t m_used_data_space;
        double m_used_memory_bytes;
        int32_t m_vm_num;
        
        BEGIN_SERIAL_MEMEBER;
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster_num, cluster_num);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_clusters, clusters);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_failure_data_space, failure_data_space);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_host_num, host_num);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_organization, organization);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_cpu_hz, total_cpu_hz);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_data_capacity, total_data_capacity);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_total_memory_bytes, total_memory_bytes);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_cpu_hz, used_cpu_hz);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_data_space, used_data_space);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_memory_bytes, used_memory_bytes);
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_num, vm_num);
        END_SERIAL_MEMEBER;
    };

    // Datacenter响应数组类型
    struct DatacenterDetailInfoList {
        std::vector<DatacenterDetailInfo> m_responses;
    
        BEGIN_SERIAL_MEMEBER;
        SERIAL_MEMEBER_ARRAY(m_responses);
        END_SERIAL_MEMEBER;
    };
    class DatacenterResponse : public VirtPlugin::ResponseModel
    {
    public:
        DatacenterResponse() {}
        ~DatacenterResponse() {}

        bool Serial()
        {
            DBGLOG("DatacenterResponse body: %s", m_body.c_str());
            if (m_body.empty())
            {
                return false;
            }
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_data))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            DBGLOG("Datatcerter size: %d", (int)m_data.m_responses.size());
            return true;
        }

        DatacenterDetailInfoList GetDatacenterInfo()
        {
            return m_data;
        }

    private:
        DatacenterDetailInfoList m_data;
    };
}
#endif