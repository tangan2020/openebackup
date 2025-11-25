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
#ifndef SMARTX_CREATE_VOLUME_RESPONSE_H
#define SMARTX_CREATE_VOLUME_RESPONSE_H

#include <string>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin
{

    struct CreateVolumeResponseItem
    {
        std::string m_taskId;

        struct Data
        {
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
            std::string m_elfStoragePolicy;
            int32_t m_elfStoragePolicyEcK;
            int32_t m_elfStoragePolicyEcM;
            int32_t m_elfStoragePolicyReplicaNum;
            bool m_elfStoragePolicyThinProvision;
            std::string m_entityAsyncStatus;
            double m_guestSizeUsage;
            int64_t m_guestUsedSize;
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

            std::string m_localCreatedAt;
            std::string m_localId;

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
            bool m_residentInCache;
            bool m_sharing;
            int64_t m_size;
            std::string m_type;
            int64_t m_uniqueLogicalSize;
            int64_t m_uniqueSize;
            int64_t m_usedSize;
            double m_usedSizeUsage;

            struct VmDisk
            {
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
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elfStoragePolicyEcK, elf_storage_policy_ec_k)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elfStoragePolicyEcM, elf_storage_policy_ec_m)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elfStoragePolicyReplicaNum, elf_storage_policy_replica_num)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elfStoragePolicyThinProvision, elf_storage_policy_thin_provision)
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
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_residentInCache, resident_in_cache)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sharing, sharing)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_type, type)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueLogicalSize, unique_logical_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueSize, unique_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usedSize, used_size)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_usedSizeUsage, used_size_usage)
            SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vmDisks, vm_disks)
            END_SERIAL_MEMEBER
        } m_data;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_taskId, task_id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
        END_SERIAL_MEMEBER
    };

    struct CreateVolumeResponses
    {
        std::vector<CreateVolumeResponseItem> m_responses;

        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMEBER_ARRAY(m_responses)
        END_SERIAL_MEMEBER
    };

    class CreateVolumeResponse : public VirtPlugin::ResponseModel
    {
    public:
        CreateVolumeResponse() {};
        ~CreateVolumeResponse() {};

        bool Serial()
        {
            if (m_body.empty())
            {
                return false;
            }
            if (!Module::JsonHelper::JsonStringToStruct(m_body, m_taskResponses))
            {
                ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
                return false;
            }
            return true;
        }

        std::string GetTaskId()
        {
            return m_taskResponses.m_responses[0].m_taskId;
        }

        CreateVolumeResponseItem GetResponse()
        {
            if (m_taskResponses.m_responses.size() <= 0)
            {
                WARNLOG("No response.");
                return CreateVolumeResponseItem();
            }
            return m_taskResponses.m_responses.front();
        }

        std::string GetVolumeId()
        {
            if (m_taskResponses.m_responses.size() > 0)
            {
                return m_taskResponses.m_responses.front().m_data.m_id;
            }
            return "";
        }
        std::string GetLunId()
        {
            if (m_taskResponses.m_responses.size() > 0)
            {
                return m_taskResponses.m_responses.front().m_data.m_lun.m_id;
            }
            return "";
        }

    private:
        CreateVolumeResponses m_taskResponses;
    };

}; // END of namespace SmartXPlugin

#endif