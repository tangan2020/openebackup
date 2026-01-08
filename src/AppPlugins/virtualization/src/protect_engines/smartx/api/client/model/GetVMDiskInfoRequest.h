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
#ifndef SMARTX_GET_VM_DISK_INFO_REQUEST_H
#define SMARTX_GET_VM_DISK_INFO_REQUEST_H

#include <string>
#include "SmartXRequest.h"

namespace SmartXPlugin {
class GetVMDiskInfoRequest : public SmartXRequest {
public:
    GetVMDiskInfoRequest() {}

    GetVMDiskInfoRequest(const SmartXRequest& req) : SmartXRequest(req) {}
    ~GetVMDiskInfoRequest() {}

    void SetVmDiskId(const std::string &vmDiskId)
    {
        m_vmDiskId = vmDiskId;
    }

    bool BuildBody()
    {       
        m_body = "{ \"where\": { \"id\": \"" + m_vmDiskId + "\" } }";        
        return true;
    }

    std::string GetVmDiskId()
    {
        return m_vmDiskId;
    }

private:
    std::string m_vmDiskId;
};
};

#endif