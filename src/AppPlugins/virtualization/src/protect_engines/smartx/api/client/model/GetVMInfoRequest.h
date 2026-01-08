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
#ifndef SMARTX_GET_VM_INFO_REQUEST_H
#define SMARTX_GET_VM_INFO_REQUEST_H

#include <string>
#include "SmartXRequest.h"

namespace SmartXPlugin {
class GetVMInfoRequest : public SmartXRequest {
public:
    GetVMInfoRequest() {}
    ~GetVMInfoRequest() {}

    void SetVmId(const std::string &vmId)
    {
        m_vmId = vmId;
    }

    bool BuildBody()
    {
        if (!m_vmId.empty())
            m_body = "{ \"where\": { \"id\": \"" + m_vmId + "\" } }";
        else
            m_body = "{}";
        return true;
    }

    std::string GetVmId()
    {
        return m_vmId;
    }

private:
    std::string m_vmId;
};
};

#endif