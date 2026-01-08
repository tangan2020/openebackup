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
#ifndef SMARTX_DETACH_DISK_REQUEST_H
#define SMARTX_DETACH_DISK_REQUEST_H

#include <string>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {
class DetachDiskOnVMRequest : public SmartXRequest {
public:
    DetachDiskOnVMRequest() {}
    ~DetachDiskOnVMRequest() {}

    void SetParam(const std::string &vmId, std::string &diskId)
    {
        m_data.m_where.m_id = vmId;
        m_data.m_data.m_diskIds[0] = diskId;
    }

    bool BuildBody()
    {
        Json::Value tempBody;
        if (!Module::JsonHelper::StructToJsonValue(m_data, tempBody)) {
            ERRLOG("Convert DetachDiskOnVM to json string failed!");
            return VirtPlugin::FAILED;
        }
        Json::FastWriter writer;
        m_body = writer.write(tempBody);
        return true;
    }

private:
    DetachDiskOnVMData m_data;
};
};

#endif