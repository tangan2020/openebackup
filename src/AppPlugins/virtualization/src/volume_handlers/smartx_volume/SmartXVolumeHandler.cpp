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
#include "SmartXVolumeHandler.h"
#include <boost/uuid/uuid_io.hpp>
#include "common/Structs.h"
#include "zbs/libzbs.h"
#include "volume_handlers/common/DiskCommDef.h"
#include "curl_http/HttpStatus.h"


namespace
{
    const std::string MODULE_NAME = "SmartXVolumeHandler";
    const int32_t COMMON_WAIT_TIME = 10;
    const int32_t COMMON_WAIT_TIME_3S = 3;
    const int32_t SCAN_DISK_RETRY_TIMES = 3;
    const int32_t SmartX_ATTACH_VOLUME_BUS_VIRTIO = 1;
    const int32_t SmartX_ATTACH_VOLUME_EXIST_SOURCE = 2;
    const int32_t FIFTEEN_MIN_IN_SEC = 900;
    const int RETRY_TIMES = 3;
    constexpr uint32_t RETRY_INTERVAL_SECOND = 5;
    const uint32_t MAX_EXEC_COUNT = 5;
    const uint64_t ZBS_MAX_RW_SIZE = 2 * 1024 * 1024;
    std::mutex m_fileMutex;
}

std::shared_ptr<uint8_t[]> SmartXPlugin::SmartXVolumeHandler::m_allZeroDirtyRangeShaPtr = nullptr;

namespace SmartXPlugin
{
    uint64_t g_attachLimit = -1;
    uint64_t g_versionAttachLimit = -1;
    std::mutex g_attachCntMutex;
    std::condition_variable g_attachCntCv;
    std::mutex g_attachVolumeMutex;

    SmartXVolumeHandler::SmartXVolumeHandler(std::shared_ptr<JobHandle> jobHandle, const VolInfo &volInfo, std::string jobId,
        std::string subJobId) : VolumeHandler(jobHandle, volInfo, jobId, subJobId)
    {
        m_volumeAvailableStatus = SMARTX_DISK_STATUS_NORMAL;
        m_volId = volInfo.m_uuid;
        DBGLOG("SmartXVolumeHandler constructor, m_moRef: %s, uuid:%s", volInfo.m_moRef.c_str(), volInfo.m_uuid.c_str());
    }
    std::string SmartXVolumeHandler::GetProxyHostId()
    {
        return Utils::GetProxyHostId(true);
    }

