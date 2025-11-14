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
#ifndef SMARTX_CREATE_SNAPSHOT_REQ_H
#define SMARTX_CREATE_SNAPSHOT_REQ_H
 
#include <string>
#include "SmartXRequest.h"

namespace SmartXPlugin {

struct VmSnapshotCreationParamsData {
    std::string m_name = "";
    std::string m_vm_id;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_vm_id, vm_id)
    END_SERIAL_MEMEBER
};

struct CustomSnapshotReq {
    std::vector<VmSnapshotCreationParamsData> m_data;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_data, data)
    END_SERIAL_MEMEBER
};



class CreateSnapshotRequest : public SmartXRequest {
public:
    CreateSnapshotRequest() {
    }
    ~CreateSnapshotRequest() {}

    void AddVm(const std::string &vmId, const std::string &name)
    {
        VmSnapshotCreationParamsData data;
        data.m_vm_id = vmId;
        data.m_name = name;
        m_customSnapshotReq.m_data.push_back(data);
    }
 
    /*void SetSnapshotName(const std::string &name)
    {
        m_customSnapshotReq.m_data[0].m_name = name;
    }

    void SetVmId(const std::string &vmId)
    {
        m_customSnapshotReq.m_data[0].m_vm_id = vmId;
    }*/

    int32_t CustomSnapshotReqToJson()
    {
        if (!Module::JsonHelper::StructToJsonString(m_customSnapshotReq, m_body)) {
            ERRLOG("Convert snap info to json string failed!");
            return VirtPlugin::FAILED;
        }
        return VirtPlugin::SUCCESS;
    }

    void SetCustomSnapshotReq(const CustomSnapshotReq &customSnapshotReq)
    {
        m_customSnapshotReq = customSnapshotReq;
    }

    std::string GetSnapshortName()
    {
        return m_customSnapshotReq.m_data[0].m_name;
    }

    std::string GetVmId()
    {
        return m_customSnapshotReq.m_data[0].m_vm_id;
    }

    bool BuildBody()
    {
        Json::Value tempBody;
        if (!Module::JsonHelper::StructToJsonValue(m_customSnapshotReq, tempBody)) {
            ERRLOG("Convert snapinfo to json string failed!");
            return VirtPlugin::FAILED;
        }
        Json::FastWriter writer;
        m_body = writer.write(tempBody);
        return true;
    }

private:
    CustomSnapshotReq m_customSnapshotReq;
};
};
 
#endif