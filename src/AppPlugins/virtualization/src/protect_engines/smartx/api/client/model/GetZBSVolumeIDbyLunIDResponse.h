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
#ifndef SMARTX_GET_ZBS_VOLUME_ID_BY_LUN_ID_RESPONSE_H
#define SMARTX_GET_ZBS_VOLUME_ID_BY_LUN_ID_RESPONSE_H

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {

// ZBS LUN详细信息响应项
struct ZbsLunDetailResponseItem {
    std::string m_allowedInitiators;
    int64_t m_assignedSize;
    
    // BPS相关字段
    int64_t m_bps;
    int64_t m_bpsMax;
    int64_t m_bpsMaxLength;
    int64_t m_bpsRd;
    int64_t m_bpsRdMax;
    int64_t m_bpsRdMaxLength;
    int64_t m_bpsWr;
    int64_t m_bpsWrMax;
    int64_t m_bpsWrMaxLength;
    
    // Business host groups信息
    struct BusinessHostGroup {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };
    std::vector<BusinessHostGroup> m_businessHostGroups;
    
    bool m_businessHostIsSameWithParent;
    
    // Business hosts信息
    struct BusinessHost {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };
    std::vector<BusinessHost> m_businessHosts;
    
    std::string m_configurationMethod;
    
    // Consistency group信息
    struct ConsistencyGroup {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };
    ConsistencyGroup m_consistencyGroup;
    
    int64_t m_downgradedPrioritizedSpace;
    int32_t m_ecK;
    int32_t m_ecM;
    std::string m_encryptMethod;
    std::string m_entityAsyncStatus;
    std::string m_id;
    int32_t m_ioSize;
    
    // IOPS相关字段
    int64_t m_iops;
    int64_t m_iopsMax;
    int64_t m_iopsMaxLength;
    int64_t m_iopsRd;
    int64_t m_iopsRdMax;
    int64_t m_iopsRdMaxLength;
    int64_t m_iopsWr;
    int64_t m_iopsWrMax;
    int64_t m_iopsWrMaxLength;
    
    // ISCSI target信息
    struct IscsiTarget {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };
    IscsiTarget m_iscsiTarget;
    
    // Labels信息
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
    int32_t m_lunId;
    std::string m_name;
    bool m_prioritized;
    int32_t m_replicaNum;
    
    // Replication plans信息
    struct ReplicationPlan {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };
    std::vector<ReplicationPlan> m_replicationPlans;
    
    std::string m_resiliencyType;
    int64_t m_sharedSize;
    int32_t m_snapshotNum;
    
    // Snapshot plans信息
    struct SnapshotPlan {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    };
    std::vector<SnapshotPlan> m_snapshotPlans;
    
    int32_t m_stripeNum;
    int32_t m_stripeSize;
    bool m_thinProvision;
    int64_t m_uniqueLogicalSize;
    int64_t m_uniqueSize;
    std::string m_zbsVolumeId;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_allowedInitiators, allowed_initiators)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_assignedSize, assigned_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bps, bps)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsMax, bps_max)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsMaxLength, bps_max_length)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsRd, bps_rd)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsRdMax, bps_rd_max)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsRdMaxLength, bps_rd_max_length)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsWr, bps_wr)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsWrMax, bps_wr_max)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_bpsWrMaxLength, bps_wr_max_length)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_businessHostGroups, business_host_groups)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_businessHostIsSameWithParent, business_host_is_same_with_parent)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_businessHosts, business_hosts)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_configurationMethod, configuration_method)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_consistencyGroup, consistency_group)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_downgradedPrioritizedSpace, downgraded_prioritized_space)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ecK, ec_k)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ecM, ec_m)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_encryptMethod, encrypt_method)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ioSize, io_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iops, iops)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsMax, iops_max)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsMaxLength, iops_max_length)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsRd, iops_rd)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsRdMax, iops_rd_max)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsRdMaxLength, iops_rd_max_length)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsWr, iops_wr)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsWrMax, iops_wr_max)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iopsWrMaxLength, iops_wr_max_length)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iscsiTarget, iscsi_target)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localCreatedAt, local_created_at)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localId, local_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_lunId, lun_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_prioritized, prioritized)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_replicaNum, replica_num)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_replicationPlans, replication_plans)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resiliencyType, resiliency_type)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sharedSize, shared_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshotNum, snapshot_num)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshotPlans, snapshot_plans)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_stripeNum, stripe_num)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_stripeSize, stripe_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_thinProvision, thin_provision)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueLogicalSize, unique_logical_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueSize, unique_size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_zbsVolumeId, zbs_volume_id)
    END_SERIAL_MEMEBER
};

// ZBS LUN详情响应列表
struct ZbsLunDetailsList {
    std::vector<ZbsLunDetailResponseItem> m_responses;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER_ARRAY(m_responses)
    END_SERIAL_MEMEBER
};

// 获取ZBS Local ID响应类
class GetZBSVolumeIDbyLunIDResponse : public VirtPlugin::ResponseModel {
public:
    GetZBSVolumeIDbyLunIDResponse() {}
    ~GetZBSVolumeIDbyLunIDResponse() {}

    bool Serial()
    {
        if (m_body.empty()) {
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_zbsLunDetails)) {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        return true;
    }

    ZbsLunDetailsList GetZbsLunDetails()
    {
        return m_zbsLunDetails;
    }

    std::string GetZBSVolumeId()
    {
        if (m_zbsLunDetails.m_responses.empty()) {
            return "";
        }
        return m_zbsLunDetails.m_responses[0].m_zbsVolumeId;
    }

private:
    ZbsLunDetailsList m_zbsLunDetails;
};

}

#endif // GET_ZBS_LOCAL_ID_BY_LUN_ID_RESPONSE_H