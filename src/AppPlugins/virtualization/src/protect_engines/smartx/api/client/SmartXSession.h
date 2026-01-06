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
#ifndef VIRTUALIZATION_PLUGIN_SMARTXSESSION_H
#define VIRTUALIZATION_PLUGIN_SMARTXSESSION_H

#include <vector>
#include <memory>
#include <unordered_map>
#include <algorithm>
#include <tuple>
#include <map>
#include <string>
#include <mutex>
#include "define/Types.h"
#include "json/json.h"
#include "log/Log.h"
#include "common/CleanMemPwd.h"
#include "curl_http/HttpClientInterface.h"

namespace SmartXPlugin {

// StorageSession with mutex
class SmartXSession {
public:
    ~SmartXSession()
    {
        Module::CleanMemoryPwd(m_cookie);
    }
    std::string m_ip;
    std::string m_userId;
    std::string m_cookie;
    std::string m_token;
    std::mutex sessionMutex;
    SmartXSession() noexcept
    {
        m_userId = "";
        m_ip = "";
        m_cookie = "";
    }
    SmartXSession(std::string ip, std::string userId, std::string token)
        : m_ip(ip), m_userId(userId), m_token(token)
    {
    }
    SmartXSession(const SmartXSession &obj)
    {
        this->m_ip = obj.m_ip;
        this->m_token = obj.m_token;
        this->m_userId = obj.m_userId;
    }
    SmartXSession &operator=(const SmartXSession &obj)
    {
        if (this == &obj) {
            return *this;
        }
        this->m_ip = obj.m_ip;
        this->m_token = obj.m_token;
        this->m_userId = obj.m_userId;
        return *this;
    }
};

class SmartXSessionCache {
public:
    ~SmartXSessionCache() {}
    static std::shared_ptr<SmartXSessionCache> GetInstance()
    {
        if (m_instancePtr == nullptr) {
            std::lock_guard<std::mutex> lk(m_cacheMutex);
            m_instancePtr = std::shared_ptr<SmartXSessionCache>(new SmartXSessionCache);
        }
        return m_instancePtr;
    }

    void AddSmartXSession(std::shared_ptr<SmartXSession> session);
    std::shared_ptr<SmartXSession> GetSmartXSession(const std::tuple<std::string, std::string>& smartxInfo);
    std::shared_ptr<SmartXSession> GetLastSmartXSession();
    bool IsSessionRemain();
    void EraseSession(const std::tuple<std::string, std::string>& key);
    void IncreaseRegistreCnt();
    void DecreaseRegistreCnt();
    bool NeedRelease();

private:
    SmartXSessionCache() {}
    SmartXSessionCache(SmartXSessionCache&)=delete;
    SmartXSessionCache& operator=(const SmartXSessionCache&)=delete;

private:
    static std::shared_ptr<SmartXSessionCache> m_instancePtr;
    static std::mutex m_cacheMutex;
    int32_t m_useSessionNums {0};
    std::map<std::tuple<std::string, std::string>, std::shared_ptr<SmartXSession> >
        m_sessionCache = {};
};
};
#endif // VIRTUALIZATION_PLUGIN_SMARTXSESSION_H
