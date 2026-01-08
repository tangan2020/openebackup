#ifndef SMARTX_GET_VOLUME_INFO_RESPONSE_H
#define SMARTX_GET_VOLUME_INFO_RESPONSE_H

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{
    // 卷信息结构体
    struct VolumeInfo
    {
        VolumeInfo() = default;
        VolumeInfo(const VolumeInfo &) = default;
        VolumeInfo &operator=(const VolumeInfo &) = default;
        struct Cluster
        {
            std::string m_id;
            std::string m_name;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
            END_SERIAL_MEMEBER
        } m_cluster;

        std::string m_description;
        std::string m_elf_storage_policy;
        std::string m_entityAsyncStatus;
        double m_guest_size_usage;
        int64_t m_guest_used_size;
        std::string m_id;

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

        std::string m_local_created_at;
        std::string m_local_id;

        struct Lun
        {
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
        int64_t m_unique_logical_size;
        int64_t m_unique_size;
        int64_t m_used_size;
        double m_used_size_usage;

        struct VmDisk
        {
            std::string m_id;

            BEGIN_SERIAL_MEMEBER
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
            END_SERIAL_MEMEBER
        };
        std::vector<VmDisk> m_vm_disks;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster, cluster)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_description, description)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elf_storage_policy, elf_storage_policy)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guest_size_usage, guest_size_usage)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_guest_used_size, guest_used_size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_created_at, local_created_at)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_local_id, local_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_lun, lun)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_mounting, mounting)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_path, path)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sharing, sharing)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_unique_logical_size, unique_logical_size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_unique_size, unique_size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_size, used_size)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_used_size_usage, used_size_usage)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_disks, vm_disks)
        END_SERIAL_MEMEBER
    };
    // Volume info list structure
    struct VolumeInfoList
    {
        std::vector<VolumeInfo> m_responses;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };

    // Get volume info response class
    class GetVMVolumeInfoResponse : public VirtPlugin::ResponseModel
    {
    public:
        GetVMVolumeInfoResponse() {}
        ~GetVMVolumeInfoResponse() {}

        bool Serial()
        {
            if (m_body.empty())
            {
                return false;
            }
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_volInfos))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            //DBGLOG("GetVMVolumeInfoResponse Body: [%s]", m_body.c_str());
            return true;
        }

        bool Serial(Json::Value& jsonValue, bool isSerialize)
        {
            if (isSerialize) {
                // 序列化到 Json::Value
                return Module::JsonHelper::StructToJsonValue(m_volInfos, jsonValue);
            } else {
                // 从 Json::Value 反序列化
                return Module::JsonHelper::JsonValueToStruct(jsonValue, m_volInfos);
            }
        }

        const VolumeInfoList& GetInfo()
        {
            return m_volInfos;
        }

        std::string GetLunId()
        {
            if (m_volInfos.m_responses.size() > 0)
            {
                return m_volInfos.m_responses[0].m_lun.m_id;
            }
            return "";
        }

    private:
        VolumeInfoList m_volInfos;
    };

}

#endif // GET_VOLUME_INFO_RESPONSE_H