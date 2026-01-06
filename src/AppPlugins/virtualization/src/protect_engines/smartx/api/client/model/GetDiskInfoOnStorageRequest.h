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
#ifndef SMARTX_GET_DISK_INFO_ON_STORAGE_REQUEST_H
#define SMARTX_GET_DISK_INFO_ON_STORAGE_REQUEST_H

#include <string>
#include "SmartXRequest.h"

namespace SmartXPlugin {
class GetDiskInfoOnStorageRequest : public SmartXRequest {
public:
    GetDiskInfoOnStorageRequest() {}
    ~GetDiskInfoOnStorageRequest() {}

    void SetVolId(const std::string &volId)
    {
        m_volId = volId;
    }

    std::string GetVolId()
    {
        return m_volId;
    }
    bool BuildBody()
    {       
        m_body = "{ \"where\": { \"id\": \"" + m_volId + "\" } }";         
        return true;
    }
private:
    std::string m_volId;
};
};

#endif