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
#ifndef APPPLUGINS_VIRTUALIZATION_SMARTXRESOURCEMANAGER_H
#define APPPLUGINS_VIRTUALIZATION_SMARTXRESOURCEMANAGER_H

#include <vector>
#include <map>
#include "protect_engines/smartx/api/client/SmartXClient.h"

using AppProtect::Application;
using AppProtect::ApplicationEnvironment;
using AppProtect::QueryByPage;
using AppProtect::ResourceResultByPage;

namespace SmartXPlugin {

class SmartXResourceManager {
public:
    SmartXResourceManager(const ApplicationEnvironment appEnv, QueryByPage pageInfo,
        std::shared_ptr<SmartXClient> m_Client);
    ~SmartXResourceManager();

    int32_t GetTargetResource(ResourceResultByPage& page, SmartXRequest &req);

protected:    
    bool GetResourceType(std::string &subType);
    int32_t GetOrganization(ResourceResultByPage &page, SmartXRequest &req);
    int32_t GetDatacenter(ResourceResultByPage &page, SmartXRequest &req);
    int32_t GetCluster(ResourceResultByPage &page, SmartXRequest &req);
    int32_t GetHost(ResourceResultByPage &page, SmartXRequest &req);
    int32_t GetVm(ResourceResultByPage &page, SmartXRequest &req);
    int32_t GetDisks(ResourceResultByPage &page, SmartXRequest &req);
    int32_t GetVlans(ResourceResultByPage &page, SmartXRequest &req);
    std::string GetClusterArch(SmartXRequest &req, std::string clusterId);

protected:
    std::map<std::string, std::function<int32_t(
        ApplicationResource &result, const Json::Value &items)>> m_resourceFuncMap;
    Application m_application;
    ApplicationEnvironment m_appEnv;
    QueryByPage m_condition;
    Json::Value m_appExtendInfo;
    std::shared_ptr<SmartXClient> m_smartxClient;
    int m_total;
    std::string m_vmId;
};
}
#endif // APPPLUGINS_VIRTUALIZATION_CNWARERESOURCEMANAGER_H
