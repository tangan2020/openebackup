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
#ifndef SMARTX_GET_ISCSI_LUN_SNAPSHOTS_RESPONSE_H
#define SMARTX_GET_ISCSI_LUN_SNAPSHOTS_RESPONSE_H

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {

// iSCSI LUN快照信息响应结构体
struct IscsiLunSnapshotResponseItem {
    struct ConsistencyGroupSnapshot {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_consistencyGroupSnapshot;
    
    int32_t m_ecK;
    int32_t m_ecM;
    std::string m_entityAsyncStatus;
    std::string m_id;
    
    struct IscsiLun {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_iscsiLun;
    
    struct IscsiTarget {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_iscsiTarget;
    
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
    std::string m_name;
    std::string m_resiliencyType;
    
    struct SnapshotGroup {
        std::string m_id;
        std::string m_name;
        
        BEGIN_SERIAL_MEMEBER
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
        SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
        END_SERIAL_MEMEBER
    } m_snapshotGroup;
    
    int64_t m_uniqueSize;
    
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_consistencyGroupSnapshot, consistency_group_snapshot)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ecK, ec_k)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_ecM, ec_m)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_entityAsyncStatus, entityAsyncStatus)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_id, id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iscsiLun, iscsi_lun)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_iscsiTarget, iscsi_target)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_labels, labels)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localCreatedAt, local_created_at)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_localId, local_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_resiliencyType, resiliency_type)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_snapshotGroup, snapshot_group)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_uniqueSize, unique_size)
    END_SERIAL_MEMEBER
};

// 定义iSCSI LUN快照信息响应数组类型
struct IscsiLunSnapshotsList {
    std::vector<IscsiLunSnapshotResponseItem> m_responses;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER_ARRAY(m_responses)
    END_SERIAL_MEMEBER
};

class GetIscsiLunSnapshotsResponse : public VirtPlugin::ResponseModel {
public:
    GetIscsiLunSnapshotsResponse() {}
    ~GetIscsiLunSnapshotsResponse() {}

    bool Serial()
    {
        if (m_body.empty()) {
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_iscsiLunSnapshots)) {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        return true;
    }

    IscsiLunSnapshotsList GetIscsiLunSnapshots()
    {
        return m_iscsiLunSnapshots;
    }

    std::string GetLocalId()
    {
        if (m_iscsiLunSnapshots.m_responses.empty()) {
            return "";
        }
        return m_iscsiLunSnapshots.m_responses[0].m_localId;
    }

private:
    IscsiLunSnapshotsList m_iscsiLunSnapshots;
};

};



#endif