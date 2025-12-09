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
#ifndef SMARTX_VOLUME_HANDLER_H
#define SMARTX_VOLUME_HANDLER_H

#include "common/Constants.h"
#include "common/utils/Utils.h"
#include "log/Log.h"
#include "volume_handlers/VolumeHandler.h"
//#include "protect_engines/smartx/api/client/SmartXClient.h"
#include "repository_handlers/factory/RepositoryFactory.h"
#include "common/sha256/Sha256.h"
#include "protect_engines/smartx/common/SmartXConstants.h"
#include "zadp/include/zbs/libzbs.h"

using namespace VirtPlugin;

const std::string SMARTX_DISK_STATUS_NORMAL = "normal";

/*class SnapShotExtenInfo {
public:
    std::string m_groupSnapShotId;      // 快照所属组ID
    std::string m_volumeType;   // 快照原卷所属的VolumeType
 
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_groupSnapShotId, group_snapshot_id)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_volumeType, volume_type)
    END_SERIAL_MEMEBER
};*/

namespace SmartXPlugin {
extern uint64_t g_attachLimit;
extern std::mutex g_attachCntMutex;
extern std::condition_variable g_attachCntCv;
extern std::mutex g_attachVolumeMutex;

class ProtectExtendInfo {
public:
    std::string m_projectId;
    std::string m_domainName;
    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_projectId, projectId)
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_domainName, domainName)
    END_SERIAL_MEMEBER
};

class NewCreatedVolumeList
{
public:
    std::vector<OpenStackPlugin::Volume> m_volumelist;

    BEGIN_SERIAL_MEMEBER
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_volumelist, volumes)
    END_SERIAL_MEMEBER
};

class SmartXVolumeHandler : public VolumeHandler {
public:
    SmartXVolumeHandler() = delete;
    SmartXVolumeHandler(std::shared_ptr<JobHandle> jobHandle, const VolInfo &volInfo, std::string jobId, std::string subJobId);
    virtual ~SmartXVolumeHandler() {
        Close();
    }
    bool CheckAndAttachVolume();
    bool InitClient(const std::string &zbshosts);
    int32_t InitializeVolumeInfo();
    bool IsClientInitialized(){
        return m_clientInitialized;
    }

    int32_t ReadBlocks(const uint64_t& offsetInBytes, uint64_t& bufferSizeInBytes, std::shared_ptr<uint8_t[]> &buffer,
        std::shared_ptr<uint8_t[]> &calBuffer, std::shared_ptr<uint8_t[]> &readBuffer);
    int32_t WriteBlocks(const uint64_t& offsetInBytes, uint64_t& bufferSizeInBytes, std::shared_ptr<uint8_t[]> &buffer);

private:
    int32_t Open(const VolOpenMode &mode, const BackupSubJobInfo &jobInfo) override;
    int32_t Open(const VolOpenMode &mode) override;
    bool FormCreateVolmeInfo(const VolSnapInfo &snapshot, std::string &body);
    int32_t DoAttachVolumeToHost(const std::string &volumeId);
    int32_t DoCreateNewVolumeFromSnapShotId(const VolSnapInfo &snapshot);
    int32_t DoWaitVolumeStatus(const std::string &volId, const std::string &status,
        std::vector<std::string> intermediateState = {}, uint32_t interval = 30, uint32_t retryCount = 5) override;
    int32_t DoDetachVolumeFromeHost(const std::string &detachVolId, const std::string &serverId);
    int32_t DoCreateVolumeFromSnapShotId(const VolSnapInfo &snapshot);
    bool CheckAndDetachVolume(const std::string &volId);
    int32_t Close() override;
    std::string GetProxyHostId();

    //void SetCommonInfo(SmartXRequest& req);
    //bool LoadCreatedSnapshotVolumeInfo(const BackupSubJobInfo &subJob, SnapshotDiskInfo &newCreateVolume);
    bool GetVolInfoOnStorage(const std::string &volId, SmartXDiskInfo &volumeDetail);
    bool CheckTaskStatus(const std::string taskId);
    bool GetAttachedVolInfo(const std::string &volId, const std::vector<std::string> &beforeDevList);
    bool GetNewAttachDev(const std::vector<std::string> &beforeDevList);
    template<typename T>
    bool CommonCheckResponse(const T &response);
    
