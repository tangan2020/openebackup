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
#ifndef SMARTX_CREATE_VOLUME_REQ_H
#define SMARTX_ADD_DISK_REQ_H
 
#include <string>
#include "protect_engines/smartx/common/Structs.h"
#include "SmartXRequest.h"

namespace SmartXPlugin {

struct CreateVolumeParams {
    std::string m_name;
    int64_t m_size;
    std::string m_cluster_id;
    bool m_sharing;
    std::string m_elf_storage_policy;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_name, name)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_size, size)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_cluster_id, cluster_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_sharing, sharing)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_elf_storage_policy, elf_storage_policy)
    END_SERIAL_MEMEBER
};
struct CreateVolumeList{
    std::vector<CreateVolumeParams> m_volumes;
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER_ARRAY(m_volumes)
    END_SERIAL_MEMEBER
};

class CreateVolumeRequest : public SmartXRequest {
public:
    CreateVolumeRequest() {}
    ~CreateVolumeRequest() {}
 
    void AddVolume(CreateVolumeParams para)
    {
        m_createReq.m_volumes.push_back(para);
    }

    int32_t GetCreateVolumeReqString()
    {
        if (!Module::JsonHelper::StructToJsonString(m_createReq, m_body)) {
            ERRLOG("Convert CreateVolume to string failed.");
            return VirtPlugin::FAILED;
        }
        DBGLOG("CreateVolume Request Body: [%s]", m_body.c_str());
        return VirtPlugin::SUCCESS;
    }

private:
    CreateVolumeList m_createReq;
};
};
 
#endif