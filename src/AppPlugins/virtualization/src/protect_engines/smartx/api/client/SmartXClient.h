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
#ifndef APPPLUGINS_VIRTUALIZATION_SMARTXCLIENT_H
#define APPPLUGINS_VIRTUALIZATION_SMARTXCLIENT_H

#include "log/Log.h"
#include "common/client/RestClient.h"
#include "common/cert_mgr/CertMgr.h"
#include "common/Structs.h"
#include "model/SmartXRequest.h"
#include "model/SmartXResponse.h"
#include "thrift_interface/ApplicationProtectPlugin_types.h"
#include "thrift_interface/ApplicationProtectBaseDataType_types.h"
#include "thrift_interface/ApplicationProtectFramework_types.h"
#include "protect_engines/smartx/common/ErrorCode.h"
#include "protect_engines/smartx/common/SmartXConstants.h"
#include "protect_engines/smartx/api/client/SmartXSession.h"
#include "model/CreateSnapshotRequest.h"
#include "model/CreateSnapshotResponse.h"
#include "model/AttachVolumeSnapshotRequest.h"
#include "model/AttachvolumeSnapshotResponse.h"
#include "model/AddEmptyDiskRequest.h"
#include "model/GetVMInfoRequest.h"
#include "model/GetVMInfoResponse.h"
#include "model/DeleteTaskResponse.h"
#include "model/UninstallOrDeleteDiskRequest.h"
#include "model/BuildNewVMRequest.h"
#include "model/BuildNewVMResponse.h"
#include "model/DeleteVMRequest.h"
//#include "model/QueryTaskRequest.h"
#include "model/QueryTaskResponse.h"
#include "model/GetVMDiskInfoRequest.h"
#include "model/GetVMDiskInfoResponse.h"
#include "model/DetachDiskOnVMRequest.h"
#include "model/GetDiskInfoOnStorageRequest.h"
#include "model/GetDiskInfoOnStorageResponse.h"
#include "model/GetDiskInfoOnStorageRequest.h"
#include "model/GetDiskInfoOnStorageRequest.h"
#include "model/OrganizationResponse.h"
#include "model/DatacenterResponse.h"
#include "model/ClusterResponse.h"
#include "model/HostResponse.h"
#include "model/GetVMInfoRequest.h"
#include "model/GetVMInfoResponse.h"
#include "model/LoginSuccessResponse.h"
#include "model/InquiriesSnapshotResponse.h"
#include "model/GetIscsiLunSnapshotsResponse.h"
#include "model/GetHostsConnectionResponse.h"
#include "model/GetVMVolumeInfoResponse.h"
#include "model/GetVMNicInfoResponse.h"
#include "model/GetCountResponse.h"

using VirtPlugin::RestClient;
using VirtPlugin::RequestInfo;
using VirtPlugin::SUCCESS;
using VirtPlugin::ResponseModel;
using VirtPlugin::CertManger;
using AppProtect::QueryByPage;
using AppProtect::ApplicationEnvironment;

namespace SmartXPlugin {

/* Error response body format:
 {
  "code": "ResourceLocked",
  "props": null,
  "stack": "string",
  "message": "string",
  "status": 0,
  "operationName": "string",
  "path": "string"
}
 */
struct ResponseErrorMsg {
    std::string code;
    std::string props;
    std::string stack;
    std::string message;
    int32_t status;
    std::string operationName;
    std::string path;

    std::string GetErrCode()
    {
        return code;
    }

    std::string GetErrString()
    {
        return message;
    }

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMEBER(code)
    SERIAL_MEMEBER(props)
    SERIAL_MEMEBER(stack)
    SERIAL_MEMEBER(message)
    SERIAL_MEMEBER(status)
    SERIAL_MEMEBER(operationName)
    SERIAL_MEMEBER(path)
    END_SERIAL_MEMEBER
};

extern std::mutex g_mutexSession;
class SmartXClient : public RestClient {
public:

    explicit SmartXClient(Authentication auth) : m_auth(auth)
    {};
    ~SmartXClient()
    {
        if (m_smartxSessionCache != nullptr) {
            DBGLOG("SmartXclient m_smartxSessionCache have ptr!");
            m_smartxSessionCache->DecreaseRegistreCnt();
        }
        this->Loginout();
    };

    bool CheckParams(ModelBase &model) override;
    int32_t InitSmartXClient(const ApplicationEnvironment& appEnv);
    int32_t CheckAuth(SmartXRequest &req, int64_t &errorCode, std::string &errorDes);
    int32_t GetSessionAndlogin(SmartXRequest &req, RequestInfo &requestInfo,
        int64_t &errorCode, std::string &errorDes, const bool &checkFlag = false);
    int32_t Loginout();
    void ForceLogOut(const SmartXRequest &request);
    int32_t GetVersionInfo(SmartXRequest& req, ApplicationEnvironment& returnEnv);
    std::shared_ptr<ResponseModel> GetVersionInfo(SmartXRequest &req);
    int32_t GetResource(SmartXRequest &req, std::shared_ptr<ResponseModel> response, const QueryByPage &pageInfo,
        SmartXType parentType);
    std::string UrlEncode(const std::string& str);