    //bool GetSmartXVersion(std::string &version);
    uint64_t GetAttachLimit();
    uint64_t GetAttachedVolNumber();
    int32_t DoDetachVolumeFromeHostInner(const std::string &detachVolId, const std::string &serverId);
    int32_t DoAttachVolumeToHostInner(const std::string &volId);
    bool CheckVolIsAttached(const std::string &volId);
    bool GetBusDevByVolId(std::string &bus, std::string &dev, const std::string &volId,
        const std::string &serverId);
    bool GetVolBusDev(std::string &busDevStr, const std::string &detachVolId, const std::string &serverId);
    int32_t AttachDiskAndGetDev(const std::string &volId);
    int32_t CheckDetachDevList(const std::vector<std::string> &beforeDevList);
    bool CheckBusDevStr(const std::string &BusDevStr, const std::string &serverId);
    std::string GetHostName();
    int32_t GetDirtyRanges(const VolSnapInfo &preVolSnapshot, const VolSnapInfo &curVolSnapshot,
        DirtyRanges &dirtyRanges, const uint64_t startOffset, uint64_t &endOffset);
    int ReadData(zbs_t zbs, const char *volume_id, uint64_t offsetInBytes, uint64_t &bufferSizeInBytes,
            std::shared_ptr<uint8_t[]> &buffer);
    int32_t WriteData(zbs_t zbs, const char *volume_id, uint64_t offsetInBytes, uint64_t &bufferSizeInBytes, std::shared_ptr<uint8_t[]> &buffer);
    int32_t WriteDataExtended(zbs_t zbs, const char *volume_id, std::shared_ptr<uint8_t[]> data, uint64_t dataSize, uint64_t offset);
    int32_t BackupInitBaseInfo();
    uint64_t GetVolumeSize();
    int32_t TestDeviceConnection(const std::string &authExtendInfo, int32_t &retCode) override;
    int32_t CleanLeftovers();
    int32_t Flush();
    std::shared_ptr<DiskDeviceFile> GetDiskDeviceFile();
    bool UpdateHashValue(uint64_t startAddr, std::shared_ptr<uint8_t[]> &hashBuffer);
    bool ReadHashData(uint64_t startAddr, std::shared_ptr<uint8_t[]> &hashBuffer);
    bool LoadCreatedVolumeInfoFromeFile(const VolSnapInfo &snapshot, OpenStackPlugin::Volume &newCreateVolume);
    std::shared_ptr<uint8_t[]> GetAllZeroDirtyRangeShaPtr();
    void SetZBSHosts(const std::string &zbsHosts)
    {
        m_zbs_hosts = zbsHosts;
    }

private:
    //std::shared_ptr<SmartXClient> m_SmartXClient = nullptr;
    std::shared_ptr<CertManger> m_certMgr = nullptr;
    //SnapshotDiskInfo m_newCreateVolInfo;
    bool m_isBackup = false;
    uint64_t m_volSizeInBytes {0};
    std::string m_serverId = "";
    AppProtect::ApplicationEnvironment m_appEnv;
    AppProtect::Application m_application;
    std::string m_taskId;
    SnapshotInfo m_snapshotInfo;
    std::string m_bus = "";
    std::string m_dev = "";
    std::string m_datacenter;
    std::string m_volId;
    std::string m_volName;
    std::string m_volHashFile;
    bool m_volHashFileIsExist { false };
    std::string m_zbs_hosts;//从job的extendInfo字段中获取
    void* m_zbs_context = nullptr;
    OpenStackPlugin::Volume m_newCreateVolInfo;
    NewCreatedVolumeList m_newCreatedVolumeList;  // 本次备份所有快照创建的卷信息
    std::string m_snapshotCreateVolumeFile;
    //zbs_diff_t m_zbs_diff;
    zbs_volume_t m_volume;
    zbs_diff_iter_t m_zbs_diff_iter;
    std::string m_volumeAvailableStatus;
    //std::shared_ptr<char> m_zbs_databuffer;
    AppProtect::BackupJobType m_backupType;
    std::string m_newCreateVolId;
    static std::shared_ptr<uint8_t[]> m_allZeroDirtyRangeShaPtr;
    bool m_clientInitialized = false;
};

}
#endif