    int32_t SmartXVolumeHandler::DoCreateNewVolumeFromSnapShotId(const VolSnapInfo &snapshot)
    {
        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::DoWaitVolumeStatus(const std::string &volId, const std::string &status,
                                                    std::vector<std::string> intermediateState, uint32_t interval, uint32_t retryCount)
    {
        return SUCCESS;
    }

    bool SmartXVolumeHandler::CheckAndDetachVolume(const std::string &volId)
    {
        return true;
    }

    bool SmartXVolumeHandler::LoadCreatedVolumeInfoFromeFile(const VolSnapInfo &snapshot,
        OpenStackPlugin::Volume &newCreateVolume)
    {
        if (m_volumeInfoRepoHandler->Exists(m_snapshotCreateVolumeFile)) {
            std::lock_guard<std::mutex> lock(m_fileMutex);
            if (Utils::LoadFileToStructWithRetry(m_volumeInfoRepoHandler, m_snapshotCreateVolumeFile,
                m_newCreatedVolumeList) != SUCCESS) {
                ERRLOG("Load created volume list info failed.");
                return false;
            }
    
            for (auto volume : m_newCreatedVolumeList.m_volumelist) {
                if (volume.m_snapshotId == snapshot.m_snapshotId && !volume.m_id.empty()) {
                    INFOLOG("snapshot(%s) has been created volume(%s).", volume.m_snapshotId.c_str(), volume.m_id.c_str());
                    newCreateVolume = volume;
                    m_newCreateVolId = volume.m_id;
                    return true;
                }
            }
        }
        ERRLOG("Not found snapshotCreateVolumeFile id director.");
        return false;
    }

    bool SmartXVolumeHandler::InitClient(const std::string &zbshosts)
    {
        try{
        if (zbshosts.empty())
        {
            ERRLOG("ZBS hosts is empty.");
            return false;
        }
        char *err = nullptr;
        m_zbs_hosts = zbshosts;
        zbs_enable_zadp_mode(80);
        m_zbs_context = zbs_create_external(m_zbs_hosts.c_str(), &err);
        if (m_zbs_context == nullptr)
        {
            ERRLOG("Login ZBS failed! Err: %s, ZBS Hosts: %s", err, m_zbs_hosts.c_str());
            return false;
        }
        //m_zbs_databuffer = std::shared_ptr<char>(new char[ZBS_MAX_RW_SIZE], [](char* p) { delete[] p; });
        m_clientInitialized = true;
        }catch (std::exception &e)
        {
            ERRLOG("Init client failed, %s", e.what());
            return false;
        }
        return true;
    }

    /*
    bool SmartXVolumeHandler::LoadCreatedSnapshotVolumeInfo(const BackupSubJobInfo &subJob,
        SnapshotDiskInfo &newCreateVolume)
    {
        SnapshotDiskInfo tmp;
        if (!Module::JsonHelper::JsonStringToStruct(subJob.m_curSnapshotInfo.m_extendInfo, tmp)) {
            ERRLOG("Load create snapshot volume info failed, %s", m_taskId.c_str());
            return false;
        }
        newCreateVolume = tmp;
        return true;
    }*/
/*
    void SmartXVolumeHandler::SetCommonInfo(SmartXRequest &req)
    {
        AuthObj authObj;
        authObj.name = m_appEnv.auth.authkey;
        authObj.passwd = m_appEnv.auth.authPwd;
        authObj.certVerifyEnable = m_certMgr->IsVerifyCert();
        authObj.cert = m_certMgr->GetCertPath();
        authObj.revocationList = m_certMgr->GetRevocationListPath();
        req.SetEndpoint(m_appEnv.endpoint);
        req.SetEnvAddress(m_appEnv.endpoint);
        req.SetIpPort(std::to_string(m_appEnv.port));
        req.SetUserInfo(authObj);
        return;
    }*/

    bool SmartXVolumeHandler::GetVolInfoOnStorage(const std::string &volId, SmartXDiskInfo &volumeDetail)
    {
        /*
        GetDiskInfoOnStorageRequest req;
        SetCommonInfo(req);
        req.SetVolId(volId);
        std::shared_ptr<GetDiskInfoOnStorageResponse> response = m_SmartXClient->GetDiskInfoOnStorage(req);
        if (response == nullptr)
        {
            ERRLOG("Get disk info on storage failed, %s", m_taskId.c_str());
            return false;
        }*/
        // volumeDetail = response->GetInfo().m_data;
        return true;
    }

    template <typename T>
    bool SmartXVolumeHandler::CommonCheckResponse(const T &response)
    {
        if (response == nullptr)
        {
            ERRLOG("%s response is nullptr, %s", m_taskId.c_str());
            return false;
        }
        if (response->GetStatusCode() != static_cast<uint32_t>(Module::SC_OK))
        {
            ERRLOG("Response is not ok. http status code: %d, body : %s, %s", response->GetStatusCode(),
                   (response->GetBody()).c_str(), m_taskId.c_str());
            return true;
        }
    }

    bool SmartXVolumeHandler::CheckTaskStatus(const std::string taskId)
    {
        /*QueryTaskRequest req;
        req.SetTaskId(taskId);
        SetCommonInfo(req);

        int32_t taskStatus = static_cast<int>(SmartXTaskStatus::SmartX_TASK_STARTED);
        std::shared_ptr<QueryTaskResponse> response;
        uint32_t times = 0;
        while (times * COMMON_WAIT_TIME_3S < FIFTEEN_MIN_IN_SEC) {
            response = m_SmartXClient->QueryTask(req);
            if (!CommonCheckResponse(response)) {
                ERRLOG("Query task %s status failed, %s", taskId.c_str(), m_taskId.c_str());
                return false;
            }

            taskStatus = response->GetTaskStatus();
            INFOLOG("taskStatus : %d", taskStatus);
            if (taskStatus != static_cast<int>(SmartXTaskStatus::SmartX_TASK_STARTED) &&
                taskStatus != static_cast<int>(SmartXTaskStatus::SmartX_TASK_BEFORE_START)) {
                break;
            } else {
                sleep(COMMON_WAIT_TIME_3S);
            }
        }
        if (taskStatus != static_cast<int>(SmartXTaskStatus::SmartX_TASK_SUCCESS)) {
            ERRLOG("SmartX taskId %s failed, status %d, stepDesc %s, %s", taskId.c_str(),
                   taskStatus, response->GetTaskStepDesc().c_str(), m_taskId.c_str());
            return false;
        }*/
        return true;
    }

    int32_t SmartXVolumeHandler::DoAttachVolumeToHostInner(const std::string &volId)
    {
        /*AddDiskRequest req;
        SetCommonInfo(req);
        req.SetDomainId(m_serverId);
        AddDomainDiskDevicesReq reqDisk;
        reqDisk.oldPool = m_poolName;
        reqDisk.oldVol = m_volName;
        reqDisk.source = SmartX_ATTACH_VOLUME_EXIST_SOURCE;
        reqDisk.preallocation = m_preallocation;
        // 备份&恢复都使用virtio临时挂载执行任务，RestoreVolMeatadata接口会更新bus类型
        reqDisk.bus = SmartX_ATTACH_VOLUME_BUS_VIRTIO;
        if (!m_isBackup) {
            DomainDiskDevicesResp diskInfo;
            if (!Module::JsonHelper::JsonStringToStruct(m_volInfo.m_metadata, diskInfo)) {
                ERRLOG("Get new domain info failed.");
                return FAILED;
            }
            reqDisk.cache = diskInfo.m_cache;
            reqDisk.ioHangTimeout = diskInfo.m_ioHangTimeout;
            reqDisk.shareable = diskInfo.m_shareable;
            reqDisk.type = diskInfo.m_driverType;
        }
        req.SetDomainDiskDevices(reqDisk);

        std::shared_ptr<AddDiskResponse> response = m_SmartXClient->AddDisk(req);
        if (response == nullptr) {
            ERRLOG("Get disk info on storage failed, %s", m_taskId.c_str());
            return FAILED;
        }
        if (!CheckTaskStatus(response->GetTaskId())) {
            ERRLOG("Attach volume %s on storage failed, %s", volId.c_str(), m_taskId.c_str());
            return FAILED;
        }*/
        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::AttachDiskAndGetDev(const std::string &volId)
    {/*
        std::lock_guard<std::mutex> lock(g_attachVolumeMutex);
        std::vector<std::string> beforeDevList{};
        if (ListDev(beforeDevList) != SUCCESS)
        {
            ERRLOG("Get VolumeDev failed before.");
            return FAILED;
        }
        if (DoAttachVolumeToHostInner(volId) != SUCCESS)
        {
            if (GetAttachLimit() > 0)
            {
                DBGLOG("Attach number check: notify. %s", m_jobId.c_str());
                g_attachCntCv.notify_one();
            }
            ApplicationLabelType labelParam;
            labelParam.level = JobLogLevel::TASK_LOG_ERROR;
            labelParam.label = SMARTX_ATTACH_VOLUME_FAILED_LABEL;
            labelParam.params = std::vector<std::string>{GetHostName(), m_volName};
            labelParam.errCode = SMARTX_ATTACH_VOLUME_FAILED_ERROR;
            labelParam.additionalDesc = std::vector<std::string>{"Attach volume failed."};
            ReportJobDetail(labelParam);
            return FAILED;
        }
        else
        {
            if (!GetAttachedVolInfo(volId, beforeDevList) != SUCCESS)
            {
                ERRLOG("Scan disk failed.");
                return FAILED;
            }
        }*/
        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::DoAttachVolumeToHost(const std::string &volId)
    {/*
        INFOLOG("Wait to attach volume ...");
        int32_t ret = FAILED;
        {
            std::unique_lock<std::mutex> lock(g_attachCntMutex);
            if (GetAttachLimit() == 0)
            {
                g_attachCntCv.wait(lock, []
                                   { return (g_attachLimit > 0); });
                DBGLOG("Attach number check: can attach %ld disk. %s", g_attachLimit, m_jobId.c_str());
            }
            ApplicationLabelType labelParam;
            labelParam.label = SMARTX_ATTACH_VOLUME_LABEL;
            labelParam.params = std::vector<std::string>{GetHostName(), m_volName};
            ReportJobDetail(labelParam);
            if (AttachDiskAndGetDev(volId) != SUCCESS)
            {
                ERRLOG("AttachDiskAndGetDev disk(%s) failed. %s", volId.c_str(), m_jobId.c_str());
                return FAILED;
            }
        }*/
        return SUCCESS;
    }

    bool SmartXVolumeHandler::CheckAndAttachVolume()
    {
        /*std::string volId;
        if (m_isBackup) {
            volId = m_newCreateVolInfo.m_volId;
            m_poolName = m_newCreateVolInfo.m_storagePoolName;
            m_volName = m_newCreateVolInfo.m_volName;
        } else {
            volId = m_volInfo.m_uuid;
            m_poolName = m_volInfo.m_datastore.m_name;
            m_volName = m_volInfo.m_name;
            DomainDiskDevicesResp diskDevice;
            if (!Module::JsonHelper::JsonStringToStruct(m_volInfo.m_metadata, diskDevice)) {
                ERRLOG("Volume metadata trans to diskDevice failed, failed to get disk preallocation.");
                return false;
            }
            m_preallocation = diskDevice.m_preallocation;
            DBGLOG("Disk preallocation: %s", m_preallocation.c_str());
        }

        if (!CheckVolIsAttached(volId)) {
            ERRLOG("Vol(%s) is attached or detach it failed. %s", volId.c_str(), m_taskId.c_str());
            return false;
        }

        if (DoAttachVolumeToHost(volId) == SUCCESS) {
            INFOLOG("Attach Volume %s to host success, %s.", volId.c_str(), m_taskId.c_str());
            return true;
        }
        m_reportArgs = { volId, GetHostName() };
        m_reportPara = {
                    "virtual_plugin_cinder_volume_attach_volume_failed_label", // 标签待修改
                    JobLogLevel::TASK_LOG_ERROR,
                    SubJobStatus::FAILED, 0, 0 };*/
        return false;
    }

    bool SmartXVolumeHandler::CheckVolIsAttached(const std::string &volId)
    {/*
        SmartXDiskInfo volDetail;
        if (!GetVolInfoOnStorage(volId, volDetail))
        {
            ERRLOG("Get volume(%s) detail failed.", volId.c_str());
            return false;
        }

        if (volDetail.m_id == "")
        {
            ERRLOG("Snapshot volume(%s) does not exist.", volId.c_str());
        }

        if (volDetail.m_status != static_cast<int>(SmartXDiskStatus::NORMAL))
        {
            ERRLOG("Snapshot volume(%s) status is abnormal.", volId.c_str());
        }
        INFOLOG("Volume(%s) status is %d.", volId.c_str(), volDetail.m_status);
        bool iRet{true};
        if (!volDetail.m_userList.empty())
        {
            for (const auto &domain : volDetail.m_userList)
            {
                WARNLOG("Vol(%s) has been attached on Vm(%s). %s", volId.c_str(),
                        domain.m_domainId.c_str(), m_taskId.c_str());
                iRet = (DetachVolumeHandle(volId, domain.m_domainId) == SUCCESS) ? iRet : false;
            }
        }
        return iRet;*/
        return true;
    }

    bool SmartXVolumeHandler::GetNewAttachDev(const std::vector<std::string> &beforeDevList)
    {/*
        std::vector<std::string> afterDevList{};
        int retryTimes = 0;
        int countDev = 0;
        std::string newDev;
        while (retryTimes < RETRY_TIMES)
        {
            afterDevList.clear();
            countDev = 0;
            if (ListDev(afterDevList) != SUCCESS)
            {
                ERRLOG("ListDev failed, %s", m_taskId.c_str());
                return false;
            }
            for (const auto &dev : afterDevList)
            {
                if (std::find(beforeDevList.begin(), beforeDevList.end(), dev) != beforeDevList.end())
                {
                    DBGLOG("Find dev(%s) mounted before.", dev.c_str());
                    continue;
                }
                newDev = dev;
                countDev++;
            }
            if (countDev == 1)
            {
                m_diskDevicePath = "/dev/" + newDev;
                INFOLOG("Find dev(%s) just mounted. %s", newDev.c_str(), m_taskId.c_str());
                return true;
            }
            else
            {
                ERRLOG("Dev mount num(%d) is err! %s", countDev, m_taskId.c_str());
                ++retryTimes;
                sleep(COMMON_WAIT_TIME);
            }
        }
        ERRLOG("GetNewAttachDev failed. %s", m_taskId.c_str());*/
        return false;
    }

    bool SmartXVolumeHandler::GetBusDevByVolId(std::string &bus, std::string &dev,
                                               const std::string &volId, const std::string &serverId)
    {/*
        INFOLOG("Enter");
        GetVMDiskInfoRequest req;
        SetCommonInfo(req);
        req.SetDomainId(serverId);
        std::shared_ptr<GetVMDiskInfoResponse> response = m_SmartXClient->GetVMDiskInfo(req);
        if (response == nullptr)
        {
            ERRLOG("Get list of vols on agent failed, %s", m_taskId.c_str());
            return false;
        }
        for (const auto &disk : response->GetInfo().m_responses)
        {
            if (disk.m_id != volId)
            {
                continue;
            }
            else
            {
                bus = disk.m_bus;
                dev = disk.m_device;
                return true;
            }
        }
            */
        return false;
    }

    bool SmartXVolumeHandler::GetAttachedVolInfo(const std::string &volId,
                                                 const std::vector<std::string> &beforeDevList)
    {/*
        INFOLOG("Enter");
        if (!GetBusDevByVolId(m_bus, m_dev, volId, m_serverId))
        {
            ERRLOG("Get bus dev of vol(%s) on Vm(%s) failed, %s", volId.c_str(), m_serverId.c_str(),
                   m_taskId.c_str());
            return false;
        }

        if (!GetNewAttachDev(beforeDevList))
        {
            ERRLOG("Get NewAttach Dev failed, %s", m_taskId.c_str());
            return false;
        }
        INFOLOG("Get device path is %s.", m_diskDevicePath.c_str());
        int retryTimes = 0;
        while (retryTimes < SCAN_DISK_RETRY_TIMES)
        {
            if (boost::filesystem::exists(m_diskDevicePath))
            {
                INFOLOG("Device path %s exists.", m_diskDevicePath.c_str());
                return true;
            }
            else
            {
                retryTimes++;
                WARNLOG("Attached vol(%s) path(%s) is not ready, retry %d times",
                        volId.c_str(), m_diskDevicePath.c_str(), retryTimes);
                sleep(COMMON_WAIT_TIME);
            }
        }

        ERRLOG("Find the attached vol %s on agent failed, %s", volId.c_str(), m_taskId.c_str());*/
        return false;
    }

    int32_t SmartXVolumeHandler::DoCreateVolumeFromSnapShotId(const VolSnapInfo &snapshot)
    {
        if (LoadCreatedVolumeInfoFromeFile(snapshot, m_newCreateVolInfo))
        {
            INFOLOG("snapshot(%s) has been created volume(%s).", m_newCreateVolInfo.m_snapshotId.c_str(),
                    m_newCreateVolInfo.m_id.c_str());
            return SUCCESS;
        }
        if (DoCreateNewVolumeFromSnapShotId(snapshot) != SUCCESS)
        {
            ERRLOG("Snapshot(%s) create volume failed.", snapshot.m_snapshotId.c_str());
            return FAILED;
        }
        return SUCCESS;
    }


    int32_t SmartXVolumeHandler::Open(const VolOpenMode &mode, const BackupSubJobInfo &jobInfo)
    {
        /*if (!LoadCreatedSnapshotVolumeInfo(jobInfo, m_newCreateVolInfo))
        {
            ERRLOG("Load snapshot info failed.");
            return FAILED;
        }*/
        m_volId = jobInfo.m_curSnapshotInfo.m_storageSnapId;

        // 获取volume对象
        if (zbs_volume_get_by_id(m_zbs_context, m_volId.c_str(), &m_volume) != 0)
        {
            ERRLOG("Get Volume object failed.");
            return FAILED;
        }

        // 获取有数据的区域
        zbs_diff_t diff;
        auto ret = zbs_get_written_area(m_zbs_context, m_volId.c_str(), 0, m_volume.size >> 30, &diff);
        if (ret != 0)
        {
            ERRLOG("Get written area failed.");
            return FAILED;
        }
        m_zbs_diff_iter = zbs_diff_iter_begin(diff, DIRTY_RANGE_BLOCK_SIZE);
        INFOLOG("Start to open disk for backup success. vol size: %ld", m_volume.size);
        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::Open(const VolOpenMode &mode)
    {
        LOGGUARD("Enter Open Volume for restore, volId: %s", m_volId.c_str());
        if (zbs_volume_get_by_id(m_zbs_context, m_volId.c_str(), &m_volume) != 0)
        {
            ERRLOG("Get Volume object failed.");
            return FAILED;
        }

        INFOLOG("Start to open disk for restore success.ID:[%s]", m_volId.c_str());
        return SUCCESS;
    }

    bool SmartXVolumeHandler::GetVolBusDev(std::string &busDevStr, const std::string &detachVolId,
                                           const std::string &serverId)
    {
        if (m_bus == "" || m_dev == "")
        {
            std::string bus;
            std::string dev;
            if (!GetBusDevByVolId(bus, dev, detachVolId, serverId))
            {
                ERRLOG("Get list of vols on agent failed, %s", m_taskId.c_str());
                return false;
            }
            busDevStr = bus + "-" + dev;
        }
        else
        {
            busDevStr = m_bus + "-" + m_dev;
        }
        DBGLOG("Get vol(%s) bus dev(%s) on Vm(%s). %s", detachVolId.c_str(), busDevStr.c_str(), serverId.c_str(),
               m_taskId.c_str());
        return true;
    }

    bool SmartXVolumeHandler::CheckBusDevStr(const std::string &BusDevStr, const std::string &serverId)
    {/*
        GetVMDiskInfoRequest req;
        SetCommonInfo(req);
        req.SetDomainId(serverId);
        std::shared_ptr<GetVMDiskInfoResponse> response = m_SmartXClient->GetVMDiskInfo(req);
        if (response == nullptr)
        {
            ERRLOG("Get list of vols on agent failed, %s", m_taskId.c_str());
            return false;
        }
        for (const auto &disk : response->GetInfo().m_responses)
        {
            if ((disk.m_bus + "-" + disk.m_device) == BusDevStr)
            {
                WARNLOG("Find dev(%s) still mounted, volId(%s)", BusDevStr.c_str(), disk.m_id.c_str());
                return false;
            }
        }*/
        return true;
    }

    int32_t SmartXVolumeHandler::DoDetachVolumeFromeHostInner(const std::string &detachVolId, const std::string &serverId)
    {/*
        std::lock_guard<std::mutex> lock(g_attachVolumeMutex);
        DBGLOG("Begin Detach Volume(%s)", detachVolId.c_str());

        std::string busDevStr;
        if (!GetVolBusDev(busDevStr, detachVolId, serverId))
        {
            ERRLOG("Get disk(%s) bus-dev string on vm(%s) failed, %s", detachVolId.c_str(), serverId.c_str(),
                   m_taskId.c_str());
            return FAILED;
        }

        DetachDiskOnVMRequest req;

        req.SetParam(serverId, busDevStr);
        SetCommonInfo(req);
        std::vector<std::string> beforeDevList{};
        if (ListDev(beforeDevList) != SUCCESS)
        {
            ERRLOG("ListDev on vm %s failed, %s", serverId.c_str(), m_taskId.c_str());
            return FAILED;
        }
        int retryNum{0};
        std::shared_ptr<SmartXResponse> response = std::make_shared<SmartXResponse>();
        while (retryNum < RETRY_TIMES)
        {
            response = m_SmartXClient->DetachDiskOnVM(req);
            if (response == nullptr || !CheckTaskStatus(response->GetTaskId()))
            {
                ERRLOG("Detach disk %s on vm %s failed, %s", detachVolId.c_str(), serverId.c_str(), m_taskId.c_str());
                if (!CheckBusDevStr(busDevStr, serverId))
                {
                    ++retryNum;
                    sleep(COMMON_WAIT_TIME);
                    continue;
                }
                break;
            }
            break;
        }
        return CheckDetachDevList(beforeDevList);*/
        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::CheckDetachDevList(const std::vector<std::string> &beforeDevList)
    {/*
        std::vector<std::string> afterDevList;
        int countDev = 0;
        int retryTimes = 0;
        std::string detachDev;
        while (retryTimes < RETRY_TIMES)
        {
            afterDevList.clear();
            countDev = 0;
            if (ListDev(afterDevList) != SUCCESS)
            {
                ERRLOG("ListDev afterfailed, %s", m_taskId.c_str());
                return FAILED;
            }
            for (const std::string &dev : beforeDevList)
            {
                if (std::find(afterDevList.begin(), afterDevList.end(), dev) != afterDevList.end())
                {
                    DBGLOG("Find dev(%s) mounted before.", dev.c_str());
                    continue;
                }
                detachDev = dev;
                countDev++;
            }
            if (countDev == 1)
            {
                INFOLOG("Check vol dev(%s) is detached.", detachDev.c_str());
                return SUCCESS;
            }
            else
            {
                retryTimes++;
                WARNLOG("Detach vol is not ready, retry %d times", retryTimes);
                sleep(COMMON_WAIT_TIME);
            }
        }*/
        ERRLOG("CheckDetachDevList failed. %s", m_taskId.c_str());
        return FAILED;
    }

    int32_t SmartXVolumeHandler::DoDetachVolumeFromeHost(const std::string &detachVolId, const std::string &serverId)
    {
        int32_t ret = FAILED;
        if (DoDetachVolumeFromeHostInner(detachVolId, serverId) != SUCCESS)
        {
            return FAILED;
        }

        std::unique_lock<std::mutex> lock(g_attachCntMutex);
        if (GetAttachLimit() > 0)
        {
            DBGLOG("Attach number check: notify. %s", m_jobId.c_str());
            g_attachCntCv.notify_one();
        }
        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::Close()
    {
        if (m_zbs_context != nullptr)
        {
            zbs_destroy(m_zbs_context);
            m_zbs_context = nullptr;
        }
        return SUCCESS;
    }

    /**
     * @brief 从指定偏移量读取数据到缓冲区
     *
     * @param offsetInBytes 数据读取的起始偏移量（字节）
     * @param bufferSizeInBytes 请求读取的数据大小（字节），返回实际读取的大小
     * @param buffer 存储读取数据的缓冲区
     * @return int 成功返回0，失败返回错误码
     */
    int SmartXVolumeHandler::ReadData(zbs_t zbs, const char *volume_id, uint64_t offsetInBytes, uint64_t &bufferSizeInBytes,
                                      std::shared_ptr<uint8_t[]> &buffer)
    {

        uint64_t bytes_to_read = bufferSizeInBytes > 0 ? bufferSizeInBytes : UINT64_MAX;
        uint64_t offset = offsetInBytes;    
        uint32_t bytes_read = 0;
        while (bytes_to_read > 0)
        {
            uint32_t read_len = std::min(bytes_to_read, ZBS_MAX_RW_SIZE);
            int res = zbs_read(zbs, volume_id, reinterpret_cast<char*>(buffer.get())+bytes_read, read_len, offset);
            if (res != 0)
            {
                if (res != zbs_error_code::LIBZBS_EOK)
                {                    
                    ERRLOG("Read volume failed at offset %llu, rc: %s", offset, zbs_strerror(res));
                    return res;
                }
                break;
            }          
    
            offset += read_len;
            bytes_read += read_len;
            if (bytes_to_read != UINT64_MAX)
            {
                bytes_to_read -= read_len;
            }
    
            if (read_len < ZBS_MAX_RW_SIZE)
            {
                break;
            }
        }

        return 0;
    }

    int32_t SmartXVolumeHandler::ReadBlocks(const uint64_t &offsetInBytes, uint64_t &bufferSizeInBytes, std::shared_ptr<uint8_t[]> &buffer,
                                            std::shared_ptr<uint8_t[]> &calBuffer, std::shared_ptr<uint8_t[]> &readBuffer)
    {

        int res = ReadData(m_zbs_context, m_volId.c_str(), offsetInBytes, bufferSizeInBytes, buffer);
        if (res != 0)
        {
            ERRLOG("Backup Volume [%s] failed.", m_newCreateVolInfo.m_name.c_str());
            return FAILED;
        }
        uint64_t readStartAddr = offsetInBytes / DEFAULT_BLOCK_SIZE * SHA256_DIGEST_LENGTH;

        if (m_backupType == AppProtect::BackupJobType::INCREMENT_BACKUP)
        {
            if (CalculateSha256::CalculateSha256Value(buffer, bufferSizeInBytes, calBuffer) != SUCCESS)
            {
                ERRLOG("Volume calculate hash data failed. start addr: %lld", offsetInBytes);
                return FAILED;
            }
            if (ReadHashData(readStartAddr, readBuffer))
            {
                if (memcmp(readBuffer.get(), calBuffer.get(), SHA256_DIGEST_LENGTH) == 0)
                {
                    return DATA_SAME_IGNORE_WRITE;
                }
            }
            else
            {
                WARNLOG("Read volume hash data failed, start addr: %llu, change the backuptype to full backup",
                        readStartAddr);
                m_backupType = AppProtect::BackupJobType::FULL_BACKUP;
            }

            if (!UpdateHashValue(readStartAddr, calBuffer))
            {
                ERRLOG("Failed to update hash value, start addr(%lld).", readStartAddr);
                return FAILED;
            }
        }
        else if (m_backupType == AppProtect::BackupJobType::FULL_BACKUP)
        {
            if (memcmp(buffer.get(), GetAllZeroDirtyRangeDataPtr().get(), DIRTY_RANGE_BLOCK_SIZE) == 0)
            {
                calBuffer = GetAllZeroDirtyRangeShaPtr();
                if (calBuffer == nullptr)
                {
                    ERRLOG("Failed to get all zero dirty range sha ptr.");
                    return FAILED;
                }
                if (!UpdateHashValue(readStartAddr, calBuffer))
                {
                    ERRLOG("Failed to update hash value, start addr(%lld).", readStartAddr);
                    return FAILED;
                }
                return DATA_ALL_ZERO_IGNORE_WRITE;
            }
            if (CalculateSha256::CalculateSha256Value(buffer, bufferSizeInBytes, calBuffer) != SUCCESS)
            {
                ERRLOG("Volume calculate hash data failed. start addr: %lld", offsetInBytes);
                return FAILED;
            }
            if (!UpdateHashValue(readStartAddr, calBuffer))
            {
                ERRLOG("Failed to update hash value, start addr(%lld).", readStartAddr);
                return FAILED;
            }
        }
        return SUCCESS;
    }

    std::shared_ptr<uint8_t[]> SmartXVolumeHandler::GetAllZeroDirtyRangeShaPtr()
    {
        if (m_allZeroDirtyRangeShaPtr != nullptr)
        {
            return m_allZeroDirtyRangeShaPtr;
        }
        static std::mutex mtx;
        std::lock_guard<std::mutex> lock(mtx);
        if (m_allZeroDirtyRangeShaPtr == nullptr)
        {
            std::shared_ptr<unsigned char[]> dirtyRangeDataPtr = std::make_unique<unsigned char[]>(DIRTY_RANGE_BLOCK_SIZE);
            memset_s(dirtyRangeDataPtr.get(), DIRTY_RANGE_BLOCK_SIZE, 0, DIRTY_RANGE_BLOCK_SIZE);
            m_allZeroDirtyRangeShaPtr = std::make_unique<unsigned char[]>(SHA256_DIGEST_LENGTH);
            if (CalculateSha256::CalculateSha256Value(dirtyRangeDataPtr, static_cast<uint64_t>(DIRTY_RANGE_BLOCK_SIZE),
                                                      m_allZeroDirtyRangeShaPtr) != SUCCESS)
            {
                ERRLOG("Cal all zero data's sha256 value failed.");
            }
        }
        return m_allZeroDirtyRangeShaPtr;
    }

    int32_t SmartXVolumeHandler::WriteData(zbs_t zbs, const char *volume_id, uint64_t offsetInBytes, uint64_t &bufferSizeInBytes, std::shared_ptr<uint8_t[]> &buffer)
    {
        //DBGLOG("***Write at offset %llu, size %d***", offsetInBytes, bufferSizeInBytes);
        // 将数据写入volume
        int res = WriteDataExtended(zbs, volume_id, buffer, bufferSizeInBytes, offsetInBytes);
        if (res != 0)
        {
            ERRLOG("Write volume failed at offset %d, rc: %s", offsetInBytes, zbs_strerror(res));
            return res;
        }

        return 0;
    }

    int32_t SmartXVolumeHandler::WriteDataExtended(zbs_t zbs, const char *volume_id, std::shared_ptr<uint8_t[]> data, uint64_t dataSize, uint64_t offset)
    {        
        uint64_t bytesToWrite = dataSize;
        uint64_t writeOffset = offset;
        uint8_t *dataPtr = data.get();

        while (bytesToWrite > 0)
        {
            uint64_t chunkSize = std::min(bytesToWrite, ZBS_MAX_RW_SIZE);

            int res = zbs_write(zbs, volume_id, reinterpret_cast<char *>(dataPtr), chunkSize, writeOffset);
            if (res != 0)
            {
                ERRLOG("Write volume failed at offset %llu, chunk size: %llu, rc: %s",
                       writeOffset, chunkSize, zbs_strerror(res));
                return res;
            }

            bytesToWrite -= chunkSize;
            writeOffset += chunkSize;
            dataPtr += chunkSize;
        }

        return 0;
    }

    int32_t SmartXVolumeHandler::WriteBlocks(const uint64_t &offsetInBytes, uint64_t &bufferSizeInBytes, std::shared_ptr<uint8_t[]> &buffer)
    {
        if (m_zbs_context == nullptr || buffer == nullptr)
        {
            ERRLOG("ZBS context is empty.");
            return Module::FAILED;
        }
        if (WriteData(m_zbs_context, m_volId.c_str(), offsetInBytes, bufferSizeInBytes, buffer) != 0)
        {
            return Module::FAILED;
        }
        int32_t ret = SUCCESS;
        TP_START("TP_WriteBlocks", 1, &ret);
        TP_END
        if (ret == FAILED)
        {
            return Module::FAILED;
        }

        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::InitializeVolumeInfo()
    {
        if (m_jobHandle == nullptr)
        {
            ERRLOG("Job handle is null.");
            return FAILED;
        }
        m_isBackup = m_jobHandle->GetJobType() == JobType::BACKUP;
        m_volSizeInBytes = m_volInfo.m_volSizeInBytes; // 卷大小
        m_taskId = m_jobHandle->GetTaskId();
        InitRepoHandler();
        if (m_isBackup && BackupInitBaseInfo() != SUCCESS)
        {
            return FAILED;
        }
        m_serverId = GetProxyHostId();
        if (m_serverId.empty())
        {
            ERRLOG("Get server id failed, %s.", m_taskId.c_str());
            return FAILED;
        }

        m_appEnv = m_jobHandle->GetAppEnv();
        m_application = m_jobHandle->GetApp();
        return SUCCESS;
    }

    int32_t SmartXVolumeHandler::BackupInitBaseInfo()
    {
        if (m_metaRepoHandler == nullptr || m_volumeInfoRepoHandler == nullptr)
        {
            ERRLOG("Create meta repository failed.");
            return FAILED;
        }
        m_volHashFile = m_metaRepoPath + VIRT_PLUGIN_VOLUMES_HASH_DIR + m_volInfo.m_uuid + "_hash.record";
        m_backupType = m_jobHandle->GetBackupType();
        m_volHashFileIsExist = m_metaRepoHandler->Exists(m_volHashFile);
        m_snapshotCreateVolumeFile = m_metaRepoPath + VIRT_PLUGIN_SNAPHOT_CREATE_VOLUME_INFO;
        if (m_backupType == AppProtect::BackupJobType::FULL_BACKUP || (!m_volHashFileIsExist))
        {
            m_backupType = AppProtect::BackupJobType::FULL_BACKUP;
            std::string hashDir = m_metaRepoPath + VIRT_PLUGIN_VOLUMES_HASH_DIR;
            m_metaRepoHandler->CreateDirectory(hashDir);
            if (m_metaRepoHandler->Open(m_volHashFile, "w") != SUCCESS)
            {
                ERRLOG("Create file %s failed.", m_volHashFile.c_str());
                return FAILED;
            }
            if (m_metaRepoHandler->Close() != SUCCESS)
            {
                ERRLOG("Close file %s failed.", m_volHashFile.c_str());
                return FAILED;
            }
        }

        if (m_metaRepoHandler->Open(m_volHashFile, "r+") != SUCCESS)
        {
            ERRLOG("Open file(%s) failed.", m_volHashFile.c_str());
            return FAILED;
        }
        return SUCCESS;
    }
    int32_t SmartXVolumeHandler::GetDirtyRanges(const VolSnapInfo &preVolSnapshot, const VolSnapInfo &curVolSnapshot,
                                                DirtyRanges &dirtyRanges, const uint64_t startOffset, uint64_t &endOffset)
    {
        if (m_zbs_context == nullptr || curVolSnapshot.m_snapshotId.empty())
        {
            dirtyRanges.UseFull();
            DirtyRange everything(startOffset, endOffset - startOffset);
            (void)dirtyRanges.AddRange(everything);
            return SUCCESS;            
        }
        zbs_snapshot_t snapshot;
        int res = zbs_snapshot_get_by_id(m_zbs_context, curVolSnapshot.m_storageSnapId.c_str(), &snapshot);
        if (res != 0)
        {
            ERRLOG("Failed to get snapshot info, rc: %s", zbs_strerror(res));
            return FAILED;
        }
        zbs_diff_t diff;
        DBGLOG("Backup Type:[%d].preSnapshotId: [%s], curSnapshotId:[%s]", m_backupType, preVolSnapshot.m_storageSnapId.c_str(), curVolSnapshot.m_storageSnapId.c_str());
                
        if (m_backupType == AppProtect::BackupJobType::FULL_BACKUP)
        {
            if (zbs_get_written_area(m_zbs_context, curVolSnapshot.m_storageSnapId.c_str(), startOffset >> 30, endOffset >> 30, &diff) != 0)
            {
                ERRLOG("FULL: Get volume diff failed.SnapshotId: %s", curVolSnapshot.m_snapshotId.c_str());
                return FAILED;
            }
        }
        else
        {
            if (zbs_get_volume_diff(m_zbs_context, preVolSnapshot.m_storageSnapId.c_str(), curVolSnapshot.m_storageSnapId.c_str(), startOffset >> 30, endOffset >> 30, &diff) != 0)
            {
                ERRLOG("INRC: Get volume diff failed.preSnapshotId: [%s], curSnapshotId:[%s]", preVolSnapshot.m_storageSnapId.c_str(), curVolSnapshot.m_storageSnapId.c_str());
                return FAILED;
            } 
        }
        

        zbs_diff_iter_t iter = zbs_diff_iter_begin(diff, snapshot.block_size);

        while (iter != zbs_diff_iter_end(diff))
        {
            diff_range_t range = zbs_diff_iter_deref(iter);
            //DBGLOG("Range start [%u], size [%d]", range.start, range.length);
            DirtyRange dr(range.start, range.length);
            dirtyRanges.AddRange(dr);
            iter = zbs_diff_iter_next(iter);
        }

        return SUCCESS;
    }

    bool SmartXVolumeHandler::ReadHashData(uint64_t startAddr, std::shared_ptr<uint8_t[]> &hashBuffer)
    {
        int32_t retryTimes = 0;
        while (retryTimes < MAX_EXEC_COUNT)
        {
            std::lock_guard<std::mutex> lock(m_metaRepoHandler->m_repoMutex);
            if (m_metaRepoHandler->Seek(startAddr) != SUCCESS)
            {
                ERRLOG("Seek hash file <%llu> failed", startAddr);
                sleep(RETRY_INTERVAL_SECOND);
                retryTimes++;
                continue;
            }
            if (m_metaRepoHandler->Read(hashBuffer, SHA256_DIGEST_LENGTH) == SHA256_DIGEST_LENGTH)
            {
                return true;
            }
            ERRLOG("Read hash to file failed, try again.");
            sleep(RETRY_INTERVAL_SECOND);
            retryTimes++;
        }
        return false;
    }

    bool SmartXVolumeHandler::UpdateHashValue(uint64_t startAddr, std::shared_ptr<uint8_t[]> &hashBuffer)
    {
        int32_t retryTimes = 0;
        while (retryTimes < MAX_EXEC_COUNT)
        {
            {
                std::lock_guard<std::mutex> lock(m_metaRepoHandler->m_repoMutex);
                if (m_metaRepoHandler->Seek(startAddr) != SUCCESS)
                {
                    ERRLOG("Seek hash file <%llu> failed", startAddr);
                    sleep(RETRY_INTERVAL_SECOND);
                    retryTimes++;
                    continue;
                }
                if (m_metaRepoHandler->Write(hashBuffer, SHA256_DIGEST_LENGTH) == SHA256_DIGEST_LENGTH)
                {
                    return true;
                }
            }
            ERRLOG("Write hash to file failed, try again.");
            sleep(RETRY_INTERVAL_SECOND);
            retryTimes++;
        }
        return false;
    }

    uint64_t SmartXVolumeHandler::GetAttachLimit()
    {
        /*if (g_versionAttachLimit == -1) {
            std::string cwVersion = "";
            // 8.2系列版本支持16个虚拟机磁盘挂载
            if (!GetSmartXVersion(cwVersion) ||
                cwVersion.substr(0, SMARTX_VERSION_V1.length()) == SMARTX_VERSION_V1) {
                g_versionAttachLimit = SMARTX_ATTACH_LIMIT_V1;
            } else {
                g_versionAttachLimit = SMARTX_ATTACH_LIMIT_V2;
            }
            INFOLOG("Attach number check: version attach limit %d", g_versionAttachLimit);
        }
        uint64_t attached = GetAttachedVolNumber();
        if (attached == 0) {
            g_attachLimit = g_versionAttachLimit;
        } else {
            g_attachLimit = g_versionAttachLimit <= attached ? 0 : g_versionAttachLimit - attached;
        }
        INFOLOG("Attach number check: already attached: %ld, left: %ld, %s", attached, g_attachLimit, m_jobId.c_str());*/
        return g_attachLimit;
    }

    uint64_t SmartXVolumeHandler::GetAttachedVolNumber()
    {
        /*GetVMDiskInfoRequest req;
        SetCommonInfo(req);
        req.SetDomainId(m_serverId);
        std::shared_ptr<GetVMDiskInfoResponse> response = m_SmartXClient->GetVMDiskInfo(req);
        if (response == nullptr) {
            ERRLOG("Attach number check: get list of vols on agent failed, %s", m_taskId.c_str());
            return 0;
        }
        return response->GetInfo().m_responses.size();*/
        return 0;
    }

    std::string SmartXVolumeHandler::GetHostName()
    {
        /*if (!m_serverName.empty()) {
            return m_serverName;
        }
        GetVMInfoRequest req;
        SetCommonInfo(req);
        req.SetDomainId(m_serverId);
        std::shared_ptr<GetVMInfoResponse> resp = m_SmartXClient->GetVMInfo(req);
        if (resp == nullptr) {
            ERRLOG("Get VM info failed, %s", m_taskId.c_str());
            return "";
        }
        m_serverName = std::move(resp->GetVmInfo().m_responses[0].m_host.m_name);
        INFOLOG("Set serverName : %s", m_serverName.c_str());
        return m_serverName;*/
        return "";
    }

    // 实现 GetVolumeSize 函数
    uint64_t SmartXVolumeHandler::GetVolumeSize()
    {
        return m_volInfo.m_volSizeInBytes;
    }

    // 实现 TestDeviceConnection 函数
    int32_t SmartXVolumeHandler::TestDeviceConnection(const std::string &authExtendInfo, int32_t &erroCode)
    {
        // TODO: 实现具体的连接测试逻辑
        return SUCCESS;
    }

    // 实现 CleanLeftovers 函数
    int32_t SmartXVolumeHandler::CleanLeftovers()
    {
        // TODO: 实现清理残留资源的逻辑
        return SUCCESS;
    }

    // 实现 Flush 函数
    int32_t SmartXVolumeHandler::Flush()
    {
        // TODO: 实现刷新操作
        return SUCCESS;
    }

    // 实现 GetDiskDeviceFile 函数
    std::shared_ptr<DiskDeviceFile> SmartXVolumeHandler::GetDiskDeviceFile()
    {
        // TODO: 返回实际的 DiskDeviceFile 实例
        return nullptr;
    }
}