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
#include "SmartXSession.h"
#include "common/Constants.h"

namespace {
const double SMARTX_SESSION_LIMIT = 1680;
};

namespace SmartXPlugin {
std::shared_ptr<SmartXSessionCache> SmartXSessionCache::m_instancePtr = nullptr;
std::mutex SmartXSessionCache::m_cacheMutex;

std::shared_ptr<SmartXSession> SmartXSessionCache::GetSmartXSession(
    const std::tuple<std::string, std::string>& smartxInfo)
{
    //DBGLOG("Search SmartXSession from cache. ip: %s, userId: %s, cache size: %d",
    //    std::get<0>(smartxInfo).c_str(), std::get<1>(smartxInfo).c_str(), m_sessionCache.size());
    std::lock_guard<std::mutex> lock(m_cacheMutex);
    auto itr = m_sessionCache.find(smartxInfo);
    if (itr != m_sessionCache.end()) {
        return itr->second;
    }
    WARNLOG("SmartXSession not found in cache.");
    return nullptr;
}

void SmartXSessionCache::AddSmartXSession(std::shared_ptr<SmartXSession> session)
{
    std::lock_guard<std::mutex> lock(m_cacheMutex);
    m_sessionCache[std::make_tuple(session->m_ip, session->m_userId)] = session;
    //DBGLOG("Add SmartXSession success! ip: %s, userId: %s", session->m_ip.c_str(), session->m_userId.c_str());
}

bool SmartXSessionCache::IsSessionRemain()
{
    try {
        std::lock_guard<std::mutex> lock(m_cacheMutex);
        // 添加空指针检查
        //WARNLOG("Checking session remain status, cache size: %zu", m_sessionCache.size());
        return !m_sessionCache.empty();
    } catch (...) {
        ERRLOG("Exception occurred when checking session remain status");
        return false;
    }
}

std::shared_ptr<SmartXSession> SmartXSessionCache::GetLastSmartXSession()
{
    //INFOLOG("Get last SmartXSession");
    std::lock_guard<std::mutex> lock(m_cacheMutex);
    if (!m_sessionCache.empty()) {
        auto iter = m_sessionCache.rbegin();
        auto targetPtr = iter->second;
        //DBGLOG("Get last SmartXSession success!");
        return targetPtr;
    }
    return nullptr;
}

void SmartXSessionCache::EraseSession(const std::tuple<std::string, std::string>& key)
{
    std::lock_guard<std::mutex> lock(m_cacheMutex);
    DBGLOG("Erase session(%s).", std::get<0>(key).c_str());
    m_sessionCache.erase(key);
    return;
}

void SmartXSessionCache::IncreaseRegistreCnt()
{
    std::lock_guard<std::mutex> lock(m_cacheMutex);
    m_useSessionNums++;
}
void SmartXSessionCache::DecreaseRegistreCnt()
{
    std::lock_guard<std::mutex> lock(m_cacheMutex);
    if (m_useSessionNums > 0) {
        m_useSessionNums--;
    }
}

bool SmartXSessionCache::NeedRelease()
{
    std::lock_guard<std::mutex> lock(m_cacheMutex);
    INFOLOG("Use session num: %d.", m_useSessionNums);
    return m_useSessionNums <= 0;
}
};