    //std::shared_ptr<GetHostInfoResponse> GetHostInfo(SmartXRequest &req, const std::string &hostId);
    //std::shared_ptr<StoreScanResponse> AddNfs(AddNfsRequest &req);
    //std::shared_ptr<CheckShareFileSysConfUniqueResponse> CheckShareFileSysConfUnique(        CheckShareFileSysConfUniqueRequest &req);
    std::shared_ptr<CreateSnapshotResponse> CreateSnapshot(CreateSnapshotRequest &req);
    std::shared_ptr<InquiriesSnapshotResponse> InquiriesSnapshot(SmartXRequest &req);
    std::shared_ptr<GetHostsConnectionResponse> CheckNameUnique(SmartXRequest &req);
    std::shared_ptr<GetVMInfoResponse> GetVMInfo(SmartXRequest &req);
    std::shared_ptr<GetVMInfoResponse> GetVMList(SmartXRequest &req);
    std::shared_ptr<DeleteTaskResponse> UninstallOrDeleteDiskVolId(UninstallOrDeleteDiskRequest &req);
    std::shared_ptr<ResponseModel> DeleteSnapshotVolume(SmartXRequest &req);
    std::shared_ptr<BuildNewVMResponse> BuildNewVm(BuildNewVMRequest &req);
    //std::shared_ptr<MigrateHostsResponse> MigrateHosts(MigrateHostsRequest &req);
    std::shared_ptr<AttachvolumeSnapshotResponse> AttachVolumeSnapshot(AttachVolumeSnapshotRequest &req);
    std::shared_ptr<AttachvolumeSnapshotResponse> AddEmptyDisk(AddEmptyDiskRequest &req);
    //std::shared_ptr<AssociateHostResponse> AssociateHost(AssociateHostRequest &req);
    //std::shared_ptr<RemoveAssociateHostResponse> RemoveAssociateHost(RemoveAssociateHostRequest &req);
    std::shared_ptr<GetVMDiskInfoResponse> GetVMDiskInfo(GetVMDiskInfoRequest &req);
    std::shared_ptr<GetVMVolumeInfoResponse> GetVMVolumeInfo(SmartXRequest &req);
    std::shared_ptr<GetDiskInfoOnStorageResponse> GetDiskInfoOnStorage(GetDiskInfoOnStorageRequest &req);
    std::shared_ptr<SmartXResponse> DetachDiskOnVM(DetachDiskOnVMRequest &req);
    std::shared_ptr<QueryTaskResponse> QueryTask(SmartXRequest &req);
    //std::shared_ptr<QueryVMTaskResponse> QueryVMTasks(SmartXRequest &req, const std::string &domainId,        const std::string &status, const int32_t &start = 1, const int32_t &size = 500);
    //std::shared_ptr<DeleteDiskOnStorageResponse> DeleteDiskOnStorage(DelDiskOnStorageRequest &req);
    std::shared_ptr<OrganizationResponse> GetOrganizationInfo(SmartXRequest &req);
    std::shared_ptr<DatacenterResponse> GetDatacenterInfo(SmartXRequest &req);
    std::shared_ptr<ClusterResponse> GetClusterInfo(SmartXRequest &req);
    std::shared_ptr<HostResponse> GetHostInfo(SmartXRequest &req);
    std::shared_ptr<GetIscsiLunSnapshotsResponse> GetIscsiLunSnapshots(SmartXRequest &req);
    //std::shared_ptr<GetVMInfoResponse> GetVmInfo(SmartXRequest &req);
    //std::shared_ptr<StoragePoolResponse> SearchStoragePool(SmartXRequest &req,        const std::string &hostId, const std::string &nameLike, const NameType &nameType);
    //std::shared_ptr<PortGroupResponse> GetPortGroupInfo(SmartXRequest &req,        const std::string &hostId);
    std::shared_ptr<SmartXResponse> DeleteVM(SmartXRequest &req);
    std::shared_ptr<DeleteTaskResponse> DeleteVMSnapshot(SmartXRequest &req);
    std::shared_ptr<SmartXResponse> PowerOnVM(SmartXRequest &req);
    std::shared_ptr<SmartXResponse> PowerOffVM(SmartXRequest &req);
    std::shared_ptr<GetVMNicInfoResponse> GetVMInterfaceInfo(SmartXRequest &req);
    int32_t IsVmSnapshotExist(SmartXRequest &req);
    //std::shared_ptr<VolExistResponse> StorageVolumesExist(SmartXRequest &request,     const std::string &volname);
    //std::shared_ptr<SmartXResponse> ModifyVMBoots(ModifyBootsRequest &req);
    //std::shared_ptr<StoreScanResponse> AddNfsStorage(AddNfsStorageRequest &req);
    //std::shared_ptr<StoreResourceResponse> GetNfsStorageResource(StoreResourceRequest &req);
    //std::shared_ptr<StoreScanResponse> ScanNfsStorage(SmartXRequest &req, const std::string &storeId);
    //std::shared_ptr<StorageVolumeResponse> GetStorageVolume(SmartXRequest &req,      const std::string &storageId);
    //std::shared_ptr<SmartXResponse> MigrateVols(MigrationRequest &req);
    //std::shared_ptr<NfsStoreResponse> GetNfsInfo(NfsRequest &req);
    //std::shared_ptr<VswitchsResponse> GetVswitchInfo(SmartXRequest &req, const std::string &hostId);
    //std::shared_ptr<DelStoragePoolResponse> DelStoragePool(DelStoragePoolRequest &req);
    //std::shared_ptr<AddDiskResponse> AddDisk(AddDiskRequest &req);
    //std::shared_ptr<QueryHostListResponse> QueryHostList(QueryHostListRequest &req);
    //std::shared_ptr<UpdateVMDiskResponse> UpdateDomainDiskMetadata(UpdateVMDiskRequest &req);
    //std::shared_ptr<StoreScanResponse> RefreshStoragePool(SmartXRequest &req, const std::string &poolId);
    //std::shared_ptr<SmartXResponse> HealthVm(HealthRequest &req);
    //std::shared_ptr<SmartXResponse> ModifyInterface(InterfaceRequest &req);
    //std::shared_ptr<StoragePoolExResponse> GetStoragePool(SmartXRequest &req, const std::string &poolId);
    //std::shared_ptr<SmartXResponse> AddNetworkCard(AddNetworkCardRequest &req);
    //std::shared_ptr<GetHostResourceStatResponse> GetHostResourceStat(SmartXRequest &req, const std::string &hostId);
    //std::shared_ptr<ResponseModel> DelCephSnapshots(SmartXRequest &req, const std::string &snapId);
    //std::shared_ptr<AssociateResponse> PostVMTagsInfo(SmartXRequest &req, const QueryByPage &pageInfo);
    //std::shared_ptr<SmartXResponse> ModifyBaseInfo(SmartXRequest &req, const std::string &newName, const std::string &domainId);
    void SetPageSize(const int32_t &pageSize);
    SmartXError GetErrorCode();

protected:
    int32_t Login(SmartXRequest& req, int64_t& errorCode, std::string &errorDes);
    int32_t DoLogin(SmartXRequest &req, int64_t &errorCode, std::string &errorDes,
        std::shared_ptr<ResponseModel> response);
    int32_t ParseResonse(const std::shared_ptr<ResponseModel>& response, int64_t& errorCode, std::string &errorDes,
        const SmartXRequest& req);
    bool ParseResonseBody(const std::shared_ptr<ResponseModel> &response, int64_t &errorCode,
        std::string &errorDes, const SmartXRequest &req);
    int32_t DoCheckSessionValidity(SmartXRequest &req, std::shared_ptr<SmartXSession> smartxSessionPtr);
    bool CheckSessionValidity(const std::tuple<std::string, std::string>& smartxInfo, SmartXRequest &req,
        const bool &checkFlag);
    int32_t RefreshSession(const std::shared_ptr<LoginSuccessResponse>& response, SmartXRequest& req);
    std::shared_ptr<SmartXSession> GetResponseSession(const std::shared_ptr<LoginSuccessResponse> &response,
        SmartXRequest &req);
    bool LoginoutSmartX();
    bool SetVersionInfoResonse(const std::shared_ptr<ResponseModel>& response, ApplicationEnvironment& returnEnv);
    bool SetSession(const SmartXRequest &request, RequestInfo &requestInfo);
    bool BuildLoginBody(std::string &body);
    int32_t SendRequest(std::shared_ptr<ResponseModel> response, SmartXRequest &req, RequestInfo &requestInfo,
        std::string &errorDes, int64_t &errorCode);
    int32_t DoSendRequest(std::shared_ptr<ResponseModel> response,
        SmartXRequest &req, RequestInfo &requestInfo, std::string &errorDes, int64_t &errorCode);
    int32_t ResponseSuccessHandle(SmartXRequest &req, RequestInfo &requestInfo,
        std::shared_ptr<ResponseModel> &response, std::string &errorDes, int64_t &errorCode);
    void DelayTimeSendRequest();
    void SetResourceParams(RequestInfo &requestInfo, SmartXRequest &req, SmartXType &parentType);
    int32_t ParseErrorBody(const std::shared_ptr<ResponseModel> &response, int64_t &errorCode, std::string &errorDes);
    bool NeedRetry(std::shared_ptr<ResponseModel> response, SmartXRequest &req,
        RequestInfo &requestInfo, std::string &errorDes, int64_t &errorCode);

protected:
    std::string m_taskId;
    int32_t m_retryIntervalTime = 15;
    int32_t m_retryTimes = 3;
    std::mutex m_mutexCache {};
    std::shared_ptr<SmartXSession> m_smartxSessionPtr;
    std::shared_ptr<SmartXSessionCache> m_smartxSessionCache;
    LoginErrorResponseBody m_rspErrMsg;
    SmartXError m_error;
    int32_t m_pageStart = 1;
    int32_t m_pageSize = 500;
    bool m_isPaginate {false};


private:
    // common
    Authentication m_auth;
    std::string m_token;
    std::string m_smartxTaskId;
};
}

#endif // APPPLUGINS_VIRTUALIZATION_CNWARECLIENT_H
