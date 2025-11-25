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
#include <common/JsonHelper.h>
#include <boost/algorithm/string.hpp>
#include <boost/lexical_cast.hpp>
#include <chrono>
#include <sstream>
#include <cstdlib>
#include "system/System.hpp"
#include "curl_http/HttpStatus.h"
#include "protect_engines/smartx/common/Structs.h"
#include "common/utils/Utils.h"
#include "SmartXClient.h"

using namespace VirtPlugin;
namespace SmartXPlugin {
std::mutex g_mutexSession;

namespace {
const std::string MODULE_NAME = "SmartXClient";
const std::string SMARTX_DB_VMINFO = "3";
const int RETRY_TIME = 10;
const int PAGE_START_NUM = 1;
const int64_t SMARTX_AUTH_FAILED = 401;
const int64_t SMARTX_JOB_CONFLICT = 409;
const int64_t UNFINISHED_JOB_EXISTS = 2182;
const int64_t REFRESH_POOL_JOB = 4095;
const int64_t REFRESH_POOL_JOB_CONFLICT = 2382;
const int64_t UNSUPPORT_LUN = 200037;
const int NUM_2 = 2;
}

bool SmartXClient::CheckParams(ModelBase &model)
{
    if (!model.UserInfoIsSet()) {
        ERRLOG("User info does not set. Task id: %s", m_taskId.c_str());
        return false;
    }
    if (!model.EndPointIsSet()) {
        ERRLOG("The param endpoint not be set. Task id: %s", m_taskId.c_str());
        return false;
    }
    return true;
}

int32_t SmartXClient::InitSmartXClient(const ApplicationEnvironment &appEnv)
{
    SetRetryTimes(1); // 使用session会话，不使用restClient的token重试机制
    std::lock_guard<std::mutex> lock(m_mutexCache);
    m_taskId = (appEnv.id);
    if (m_smartxSessionCache == nullptr) {
        m_smartxSessionCache = SmartXSessionCache::GetInstance();
        m_smartxSessionCache->IncreaseRegistreCnt();
    }
    if (m_smartxSessionCache == nullptr) {
        ERRLOG("Init SmartXclient failed! Taskid: %s", appEnv.id.c_str());
        return FAILED;
    }
    DBGLOG("SUCCESS Initiate SmartX client");
    return SUCCESS;
}

int32_t SmartXClient::DoCheckSessionValidity(SmartXRequest &req, std::shared_ptr<SmartXSession> smartxSessionPtr)
{
    if (!CheckParams(req) || smartxSessionPtr == nullptr) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }
    DBGLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    RequestInfo requestInfo;
    requestInfo.m_headerParams["Cookie"] = smartxSessionPtr->m_cookie;
    requestInfo.m_method = "GET";
    requestInfo.m_resourcePath = "https://{smartxAddr}/v2/api/get-version";//使用获取API版本测试session是否有效
    std::string address = req.GetEndpoint();
    requestInfo.m_pathParams["smartxAddr"] = Utils::CheckIpv6Valid(address) ? "[" + address + "]" : address;
    requestInfo.m_pathParams["port"] = req.GetPort();
    requestInfo.m_headerParams["Content-Type"] = "application/json";
    //requestInfo.m_auth = req.GetUserInfo();
    std::shared_ptr<ResponseModel> response = std::make_shared<ResponseModel>();
    SetRetryTimes(1);
    int64_t errorCode;
    std::string errorDes;
    if (CallApi(requestInfo, response, req) != SUCCESS) {
        ERRLOG("Failed to send checksession request. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;       // cert error, CallApi will return FALSE, this scene need judge err code.
    }
    if (response.get() == nullptr) {
        ERRLOG("DoCheckSessionValidity response is empty.Task id: %s", m_taskId.c_str());
        return FAILED;
    }
    // not 200 OK
    if (response->GetHttpStatusCode() != static_cast<uint32_t>(Module::SC_OK) ||
        response->GetStatusCode() != static_cast<uint32_t>(Module::SC_OK)) {
        ERRLOG("Session unvalid, ip(%s) return failed.", req.GetEndpoint().c_str());
        if (m_smartxSessionCache != nullptr) {
            m_smartxSessionCache->EraseSession(std::make_tuple(smartxSessionPtr->m_ip.c_str(),
            smartxSessionPtr->m_userId.c_str()));
        }
        return FAILED;
    }
    DBGLOG("Session valid. Ip: %s", req.GetEndpoint().c_str());
    return SUCCESS;
}

bool SmartXClient::CheckSessionValidity(const std::tuple<std::string, std::string> &smartxInfo,
    SmartXRequest &req, const bool &checkFlag)
{
    std::shared_ptr<SmartXSession> smartxSessionPtr = m_smartxSessionCache->GetSmartXSession(smartxInfo);
    if (smartxSessionPtr == nullptr) {
        DBGLOG("Do not find valid session, %s", m_taskId.c_str());
        return false;
    }
    if (checkFlag && DoCheckSessionValidity(req, smartxSessionPtr) != SUCCESS) {
        WARNLOG("Session is not valid, %s", m_taskId.c_str());
        return false;
    }
    return true;
}

int32_t SmartXClient::GetSessionAndlogin(SmartXRequest &req, RequestInfo &requestInfo,
    int64_t &errorCode, std::string &errorDes, const bool &checkFlag)
{
    std::lock_guard<std::mutex> slock(g_mutexSession);  // 注意不要死锁！
    if (CheckSessionValidity(std::make_tuple(req.GetEndpoint(), req.GetUserInfo().name), req, checkFlag) &&
        SetSession(req, requestInfo)) {
        INFOLOG("Already login to SmartX client! Ip: %s", req.GetEndpoint().c_str());
        return SUCCESS;
    }
    if (Login(req, errorCode, errorDes) != SUCCESS || !SetSession(req, requestInfo)) {
        ERRLOG("Failed login to SmartX client! Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }
    DBGLOG("GetSessionAndlogin success.");
    return SUCCESS;
}

int32_t SmartXClient::CheckAuth(SmartXRequest &req, int64_t &errorCode, std::string &errorDes)
{
    std::lock_guard<std::mutex> slock(g_mutexSession);
    std::shared_ptr<LoginSuccessResponse> response = std::make_shared<LoginSuccessResponse>();

    if (DoLogin(req, errorCode, errorDes, response) != SUCCESS) {
        ERRLOG("Login to smartx failed. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }
    m_smartxSessionPtr = GetResponseSession(response, req);
    if (m_smartxSessionPtr != nullptr) {
        LoginoutSmartX();
        return SUCCESS;
    }
    ERRLOG("GetResponseSession failed!");
    return FAILED;
}

int32_t SmartXClient::DoLogin(SmartXRequest &req, int64_t &errorCode, std::string &errorDes,
    std::shared_ptr<ResponseModel> response)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_resourcePath = "https://{smartxAddr}/v2/api/login";
    std::string address = req.GetEndpoint();
    requestInfo.m_pathParams["smartxAddr"] = Utils::CheckIpv6Valid(address) ? "[" + address + "]" : address;
    requestInfo.m_headerParams["Content-Type"] = "application/json";
    requestInfo.m_queryParams = {};
    requestInfo.m_auth = req.GetUserInfo();
    if (!BuildLoginBody(requestInfo.m_body)) {
        ERRLOG("Failed to build login body. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }

    //DBGLOG("Login Req string: %s", requestInfo.m_body.c_str());
    
    SetRetryTimes(1);
    if (CallApi(requestInfo, response, req) != SUCCESS) {
        ParseResonseBody(response, errorCode, errorDes, req);
        ERRLOG("Failed to send request. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;       // cert error, CallApi will return FALSE, this scene need judge err code.
    }
    if (ParseResonse(response, errorCode, errorDes, req) != SUCCESS) {
        ParseResonseBody(response, errorCode, errorDes, req);
        return FAILED;
    }
    INFOLOG("Login and refresh session. Ip: %s", req.GetEndpoint().c_str());
    return SUCCESS;
}

int32_t SmartXClient::Login(SmartXRequest &req, int64_t &errorCode, std::string &errorDes)
{
    //DBGLOG("Login(): Begin.");
    std::shared_ptr<LoginSuccessResponse> response = std::make_shared<LoginSuccessResponse>();
    //DBGLOG("Login(): Before DoLogin.");
    if (DoLogin(req, errorCode, errorDes, response) != SUCCESS)
    {
        ERRLOG("Login to smartx failed. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }
    else
    {
        if (!response->Serial())
        {
            ERRLOG("Serialize Login Success failed!");
            return FAILED;
        }
        m_token = response->GetToken();
        //INFOLOG("Get token success.[%s]", m_token.c_str());
        if (RefreshSession(response, req))
        {
            ERRLOG("Failed to refresh session. Ip: %s", req.GetEndpoint().c_str());
            return FAILED;
        }
    }
    INFOLOG("Login and refresh session. Ip: %s", req.GetEndpoint().c_str());
    return SUCCESS;
}

bool SmartXClient::ParseResonseBody(const std::shared_ptr<ResponseModel> &response, int64_t &errorCode,
    std::string &errorDes, const SmartXRequest &req)
{
    if (response.get() == nullptr) {
        ERRLOG("Return response is empty.Task id: %s", m_taskId.c_str());
        return false;
    }
    LoginResponseBody bodyValue;
    if (Module::JsonHelper::JsonStringToStruct(response->GetBody(), bodyValue)) {
        ERRLOG("Transfer LoginResponseBody failed, %s", m_taskId.c_str());
        errorCode = bodyValue.m_errorCode;
        errorDes = bodyValue.m_message;
    } 
    LoginErrorResponseBody errorBody;
    if (Module::JsonHelper::JsonStringToStruct(response->GetBody(), errorBody)) {
        errorCode = errorBody.m_status;
        errorDes = errorBody.m_message;
        // 可以进一步检查 props 中的具体错误代码
        if (!errorBody.m_props.m_login.m_code.empty()) {
            errorDes += " (" + errorBody.m_props.m_login.m_code + ")";
        }
        return true;
    }
    {
        errorCode = response->GetErrCode();
        errorDes = response->GetErrString();
    }
    return true;
}

int32_t SmartXClient::ParseResonse(const std::shared_ptr<ResponseModel> &response, int64_t &errorCode,
    std::string &errorDes, const SmartXRequest &req)
{
    if (response.get() == nullptr) {
        ERRLOG("Return response is empty.Task id: %s", m_taskId.c_str());
        return FAILED;
    }
    // curl success, http response success
    if (response->Success()) {
        DBGLOG("curl success and http success. Task id: %s", m_taskId.c_str());
        return SUCCESS;
    }

    if (ParseErrorBody(response, errorCode, errorDes)) {
        ERRLOG("ParseErrorBody failed, %s", m_taskId.c_str());
        return FAILED;
    }

    // not 200 OK
    if (response->GetStatusCode() != static_cast<uint32_t>(Module::SC_OK)) {
        ERRLOG("Request ip(%s) return failed.", req.GetEndpoint().c_str());
        return FAILED;
    }

    // 1.curl success,http response error with http status codes
    if (response->GetErrCode() == 0) {
        errorDes = response->GetHttpStatusDescribe(); // http status error description
        errorCode = response->GetErrCode();
        ERRLOG("Curl ok,HttpStatusCode: %d, Http response error. Error is %s, Task id: %s",
            response->GetHttpStatusCode(), errorDes.c_str(), m_taskId.c_str());
        return FAILED;
    // 2.curl error,need directly retry
    } else {
        errorDes = response->GetErrString();
        errorCode = response->GetErrCode();
        ERRLOG(" Curl error. errorCode: %d errorDes: %s, Task id: %s",
            errorCode, errorDes.c_str(), m_taskId.c_str());
        return FAILED;
    }

    return FAILED;
}

int32_t SmartXClient::ParseErrorBody(
    const std::shared_ptr<ResponseModel> &response, int64_t &errorCode, std::string &errorDes)
{
    if (!Module::JsonHelper::JsonStringToStruct(response->GetBody(), m_rspErrMsg)) {
        ERRLOG("Transfer Response Body failed, %s", m_taskId.c_str());
        return FAILED;
    }
    errorCode = -1;//m_rspErrMsg.GetErrCode();
    errorDes = m_rspErrMsg.GetErrString();
    return SUCCESS;
}

std::shared_ptr<SmartXSession> SmartXClient::GetResponseSession(
    const std::shared_ptr<LoginSuccessResponse> &response, SmartXRequest &req)
{
    response->Serial();
    if (response->GetToken().empty()) {
        ERRLOG("Parse token failed, token is empty.");
        return nullptr;
    }
    std::string tk = response->GetToken();
    //DBGLOG("Get token success. token: %s", tk.c_str());

    std::shared_ptr<SmartXSession> sessionPtr = std::make_shared<SmartXSession>(
        req.GetEndpoint(), req.GetUserInfo().name, tk);
    DBGLOG("Create SmartXSession success! ip: %s, userId: %s", sessionPtr->m_ip.c_str(),
           sessionPtr->m_userId.c_str());
    return sessionPtr;
}

int32_t SmartXClient::RefreshSession(const std::shared_ptr<LoginSuccessResponse> &response, SmartXRequest &req)
{
    //response->SetCookies({m_token}); // clear cookies to avoid reuse old cookies
    std::shared_ptr<SmartXSession> sessionPtr = GetResponseSession(response, req);
    //sessionPtr->m_token = m_token;
    if (sessionPtr != nullptr)  {
        m_smartxSessionCache->AddSmartXSession(sessionPtr);
        return SUCCESS;
    }
    ERRLOG("RefreshSession token failed, token is empty.");
    return FAILED;
}

void SmartXClient::ForceLogOut(const SmartXRequest &request)
{
    /*std::lock_guard<std::mutex> slock(g_mutexSession);
    if (m_smartxSessionCache == nullptr) {
        WARNLOG("Pointer m_smartxSessionCache nullptr!");
        return;
    }
    m_smartxSessionPtr = m_smartxSessionCache->GetSmartXSession(
        std::make_tuple(request.GetEndpoint(), request.GetUserInfo().name));
    // try to get the last session that this smartx client used
    if (m_smartxSessionPtr != nullptr) {
        INFOLOG("The last client using session, trigger loginOut");
        if (!LoginoutSmartX()) {
            WARNLOG("Login out SmartX failed! Ip:%s", m_smartxSessionPtr->m_ip.c_str());
        }
        m_smartxSessionCache->EraseSession(std::make_tuple(m_smartxSessionPtr->m_ip.c_str(),
            m_smartxSessionPtr->m_userId.c_str()));
    } else {
        INFOLOG("Session is nullptr, skip loginOut");
    }*/
    return;
}

int32_t SmartXClient::Loginout()
{
    std::lock_guard<std::mutex> slock(g_mutexSession);
    if (m_smartxSessionCache == nullptr) {
        WARNLOG("Pointer m_smartxSessionCache nullptr!");
        return SUCCESS;
    }
    if (!m_smartxSessionCache->NeedRelease()) {
        INFOLOG("SessionCache no need release!");
        return SUCCESS;
    }
    // try to get the last session that this smartx client used
    while (m_smartxSessionCache->IsSessionRemain()) {
        m_smartxSessionPtr = m_smartxSessionCache->GetLastSmartXSession();
        if (m_smartxSessionPtr != nullptr && m_smartxSessionPtr.use_count() <= NUM_2) {
            INFOLOG("The last client using session, trigger loginOut");
            if (!LoginoutSmartX()) {
                WARNLOG("Login out SmartX failed! Ip:%s", m_smartxSessionPtr->m_ip.c_str());
                return FAILED;
            }
            m_smartxSessionCache->EraseSession(std::make_tuple(m_smartxSessionPtr->m_ip.c_str(),
                m_smartxSessionPtr->m_userId.c_str()));
        } else {
            DBGLOG("No Session is being used by other clients, skip loginOut");
        }
    }
    return SUCCESS;
}

bool SmartXClient::LoginoutSmartX()
{   //SmartX不支持logout接口
    /*int64_t errorCode;
    std::string errorDes;
    for (int retryTimes = RETRY_TIME; retryTimes > 0;) {
        if (m_smartxSessionPtr == nullptr) {
            ERRLOG("m_smartxSessionPtr nullptr.");
            return false;
        }
        retryTimes--;
        SmartXRequest req;
        RequestInfo requestInfo;
        requestInfo.m_method = "POST";
        requestInfo.m_resourcePath = "https://{smartxAddr}/v2/api/logout";
        requestInfo.m_pathParams["smartxAddr"] = Utils::CheckIpv6Valid(m_smartxSessionPtr->m_ip) ? "[" +
            m_smartxSessionPtr->m_ip + "]" : m_smartxSessionPtr->m_ip;
        requestInfo.m_pathParams["port"] = m_smartxSessionPtr->m_port;
        requestInfo.m_headerParams["Content-Type"] = "application/json";
        requestInfo.m_queryParams = {};
        requestInfo.m_auth = req.GetUserInfo();
        requestInfo.m_headerParams["Cookie"] = m_smartxSessionPtr->m_cookie;
        std::shared_ptr<ResponseModel> response = std::make_shared<ResponseModel>();
        if (CallApi(requestInfo, response, req) != SUCCESS) {
            WARNLOG("Failed to send request. Ip: %s", m_smartxSessionPtr->m_ip.c_str());
            continue;       // cert error, CallApi will return FALSE, this scene need judge err code.
        }
        if (response.get() == nullptr) {
            ERRLOG("Return response is empty.Task id: %s", m_taskId.c_str());
            return false;
        }
        int32_t iRet = ParseResonse(response, errorCode, errorDes, req);
        if (iRet == SUCCESS) {
            INFOLOG("Unlogin. Ip: %s", m_smartxSessionPtr->m_ip.c_str());
            return true;
        }
    }
    ERRLOG("Failed to unlogin. Ip: %s", m_smartxSessionPtr->m_ip.c_str());
    return false;*/
    return true;
}

int32_t SmartXClient::GetVersionInfo(SmartXRequest &req, ApplicationEnvironment &returnEnv)
{
    std::shared_ptr<ResponseModel> response = GetVersionInfo(req);
    if (response == nullptr) {
        ERRLOG("Response get nullptr.");
        return FAILED;
    }
    if (!SetVersionInfoResonse(response, returnEnv)) {
        ERRLOG("Failed to send get version info request.");
        return FAILED;
    }
    return SUCCESS;
}

std::shared_ptr<ResponseModel> SmartXClient::GetVersionInfo(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "get-version";

    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_resourcePath = "https://{smartxAddr}/v2/api/get-version";
    std::string address = req.GetEndpoint();
    requestInfo.m_pathParams["smartxAddr"] = Utils::CheckIpv6Valid(address) ? "[" + address + "]" : address;
    requestInfo.m_headerParams["Content-Type"] = "text/html";
    requestInfo.m_headerParams["accept"] = "application/json";
    requestInfo.m_queryParams = {};
    //requestInfo.m_auth = req.GetUserInfo();
    std::shared_ptr<ResponseModel> response = std::make_shared<ResponseModel>();
    std::string errorDes;
    int64_t errorCode;   
    SetRetryTimes(1);
    if (CallApi(requestInfo, response, req) != SUCCESS) {
        ParseResonseBody(response, errorCode, errorDes, req);
        ERRLOG("Failed to send request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    return response;
}

int32_t SmartXClient::GetResource(SmartXRequest &req, std::shared_ptr<ResponseModel> response,
    const QueryByPage &pageInfo, SmartXType parentType)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return  FAILED;
    }
    INFOLOG("GetResource url: %s", req.url.c_str());
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    /*requestInfo.m_queryParams["needPoolName"] = "True";
    requestInfo.m_queryParams["needClusterName"] = "True";
    requestInfo.m_queryParams["needHostName"] = "True";
    requestInfo.m_queryParams["needDiskInfo"] = "True";
    requestInfo.m_queryParams["needInterface"] = "True";
    requestInfo.m_queryParams["size"] = std::to_string(pageInfo.pageSize);
    requestInfo.m_queryParams["start"] = std::to_string(pageInfo.pageNo);
    if (!req.GetDomain().empty()) {
        requestInfo.m_queryParams["nameLike"] = req.GetDomain();
    }
    SetResourceParams(requestInfo, req, parentType);*/
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return FAILED;
    }
    INFOLOG("GetResource success. response: %s", response->GetBody().c_str());
    return SUCCESS;
}

/*std::shared_ptr<AssociateResponse> SmartXClient::PostVMTagsInfo(SmartXRequest &req, const QueryByPage &pageInfo)
{
    
    if (!CheckParams(req)) {
        ERRLOG("Failed to check PostVMTagsInfo param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/tag/tags/associate";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    Json::Value tagJson;
    tagJson["size"] = pageInfo.pageSize;
    tagJson["start"] = pageInfo.pageNo;
    tagJson["sort"] = "";
    tagJson["order"] = "asc";
    Json::FastWriter writer;
    if (!req.BuildBody(writer.write(tagJson))) {
        ERRLOG("Struct of snap info to Json body failed!");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<AssociateResponse> response = std::make_shared<AssociateResponse>();
    if (response == nullptr) {
        ERRLOG("Create PostVMTagsInfo pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send PostVMTagsInfo request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }

    if (!response->Serial()) {
        ERRLOG("Get SmartX PostVMTagsInfo taskId fail");
        return nullptr;
    }
    DBGLOG("Get SmartX PostVMTagsInfo success, domainId is: %s!", req.GetDomainId().c_str());
    return response;
    return nullptr;
}*/

std::shared_ptr<CreateSnapshotResponse> SmartXClient::CreateSnapshot(CreateSnapshotRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/create-vm-snapshot";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";

    if (req.CustomSnapshotReqToJson() != SUCCESS) {
        ERRLOG("Struct of snap info to Json body failed!");
        return nullptr;
    }

    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<CreateSnapshotResponse> response = std::make_shared<CreateSnapshotResponse>();
    if (response == nullptr) {
        ERRLOG("Create CreateSnapshotResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send CreateSnapshot request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }

    if (!response->Serial()) {
        ERRLOG("Get SmartX CreateSnapshot taskId fail");
        return nullptr;
    }
    auto res = response->GetResponses();
    m_smartxTaskId = res.m_responses[0].m_taskId;
    DBGLOG("Get SmartX CreateSnapshot taskId success : %s!", m_smartxTaskId.c_str());
    return response;
}

std::shared_ptr<InquiriesSnapshotResponse> SmartXClient::InquiriesSnapshot(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/get-vm-snapshots";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody(BUILD_ID_BODY(req.GetResourceId()));
    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<InquiriesSnapshotResponse> response = std::make_shared<InquiriesSnapshotResponse>();
    if (response == nullptr) {
        ERRLOG("Create InquiriesSnapshotDetailResponse pointer failed.");
        return nullptr;
    }

    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send InquiriesSnapshot request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }

    if (!response->Serial()) {
        ERRLOG("Get SmartX InquiriesSnapshot info fail");
        return nullptr;
    }
    //auto res = response->GetInquiriesSnapshotInfo();
    //DBGLOG("Get SmartX InquiriesSnapshot id: %s, name:%s", res.m_id.c_str(), res.m_name.c_str());
    return response;
}


std::shared_ptr<AttachvolumeSnapshotResponse> SmartXClient::AttachVolumeSnapshot(AttachVolumeSnapshotRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Attach disk to vm %s, %s", req.GetVmId().c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/add-vm-disk";
    RequestInfo requestInfo;

    if (req.MountDiskReqToJson() != SUCCESS) {
        ERRLOG("Struct of MountDiskReq to Json body failed!");
        return nullptr;
    }

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<AttachvolumeSnapshotResponse> response = std::make_shared<AttachvolumeSnapshotResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %d, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    DBGLOG("Get SmartX AttachVolumeSnapshot taskId success, domainId is: %s!", req.GetDomainId().c_str());
    return response;
}

std::shared_ptr<AsyncVMTaskResponse> SmartXClient::AddDisk(AddDiskRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/add-vm-disk";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    if (req.GetAddDiskReqString() != SUCCESS) {
        ERRLOG("Format request body failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<AsyncVMTaskResponse> response = std::make_shared<AsyncVMTaskResponse>();
    if (response == nullptr) {
        ERRLOG("AddDiskResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send AddDisk request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Get SmartX AddDisk taskId fail");
        return nullptr;
    }
    DBGLOG("Get SmartX AddDisk taskId success, domainId is: %s!", req.GetDomainId().c_str());
    return response;
}

std::shared_ptr<CreateVolumeResponse> SmartXClient::CreateVolume(CreateVolumeRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/create-vm-volume";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    if (req.GetCreateVolumeReqString() != SUCCESS) {
        ERRLOG("Format request body failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<CreateVolumeResponse> response = std::make_shared<CreateVolumeResponse>();
    if (response == nullptr) {
        ERRLOG("CreateVolumeResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send CreateVolume request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Get SmartX CreateVolume taskId fail");
        return nullptr;
    }
    DBGLOG("Get SmartX CreateVolume taskId success, domainId is: %s!", req.GetDomainId().c_str());
    return response;
}

/*std::shared_ptr<AssociateHostResponse> SmartXClient::AssociateHost(AssociateHostRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/storage/stores/{storeId}/hosts/rel";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["storeId"] = req.GetStoreId();
    if (req.AssociateHostRequestToJson() != SUCCESS) {
        ERRLOG("Struct of Associate Host to json body failed!");
        return nullptr;
    }

    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<AssociateHostResponse> response = std::make_shared<AssociateHostResponse>();
    if (response == nullptr) {
        ERRLOG("AssociateHostResponse pointer failed. ");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send AssociateHost request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }

    if (!response->Serial()) {
        ERRLOG("Get SmartX AssociateHost hostIdList fail");
        return nullptr;
    }
    DBGLOG("Get SmartX AssociateHost hostId success, hostIdList is: %s!", req.GetStoreId().c_str());
    return response;
    return nullptr;
}*/

/*std::shared_ptr<RemoveAssociateHostResponse> SmartXClient::RemoveAssociateHost(RemoveAssociateHostRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/storage/stores/{storeId}/hosts/rel/remove";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["storeId"] = req.GetStoreId();
    if (req.RemoveAssociateHostRequestToJson() != SUCCESS) {
        ERRLOG("Struct of RemoveAssociate Host to json body failed!");
        return nullptr;
    }
    requestInfo.m_body = req.GetReqBody();
    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<RemoveAssociateHostResponse> response = std::make_shared<RemoveAssociateHostResponse>();
    if (response == nullptr) {
        ERRLOG("RemoveAssociateHostResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send RemoveAssociateHost request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }

    if (!response->Serial()) {
        ERRLOG("Get SmartX RemoveAssociateHost hostIdList fail");
        return nullptr;
    }
    DBGLOG("Get SmartX RemoveAssociateHost hostId success, hostIdList is: %s!", req.GetStoreId().c_str());
    return response;
    return nullptr;
}*/

std::shared_ptr<OrganizationResponse> SmartXClient::GetOrganizationInfo(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/get-organizations";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_body = BUILD_ID_BODY(req.GetResourceId());
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<OrganizationResponse> response = std::make_shared<OrganizationResponse>();
    if (response == nullptr) {
        ERRLOG("OrganizationResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send OrganizationResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serial SmartX OrganizationResponse fail");
        return nullptr;
    }
    DBGLOG("Get SmartX OrganizationResponse success");
    return response;
}

std::shared_ptr<DatacenterResponse> SmartXClient::GetDatacenterInfo(SmartXRequest &req)
{
    INFOLOG("Begin to get datacenter info");
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/get-datacenters";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_body = BUILD_ID_BODY(req.GetResourceId());
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<DatacenterResponse> response = std::make_shared<DatacenterResponse>();
    if (response == nullptr) {
        ERRLOG("DatacenterResponse pointer failed.");
        return nullptr;
    }
    INFOLOG("Before SendRequest to get datacenter info");
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send DatacenterResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    INFOLOG("After SendRequest to get datacenter info");
    if (!response->Serial()) {
        ERRLOG("Serial SmartX DatacenterResponse fail");
        return nullptr;
    }
    INFOLOG("Get SmartX DatacenterResponse success");
    return response;
}

std::shared_ptr<ClusterResponse> SmartXClient::GetClusterInfo(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/get-clusters";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_body = BUILD_ID_BODY(req.GetResourceId());
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<ClusterResponse> response = std::make_shared<ClusterResponse>();
    if (response == nullptr) {
        ERRLOG("ClusterResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send ClusterResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serial SmartX ClusterResponse fail");
        return nullptr;
    }
    DBGLOG("Get SmartX ClusterResponse success");
    auto ret = response->GetClusterInfo();
    DBGLOG("Cluster in Datacenter id:%s, name:%s", ret.m_responses.front().m_datacenters.front().m_id.c_str(), ret.m_responses.front().m_datacenters.front().m_name.c_str());
            
    return response;
}

std::shared_ptr<GetCountResponse> SmartXClient::CheckNameUnique(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/get-vms-connection";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody("{ \"where\": { \"name\": \"" + req.GetResourceId() + "\" } }");
    requestInfo.m_body = req.GetBody();

    std::shared_ptr<GetCountResponse> response = std::make_shared<GetCountResponse>();
    if (response == nullptr) {
        ERRLOG("Create CheckNameUniqueResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    INFOLOG("SmartXClient get vm name(%s) count success!", UrlEncode(req.GetResourceId()).c_str());
    return response;
}

std::shared_ptr<HostResponse> SmartXClient::GetHostInfo(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/get-hosts";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_body = BUILD_ID_BODY(req.GetResourceId());
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<HostResponse> response = std::make_shared<HostResponse>();
    if (response == nullptr) {
        ERRLOG("HostResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send HostResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serial SmartX HostResponse fail");
        return nullptr;
    }
    DBGLOG("Get SmartX HostResponse success");
    return response;
}




/*std::shared_ptr<StoragePoolResponse> SmartXClient::SearchStoragePool(SmartXRequest &req,
    const std::string &hostId, const std::string &nameLike, const NameType &nameType)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/storage/storagePools";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_queryParams["hostId"] = hostId;
    requestInfo.m_queryParams["order"] = "desc";
    requestInfo.m_queryParams["nameType"] = std::to_string(static_cast<int32_t>(nameType));
    requestInfo.m_queryParams["nameLike"] = nameLike;
    requestInfo.m_queryParams["isPaginate"] = false;
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<StoragePoolResponse> response = std::make_shared<StoragePoolResponse>();
    if (response == nullptr) {
        ERRLOG("StoragePoolResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send StoragePoolResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serial SmartX StoragePoolResponse fail");
        return nullptr;
    }
    DBGLOG("Get SmartX StoragePoolResponse success, hostIdList is: %s!", hostId.c_str());
    return response;
    return nullptr;
}*/

/*std::shared_ptr<PortGroupResponse> SmartXClient::GetPortGroupInfo(SmartXRequest &req,
    const std::string &hostId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/compute/hosts/{hostId}/portGroups";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_pathParams["hostId"] = hostId;
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<PortGroupResponse> response = std::make_shared<PortGroupResponse>();
    if (response == nullptr) {
        ERRLOG("PortGroupResponse pointer failed.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send PortGroupResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serial SmartX PortGroupResponse fail");
        return nullptr;
    }
    DBGLOG("Get SmartX PortGroupResponse success, hostIdList is: %s!", hostId.c_str());
    return response;
    return nullptr;
}*/

void SmartXClient::SetResourceParams(RequestInfo &requestInfo, SmartXRequest &req, SmartXType &parentType)
{
    /*switch (parentType) {
        case SmartXType::All:
            break;
        case SmartXType::Pool:
            requestInfo.m_queryParams["poolId"] = req.GetResourceId();
            break;
        case SmartXType::Cluster:
            requestInfo.m_queryParams["clusterId"] = req.GetResourceId();
            break;
        case SmartXType::Host:
            requestInfo.m_queryParams["hostId"] = req.GetResourceId();
            break;
        default:
            WARNLOG("No such resource type %d", parentType);
            return;
    }*/
}

int32_t SmartXClient::SendRequest(std::shared_ptr<ResponseModel> response, SmartXRequest &req,
    RequestInfo &requestInfo, std::string &errorDes, int64_t &errorCode)
{
    requestInfo.m_resourcePath = "https://{smartxAddr}" + req.url;
    std::string address = req.GetEndpoint();
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["smartxAddr"] = Utils::CheckIpv6Valid(address) ? "[" + address + "]" : address;
    requestInfo.m_headerParams["Authorization"] = m_token;
    requestInfo.m_headerParams["Content-Type"] = "application/json";
    requestInfo.m_headerParams["Content-Language"] = "en-US";
    requestInfo.m_body = req.GetBody();
    requestInfo.m_auth = req.GetUserInfo();
    int32_t retryNum = 0;
    if (GetSessionAndlogin(req, requestInfo, errorCode, errorDes) != SUCCESS) {
        ERRLOG("Retry login and set session failed. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }
    while (retryNum < RETRY_TIME) {
        INFOLOG("send request for %d time to %s, %s", (retryNum + 1),
            WIPE_SENSITIVE(req.url).c_str(), m_taskId.c_str());
            DBGLOG("Request body: %s", requestInfo.m_body.c_str());
        if (DoSendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
            m_error.m_errorCode = errorCode;
            m_error.m_message = errorDes;
            WARNLOG("Do send request failed. Url: %s, http status: %d, errCode: %d, error message: %s, %s",
                requestInfo.m_resourcePath.c_str(), response->GetHttpStatusCode(),
                errorCode, errorDes.c_str(), m_taskId.c_str());
            if (NeedRetry(response, req, requestInfo, errorDes, errorCode)) {
                DelayTimeSendRequest();
                ++retryNum;
            } else {
                break;
            }
        } else {
            return SUCCESS;
        }
    }
    ERRLOG("send request failed.");
    if (!Module::JsonHelper::JsonStringToStruct(response->GetBody(), m_error)) {
        ERRLOG("Transfer SmartXError failed, %s", m_taskId.c_str());
        return FAILED;
    }
    return FAILED;
}

bool SmartXClient::NeedRetry(std::shared_ptr<ResponseModel> response, SmartXRequest &req,
    RequestInfo &requestInfo, std::string &errorDes, int64_t &errorCode)
{
    std::string retryErrorCode = Module::ConfigReader::getString("SmartXConfig", "RetryErrorCode");
    if (response->GetHttpStatusCode() == SMARTX_AUTH_FAILED &&
        ResponseSuccessHandle(req, requestInfo, response, errorDes, errorCode) == SUCCESS) {
        return true;
    }
    if (response->GetHttpStatusCode() == SMARTX_JOB_CONFLICT &&
        (retryErrorCode.find(std::to_string(errorCode)) != std::string::npos)) {
        WARNLOG("Url: %s, http status: %d, errCode: %d, error message: %d, request conflicts. %s",
            requestInfo.m_resourcePath.c_str(), SMARTX_JOB_CONFLICT,
            errorCode, errorDes.c_str(), m_taskId.c_str());
        return true;
    }
    if (response->GetErrCode() != 0 || errorCode == UNSUPPORT_LUN) {
        WARNLOG(" Url: %s, http status: %d, errCode: %d, error message: %d, request conflicts. %s",
            requestInfo.m_resourcePath.c_str(), response->GetHttpStatusCode(),
            response->GetErrCode(), response->GetErrString().c_str(), m_taskId.c_str());
        return true;
    }
    ERRLOG(" Url: %s, http status: %d, errCode: %d, error message: %d, request conflicts. %s",
        requestInfo.m_resourcePath.c_str(), response->GetHttpStatusCode(),
        response->GetErrCode(), response->GetErrString().c_str(), m_taskId.c_str());
    return false;
}

SmartXError SmartXClient::GetErrorCode()
{
    return m_error;
}

int32_t SmartXClient::DoSendRequest(std::shared_ptr<ResponseModel> response, SmartXRequest &req,
    RequestInfo &requestInfo, std::string &errorDes, int64_t &errorCode)
{
    if (CallApi(requestInfo, response, req) != SUCCESS) {
        ERRLOG("Failed to send request. Task id: %s", m_taskId.c_str());
        ParseResonse(response, errorCode, errorDes, req);
        return FAILED;
    }
    int32_t iRet = ParseResonse(response, errorCode, errorDes, req);
    if (iRet == SUCCESS) {
        return iRet;
    }
    return FAILED;
}

void SmartXClient::DelayTimeSendRequest()
{
    auto now = std::chrono::steady_clock::now();
    while ((double(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() -
        now).count()) * std::chrono::microseconds::period::num / std::chrono::microseconds::period::den) <
        m_retryIntervalTime) {
        INFOLOG("Waiting for smartx client ... ");
        sleep(1);
    }
    return;
}

int32_t SmartXClient::ResponseSuccessHandle(SmartXRequest &req, RequestInfo &requestInfo,
    std::shared_ptr<ResponseModel> &response, std::string &errorDes, int64_t &errorCode)
{
    if (GetSessionAndlogin(req, requestInfo, errorCode, errorDes, true) != SUCCESS) {
        ERRLOG("Retry login and set session failed. Ip: %s", req.GetEndpoint().c_str());
        return FAILED;
    }
    return SUCCESS;
}

bool SmartXClient::SetVersionInfoResonse(const std::shared_ptr<ResponseModel> &response,
    ApplicationEnvironment &returnEnv)
{
    if (response->GetStatusCode() != static_cast<uint32_t>(Module::SC_OK)) {
        ERRLOG("Request VersionInfo return failed. Task id: %s", m_taskId.c_str());
        return false;
    }
    /*SmartXVersionInfo resBody;
    if (!Module::JsonHelper::JsonStringToStruct(response->GetBody(), resBody)) {
        ERRLOG("Transfer SmartXVersionInfo failed, %s", m_taskId.c_str());
        return false;
    }*/
    Json::Value body;
    body["productVersion"] = response->GetBody();
    Json::FastWriter writer;
    returnEnv.__set_extendInfo(writer.write(body));
    return true;
}

bool SmartXClient::SetSession(const SmartXRequest &request, RequestInfo &requestInfo)
{
    if (m_smartxSessionCache == nullptr) {
        ERRLOG("SetSession pointer error. Task id: %s", m_taskId.c_str());
        return false;
    }
    std::shared_ptr<SmartXSession> smartxSessionPtr = m_smartxSessionCache->GetSmartXSession(
        std::make_tuple(request.GetEndpoint(), request.GetUserInfo().name));
    if (smartxSessionPtr == nullptr) {
        ERRLOG("Cache Session pointer error. Task id: %s", m_taskId.c_str());
        return false;
    }
    requestInfo.m_headerParams["Authorization"] = smartxSessionPtr->m_token;
    return true;
}

bool SmartXClient::BuildLoginBody(std::string &body)
{
    LoginRequestBody loginBody;
    loginBody.m_username = m_auth.authkey;
    loginBody.m_source = "LOCAL";
    loginBody.m_password = m_auth.authPwd;
    std::string reqBody;
    if (!Module::JsonHelper::StructToJsonString(loginBody, reqBody)) {
        ERRLOG("Convert LoginRequestBody to json string failed");
        return false;
    }
    body = reqBody;
    return true;
}

std::string SmartXClient::UrlEncode(const std::string& str)
{
    std::ostringstream escaped;
    escaped.fill('0');
    escaped << std::hex;

    for (auto c : str) {
        // Keep alphanumeric and other safe characters intact
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            escaped << c;
        } else {
            // Any other characters are percent-encoded
            escaped << std::uppercase;
            escaped << '%' << std::setw(NUM_2) << int((unsigned char) c);
            escaped << std::nouppercase;
        }
    }

    return escaped.str();
}


/*std::shared_ptr<VolExistResponse> SmartXClient::StorageVolumesExist(SmartXRequest &request,
    const std::string &volname)
{
    if (!CheckParams(request)) {
        ERRLOG("Failed to check param. Ip: %s", request.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("StorageVolumesExist SmartX client ip: %s", request.GetEndpoint().c_str());
    request.url = "/v2/api/storage/storagePools/{storagePoolId}/volName/exist";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_pathParams["storagePoolId"] = request.GetDomain();
    requestInfo.m_queryParams["name"] = UrlEncode(volname);

    std::shared_ptr<VolExistResponse> response = std::make_shared<VolExistResponse>();
    if (response == nullptr) {
        ERRLOG("Create VolExistResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, request, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Check name unique success!");
    return response;
}*/

std::shared_ptr<GetVMInfoResponse> SmartXClient::GetVMInfo(SmartXRequest &req)
{
    DBGLOG("GetVMInfo SmartX Endport ip: %s, user:%s", req.GetEndpoint().c_str(), req.GetUserInfo().name.c_str());
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }    
    req.url = "/v2/api/get-vms";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody( BUILD_ID_BODY(req.GetResourceId()));
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    std::shared_ptr<GetVMInfoResponse> response = std::make_shared<GetVMInfoResponse>();
    if (response == nullptr) {
        ERRLOG("Create GetVMInfoResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request, errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    //DBGLOG("Get SmartX client info success, vmId is: %s!", req.GetVmId().c_str());
    return response;
}

std::shared_ptr<GetVMDiskInfoResponse> SmartXClient::GetVMDiskInfo(GetVMDiskInfoRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/get-vm-disks";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody();
    requestInfo.m_body = req.GetBody();
    

    std::shared_ptr<GetVMDiskInfoResponse> response = std::make_shared<GetVMDiskInfoResponse>();
    if (response == nullptr) {
        ERRLOG("Create GetVMDiskInfoResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request, GetResourceId() is: %s. errorCode is %lld, errorDes is %s.",
            req.GetResourceId().c_str(), errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Get SmartX disk info on vm success, resourceId is: %s!", req.GetResourceId().c_str());
    return response;
}


std::shared_ptr<GetVMVolumeInfoResponse> SmartXClient::GetVMVolumeInfo(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/get-vm-volumes";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody(BUILD_ID_BODY(req.GetResourceId()));
    DBGLOG("GetVMVolumeInfo Req  body:%s", req.GetBody().c_str());

    std::shared_ptr<GetVMVolumeInfoResponse> response = std::make_shared<GetVMVolumeInfoResponse>();
    if (response == nullptr) {
        ERRLOG("Create GetVMVolumeInfoResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request, domainId is: %s. errorCode is %lld, errorDes is %s.",
            req.GetDomainId().c_str(), errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Get SmartX volume info on vm success, volume id is: %s!", req.GetResourceId().c_str());
    return response;
}
std::shared_ptr<GetDiskInfoOnStorageResponse> SmartXClient::GetDiskInfoOnStorage(GetDiskInfoOnStorageRequest &req)
{
    /*if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storageVolumes/{volId}";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody();
    requestInfo.m_body = req.GetBody();

    std::shared_ptr<GetDiskInfoOnStorageResponse> response = std::make_shared<GetDiskInfoOnStorageResponse>();
    if (response == nullptr) {
        ERRLOG("Create GetDiskInfoOnStorageResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS &&
        response->GetStatusCode() != static_cast<uint32_t>(Module::SC_CONFLICT)) {
        ERRLOG("Failed to send request, domainId is: %s, errorCode is %lld, errorDes is %s.",
            req.GetVolId().c_str(), errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Get SmartX disk info on storage success, VolId is: %s!", req.GetVolId().c_str());
    return response;*/
    return nullptr;
}

/*std::shared_ptr<StorageVolumeResponse> SmartXClient::GetStorageVolume(SmartXRequest &req,
    const std::string &storageId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storagePools/{storageId}/storageVolumes";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_pathParams["storageId"] = storageId;

    std::shared_ptr<StorageVolumeResponse> response = std::make_shared<StorageVolumeResponse>();
    if (response == nullptr) {
        ERRLOG("Create GetDiskInfoOnStorageResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS &&
        response->GetStatusCode() != static_cast<uint32_t>(Module::SC_CONFLICT)) {
        ERRLOG("Failed to send request, storageId is: %s,  errorCode is %lld, errorDes is %s.",
            storageId.c_str(), errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("GGetStorageVolume success, storageId is: %s!", storageId.c_str());
    return response;
    return nullptr;
}*/

std::shared_ptr<SmartXResponse> SmartXClient::DetachDiskOnVM(DetachDiskOnVMRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/remove-vm-disk";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody();    

    std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
    if (response == nullptr) {
        ERRLOG("Create DetachDiskOnVMResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request, domainId is: %s, errorCode is %lld, errorDes is %s.",
            req.GetDomainId().c_str(), errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Delete disk for SmartX client domainId: %s success!", req.GetDomainId().c_str());
    return response;
}

// 卸载和删除磁盘的返回消息体一致，故都使用DeleteTaskResponse
std::shared_ptr<DeleteTaskResponse> SmartXClient::UninstallOrDeleteDiskVolId(UninstallOrDeleteDiskRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/delete-vm-volume";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody();
    requestInfo.m_body = req.GetBody();
    std::shared_ptr<DeleteTaskResponse> response = std::make_shared<DeleteTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Create DeleteTaskResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request, domainId is: %s, volId is: %s!", req.GetDomainId().c_str(),
            req.GetVolId().c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Uninstall Or delete disk success, domainId is: %s, volId is: %s!", req.GetDomainId().c_str(),
        req.GetVolId().c_str());

    return response;
}

std::shared_ptr<ResponseModel> SmartXClient::DeleteSnapshotVolume(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/delete-vm-volume-snapshot";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody(req.GetResourceId());
    requestInfo.m_body = req.GetBody();
    std::shared_ptr<ResponseModel> response = std::make_shared<DeleteTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Create ResponseModel pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Delete snapshot success!");
    return response;
}

std::shared_ptr<DeleteTaskResponse> SmartXClient::DeleteVMSnapshot(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/delete-vm-snapshot";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";    
    requestInfo.m_body = req.GetBody();
    std::shared_ptr<DeleteTaskResponse> response = std::make_shared<DeleteTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Create DeleteTaskResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Delete snapshot start success! taskId: %s", response->GetTaskId().c_str());
    return response;
}

std::shared_ptr<CreateVMTaskResponse> SmartXClient::BuildNewVm(BuildNewVMRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/create-vm";
    req.BuildbodyOfBuildNewVmRequest();
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_body = req.GetBody();
   
    std::shared_ptr<CreateVMTaskResponse> response = std::make_shared<CreateVMTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Create BuildNewVMResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("request of building a new VM send success!");
    return response;
}

/*std::shared_ptr<MigrateHostsResponse> SmartXClient::MigrateHosts(MigrateHostsRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/hosts/migrate";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    if (req.MigrateHostsReqToJson() != SUCCESS) {
        ERRLOG("Struct of migratr hosts resquest to Json body failed!");
        return nullptr;
    }

    std::string errorDes;
    int64_t errorCode;
    std::shared_ptr<MigrateHostsResponse> response = std::make_shared<MigrateHostsResponse>();
    if (response == nullptr) {
        ERRLOG("Create MigrateHostsResponse pointer failed.");
        return nullptr;
    }

    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }

    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("request of migrate hosts  send success!");
    return response;
    return nullptr;
}*/

/*std::shared_ptr<CheckShareFileSysConfUniqueResponse> SmartXClient::CheckShareFileSysConfUnique(
    CheckShareFileSysConfUniqueRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storages/chk/unique";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_queryParams["directory"] = req.GetDirectory();
    requestInfo.m_queryParams["id"] = req.GetId();
    requestInfo.m_queryParams["tpye"] = req.GetType();

    std::shared_ptr<CheckShareFileSysConfUniqueResponse> response =
        std::make_shared<CheckShareFileSysConfUniqueResponse>();
    if (response == nullptr) {
        ERRLOG("Create CheckShareFileSysConfUniqueResponse pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    DBGLOG("Send request if checking shared file system conf unique success!");
    return response;
    return nullptr;
}*/



/*std::shared_ptr<StoreScanResponse> SmartXClient::AddNfs(AddNfsRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/stores/nfs";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";

    std::shared_ptr<StoreScanResponse> response = std::make_shared<StoreScanResponse>();
    if (response == nullptr) {
        ERRLOG("Create AddNfs Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

/*std::shared_ptr<NfsStoreResponse> SmartXClient::GetNfsInfo(NfsRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/stores";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";

    std::shared_ptr<NfsStoreResponse> response = std::make_shared<NfsStoreResponse>();
    if (response == nullptr) {
        ERRLOG("Create AddNfs Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

/*std::shared_ptr<StoreScanResponse> SmartXClient::AddNfsStorage(AddNfsStorageRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storagePools/nfs";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";

    std::shared_ptr<StoreScanResponse> response = std::make_shared<StoreScanResponse>();
    if (response == nullptr) {
        ERRLOG("Create AddNfsStorage Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

/*std::shared_ptr<StoreScanResponse> SmartXClient::ScanNfsStorage(SmartXRequest &req,
    const std::string &storeId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/stores/{storeId}/scan";
    req.BuildBody("{}");
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["storeId"] = storeId;

    std::shared_ptr<StoreScanResponse> response = std::make_shared<StoreScanResponse>();
    if (response == nullptr) {
        ERRLOG("Create StoreScanResponse Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

/*std::shared_ptr<StoreScanResponse> SmartXClient::RefreshStoragePool(SmartXRequest &req,
    const std::string &poolId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storagePools/{poolId}/refresh";
    req.BuildBody("{}");
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["poolId"] = poolId;

    std::shared_ptr<StoreScanResponse> response = std::make_shared<StoreScanResponse>();
    if (response == nullptr) {
        ERRLOG("Create StoreScanResponse Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

/*std::shared_ptr<StoreResourceResponse> SmartXClient::GetNfsStorageResource(StoreResourceRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/stores/resources";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";

    std::shared_ptr<StoreResourceResponse> response = std::make_shared<StoreResourceResponse>();
    if (response == nullptr) {
        ERRLOG("Create AddNfsStorage Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

std::shared_ptr<DeleteTaskResponse> SmartXClient::DeleteVM(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Delete vm, endpoint: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/delete-vm";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody(req.GetResourceId());
    requestInfo.m_body = req.GetBody();
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<DeleteTaskResponse> response = std::make_shared<DeleteTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Send delete vm request success! domain id: %s", req.GetDomainId().c_str());
    return response;
}

std::shared_ptr<AsyncVMTaskResponse> SmartXClient::PowerOnVM(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Poweron vm, endpoint: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/start-vm";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody(req.GetResourceId());
    requestInfo.m_body = req.GetBody();
 
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<AsyncVMTaskResponse> response = std::make_shared<AsyncVMTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Send poweron vm request success! domain id: %s", req.GetDomainId().c_str());
    return response;
}

std::shared_ptr<AsyncVMTaskResponse> SmartXClient::PowerOffVM(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Poweroff vm, endpoint: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/shutdown-vm";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody(req.GetResourceId());
    requestInfo.m_body = req.GetBody();

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<AsyncVMTaskResponse> response = std::make_shared<AsyncVMTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Send poweroff request success! domain id: %s", req.GetDomainId().c_str());
    return response;
}

std::shared_ptr<AsyncVMTaskResponse> SmartXClient::UpdateVM(UpdateVMRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Update vm, endpoint: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/update-vm-basic-info";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody();
    requestInfo.m_body = req.GetBody();

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<AsyncVMTaskResponse> response = std::make_shared<AsyncVMTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Send poweroff request success! domain id: %s", req.GetDomainId().c_str());
    return response;
}

std::shared_ptr<QueryTaskResponse> SmartXClient::QueryTask(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    if (req.GetResourceId().empty()) {
        ERRLOG("Query smartx interface with empty task, info : %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Query smartx interface task %s info : %s", req.GetResourceId().c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/get-tasks";//needDetail ? "/v2/api/notify/tasks/{taskId}/info" : "/v2/api/notify/tasks/{taskId}";
    RequestInfo requestInfo;
    req.BuildBody(BUILD_ID_BODY(req.GetResourceId()));
    requestInfo.m_body = req.GetBody();

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<QueryTaskResponse> response = std::make_shared<QueryTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Query  request success! Task id: %s", req.GetResourceId().c_str());
    return response;
}

/*std::shared_ptr<QueryVMTaskResponse> SmartXClient::QueryVMTasks(SmartXRequest &req, const std::string &domainId,
    const std::string &status, const int32_t &start, const int32_t &size)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Query smartx vm %s task info : %s", domainId.c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/notify/tasks";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_queryParams["domainId"] = domainId;
    requestInfo.m_queryParams["status"] = status;
    requestInfo.m_queryParams["size"] = std::to_string(size);
    requestInfo.m_queryParams["offset"] = std::to_string((start - 1) * size);
    requestInfo.m_queryParams["start"] = std::to_string(start);
    requestInfo.m_queryParams["order"] = "desc";

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<QueryVMTaskResponse> response = std::make_shared<QueryVMTaskResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Query MTasks success! domain id: %s", domainId.c_str());
    return response;
    return nullptr;
}*/

/*std::shared_ptr<DeleteDiskOnStorageResponse> SmartXClient::DeleteDiskOnStorage(DelDiskOnStorageRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Delete disk %s on storage task info : %s", req.GetVolId().c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storageVolumes/{volId}/delete";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["volId"] = req.GetVolId();
    DeleteStorageVolumeReq reqDel;
    req.SetDelDiskOnStorageRequest(reqDel);
    if (req.DelDiskOnStorageRequestToJson() != SUCCESS) {
        ERRLOG("Struct of DelDiskOnStorageRequest to Json body failed!");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<DeleteDiskOnStorageResponse> response = std::make_shared<DeleteDiskOnStorageResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Delete disk on storage task start success! vol id: %s", req.GetVolId().c_str());
    return response;
}*/

std::shared_ptr<GetVMInfoResponse> SmartXClient::GetVMList(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Get vm list: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/get-vms";
    RequestInfo requestInfo;
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<GetVMInfoResponse> response = std::make_shared<GetVMInfoResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Get VM list success!");
    return response;
}

std::shared_ptr<GetVMNicInfoResponse> SmartXClient::GetVMInterfaceInfo(SmartXRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Get vm(%s) interface info : %s", req.GetDomainId().c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/get-vm-nics";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    req.BuildBody(BUILD_ID_BODY(req.GetResourceId()));
    requestInfo.m_body = req.GetBody();

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<GetVMNicInfoResponse> response = std::make_shared<GetVMNicInfoResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Get vm(%s) interface info success!", req.GetDomainId().c_str());
    return response;
}

/*std::shared_ptr<SmartXResponse> SmartXClient::ModifyVMBoots(ModifyBootsRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Modify vm(%s) boot order : %s", req.GetDomainId().c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/domains/{domainId}/boot";
    if (req.UpdateDomainBootRequestToJson() != SUCCESS) {
        ERRLOG("Struct of UpdateDomainBootRequest to Json body failed!");
        return nullptr;
    }

    RequestInfo requestInfo;
    requestInfo.m_method = "Post";
    requestInfo.m_pathParams["domainId"] = req.GetDomainId();

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Send modify vm(%s) boot order req success!", req.GetDomainId().c_str());
    return response;
    return nullptr;
}*/

// 迁移虚拟机磁盘，MigrationRequest.AddMigVol添加迁移信息，SetMigReq设置原hostId
/*std::shared_ptr<SmartXResponse> SmartXClient::MigrateVols(MigrationRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("MigrateVols vm(%s).", req.GetDomainId().c_str());
    req.url = "/v2/api/compute/domains/{domainId}/migrate/to/storage_pools";

    RequestInfo requestInfo;
    requestInfo.m_method = "Patch";
    requestInfo.m_pathParams["domainId"] = req.GetDomain();

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create MigrateVols response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send MigrateVols request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Send MigrateVols vm(%s) req success!", req.GetDomainId().c_str());
    return response;
    return nullptr;
}*/

/*std::shared_ptr<VswitchsResponse> SmartXClient::GetVswitchInfo(SmartXRequest &req, const std::string & hostId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("GetVswitchInfo from: %s", hostId.c_str());
    req.url = "/v2/api/network/network/host/{hostId}/vswitchs";

    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_pathParams["hostId"] = hostId;

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<VswitchsResponse> response = std::make_shared<VswitchsResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create MigrateVols response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send MigrateVols request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Send GetVswitchInfo(%s) req success!", hostId.c_str());
    return response;
}*/

/*std::shared_ptr<DelStoragePoolResponse> SmartXClient::DelStoragePool(DelStoragePoolRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }

    INFOLOG("Delete storage pool %s task info : %s", req.GetPoolId().c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storagePools/{storagePoolId}/delete";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["storagePoolId"] = req.GetPoolId();
    DeleteStoragePoolReq reqDel;
    req.SetDelStoragePoolRequest(reqDel);
    if (req.DelStoragePoolRequestToJson() != SUCCESS) {
        ERRLOG("Struct of DelDiskOnStorageRequest to Json body failed!");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<DelStoragePoolResponse> response = std::make_shared<DelStoragePoolResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Delete storage pool(%s) task start success!", req.GetPoolId().c_str());
    return response;
    return nullptr;
}*/

/*std::shared_ptr<StoragePoolExResponse> SmartXClient::GetStoragePool(SmartXRequest &req, const std::string &poolId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    if (poolId.empty()) {
        ERRLOG("Get smartx interface with empty poolId, info : %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Get storage pool %s task info : %s", poolId.c_str(), req.GetEndpoint().c_str());
    req.url = "/v2/api/storage/storagePools/{storagePoolId}";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_pathParams["storagePoolId"] = poolId;

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<StoragePoolExResponse> response = std::make_shared<StoragePoolExResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create GetStoragePool response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send storagePool request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize GetStoragePool response body failed!");
        return nullptr;
    }
    INFOLOG("Get storage pool(%s) task start success!", poolId.c_str());
    return response;
    return nullptr;
}*/

/*std::shared_ptr<QueryHostListResponse> SmartXClient::QueryHostList(QueryHostListRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
 
    INFOLOG("Query host info: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/hosts";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_queryParams["hostIds"] = req.GetHostIdsString();

    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<QueryHostListResponse> response = std::make_shared<QueryHostListResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Query host info success!");
    return response;
    return nullptr;
}*/

/*std::shared_ptr<UpdateVMDiskResponse> SmartXClient::UpdateDomainDiskMetadata(UpdateVMDiskRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Update domain disk metadata: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/domains/{domainId}/devices/disk/{busDev}";
    RequestInfo requestInfo;
    requestInfo.m_method = "PUT";
    requestInfo.m_pathParams["domainId"] = req.GetDomainId();
    requestInfo.m_pathParams["busDev"] = req.GetBusDev();
    if (req.BuildRequestBodyString() != SUCCESS) {
        ERRLOG("Build request body failed!");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<UpdateVMDiskResponse> response = std::make_shared<UpdateVMDiskResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        return nullptr;
    }
    INFOLOG("Update domain disk metadata success!");
    return response;
    return nullptr;
}*/

/*std::shared_ptr<SmartXResponse> SmartXClient::HealthVm(HealthRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Health Request ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/domains/health";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    if (req.BuildRequestBodyString() != SUCCESS) {
        ERRLOG("Build request body failed!");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create HealthVm response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send HealthVm. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize HealthVm response body failed!");
        return nullptr;
    }
    INFOLOG("Health Vm success!");
    return response;
    return nullptr;
}*/

/*std::shared_ptr<SmartXResponse> SmartXClient::ModifyInterface(InterfaceRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Health Request ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/domains/{domainId}/devices/interface/{mac}";
    RequestInfo requestInfo;
    requestInfo.m_method = "PUT";
    requestInfo.m_pathParams["domainId"] = req.GetDomain();
    requestInfo.m_pathParams["mac"] = req.GetMac();
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create Modify Interface response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send Modify Interface. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize Modify Interface response body failed!");
        return nullptr;
    }
    INFOLOG("Modify Interface success!");
    return response;
}*/

/*std::shared_ptr<SmartXResponse> SmartXClient::AddNetworkCard(AddNetworkCardRequest &req)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Add NetworkCard Request ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/domains/{domainId}/devices/interface";
    if (req.AddNetworkCardReqToJsonString() != SUCCESS) {
        ERRLOG("Build request body failed!");
        return nullptr;
    }
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["domainId"] = req.GetDomainId();
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
    if (response == nullptr) {
        ERRLOG("Failed to create Add NetworkCard response handler.");
        return nullptr;
    }
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send Add NetworkCard. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        return nullptr;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize Add NetworkCard response body failed!");
        return nullptr;
    }
    INFOLOG("Add NetworkCard success!");
    return response;
    return nullptr;
}*/

/*std::shared_ptr<GetHostResourceStatResponse> SmartXClient::GetHostResourceStat(SmartXRequest &req,
    const std::string & hostId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/stat/resources/host/{hostId}";
    RequestInfo requestInfo;
    requestInfo.m_method = "GET";
    requestInfo.m_pathParams["hostId"] = hostId;

    std::shared_ptr<GetHostResourceStatResponse> response = std::make_shared<GetHostResourceStatResponse>();
    if (response == nullptr) {
        ERRLOG("Create AddNfs Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return response;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

/*std::shared_ptr<SmartXResponse> SmartXClient::ModifyBaseInfo(SmartXRequest &req,
    const std::string &newName, const std::string &domainId)
{
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    INFOLOG("Login to SmartX client ip: %s", req.GetEndpoint().c_str());
    req.url = "/v2/api/compute/domains/{domainId}/baseInfo";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    requestInfo.m_pathParams["domainId"] = domainId;

    std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
    if (response == nullptr) {
        ERRLOG("Create AddNfs Response pointer failed.");
        return nullptr;
    }
    std::string errorDes;
    int64_t errorCode;
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send request. errorCode: %lld, errorDes: %s", errorCode, errorDes.c_str());
        response = nullptr;
        return response;
    }
    if (!response->Serial()) {
        ERRLOG("Serialize response body failed!");
        response = nullptr;
        return nullptr;
    }
    return response;
    return nullptr;
}*/

void SmartXClient::SetPageSize(const int32_t &pageSize)
{
    DBGLOG("Set page size %d for smartx client.", pageSize);
    m_pageSize = pageSize;
    return;
}

std::shared_ptr<GetIscsiLunSnapshotsResponse> SmartXClient::GetIscsiLunSnapshots(SmartXRequest &req)
{
    INFOLOG("Begin to get IscsiLunSnapshots info");
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/get-iscsi-lun-snapshots";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    std::string rbody = "{ \"where\": { \"name_in\": \""+ req.GetResourceId() + "\" } }";
    req.BuildBody(rbody);
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<GetIscsiLunSnapshotsResponse> response = std::make_shared<GetIscsiLunSnapshotsResponse>();
    if (response == nullptr) {
        ERRLOG("GetIscsiLunSnapshotsResponse pointer failed.");
        return nullptr;
    }
    
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send IscsiLunSnapshotsResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    
    if (!response->Serial()) {
        ERRLOG("Serial SmartX IscsiLunSnapshotsResponse fail");
        return nullptr;
    }
    INFOLOG("Get SmartX IscsiLunSnapshotsResponse success, localId:%s", response->GetLocalId().c_str());
    return response;
}

std::shared_ptr<GetZBSVolumeIDbyLunIDResponse> SmartXClient::GetZBSVolumeIDbyLunID(SmartXRequest &req)
{
    INFOLOG("Begin to get IscsiLunSnapshots info");
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return nullptr;
    }
    req.url = "/v2/api/get-iscsi-luns";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    std::string rbody = "{ \"where\": { \"id\": \""+ req.GetResourceId() + "\" } }";
    req.BuildBody(rbody);
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<GetZBSVolumeIDbyLunIDResponse> response = std::make_shared<GetZBSVolumeIDbyLunIDResponse>();
    if (response == nullptr) {
        ERRLOG("GetZBSVolumeIDbyLunIDResponse pointer failed.");
        return nullptr;
    }
    
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send GetZBSVolumeIDbyLunIDResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return nullptr;
    }
    
    if (!response->Serial()) {
        ERRLOG("Serial SmartX GetZBSVolumeIDbyLunIDResponse fail");
        return nullptr;
    }
    INFOLOG("Get SmartX GetZBSVolumeIDbyLunIDResponse success, ZBSVolumeID:%s", response->GetZBSVolumeId().c_str());
    return response;
}

int32_t SmartXClient::IsVmSnapshotExist(SmartXRequest &req)
{
    DBGLOG("Begin to check vm snapshot exist.");
    if (!CheckParams(req)) {
        ERRLOG("Failed to check param. Ip: %s", req.GetEndpoint().c_str());
        return -1;
    }
    req.url = "/v2/api/get-vm-snapshots-connection";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    std::string rbody = "{ \"where\": { \"name_in\": \""+ req.GetResourceId() + "\" } }";
    req.BuildBody(rbody);
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<GetCountResponse> response = std::make_shared<GetCountResponse>();
    if (response == nullptr) {
        ERRLOG("GetCountResponse pointer failed.");
        return -1;
    }
    
    if (SendRequest(response, req, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send GetCountResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return -1;
    }
    
    if (!response->Serial()) {
        ERRLOG("Serial SmartX GetCountResponse fail");
        return -1;
    }
    return response->GetCount();

}

int32_t SmartXClient::IsVolumesExist(SmartXRequest &request)
{
    DBGLOG("Begin to check volume name exist.");
    if (!CheckParams(request)) {
        ERRLOG("Failed to check param. Ip: %s", request.GetEndpoint().c_str());
        return -1;
    }
    request.url = "/v2/api/get-vm-volumes-connection";
    RequestInfo requestInfo;
    requestInfo.m_method = "POST";
    std::string rbody = "{ \"where\": { \"name\": \""+ request.GetResourceId() + "\" } }";
    request.BuildBody(rbody);
    
    std::string errorDes;
    int64_t errorCode = 0;
    std::shared_ptr<GetCountResponse> response = std::make_shared<GetCountResponse>();
    if (response == nullptr) {
        ERRLOG("GetCountResponse pointer failed.");
        return -1;
    }
    
    if (SendRequest(response, request, requestInfo, errorDes, errorCode) != SUCCESS) {
        ERRLOG("Failed to send GetCountResponse request. errorCode is %lld, errorDes is %s.",
            errorCode, errorDes.c_str());
        return -1;
    }
    
    if (!response->Serial()) {
        ERRLOG("Serial SmartX GetCountResponse fail");
        return -1;
    }
    return response->GetCount();
}
}