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
#include <utility>
#include <boost/algorithm/string.hpp>
#include <config_reader/ConfigIniReader.h>
#include "json/json.h"
#include "log/Log.h"
#include "common/utils/Utils.h"
#include "protect_engines/smartx/common/SmartXConstants.h"
#include "SmartXResourceManager.h"

using AppProtect::ResourceResultByPage;
using namespace VirtPlugin;

namespace SmartXPlugin {
namespace {
std::map<std::string, std::string> urlMap = {
    {"SmartXOrganization", "organizations"},
    {"SmartXHostPool",   "datacenters"},
    {"SmartXCluster",  "clusters"},
    {"SmartXHost",     "hosts"},    
    {"SmartXVm",       "vms"},
    {"SmartXDisk",     "disks"}    
};
std::map<int, std::string> osTypeMap = {
    {0, "other"},
    {1, "linux"},
    {2, "windows"}
};
const std::string MGM_NODE_REMARK = "Management Node VM";
const int32_t MAX_NUM_PER_PAGE = 500;
}

SmartXResourceManager::SmartXResourceManager(const ApplicationEnvironment appEnv, QueryByPage pageInfo,
    std::shared_ptr<SmartXClient> m_Client)
    : m_appEnv(appEnv), m_condition(pageInfo), m_smartxClient(std::move(m_Client))
{
    if (m_smartxClient == nullptr) {
        ERRLOG("SmartXClient is null in SmartXResourceManager constructor");
    }
    m_resourceFuncMap["SmartXOrganization"] = std::bind(&SmartXResourceManager::SetOrganization, this,
        std::placeholders::_1, std::placeholders::_2);
    m_resourceFuncMap["SmartXHostPool"] = std::bind(&SmartXResourceManager::SetDatacenter, this,
        std::placeholders::_1, std::placeholders::_2);
    m_resourceFuncMap["SmartXCluster"] = std::bind(&SmartXResourceManager::SetCluster, this,
        std::placeholders::_1, std::placeholders::_2);
    m_resourceFuncMap["SmartXHost"] = std::bind(&SmartXResourceManager::SetHost, this,
        std::placeholders::_1, std::placeholders::_2);
    m_resourceFuncMap["SmartXVm"] = std::bind(&SmartXResourceManager::SetVm, this,
        std::placeholders::_1, std::placeholders::_2);
    m_resourceFuncMap["SmartXDisk"] = std::bind(&SmartXResourceManager::SetDisk, this,
        std::placeholders::_1, std::placeholders::_2);
}

SmartXResourceManager::~SmartXResourceManager()
= default;

int32_t SmartXResourceManager::GetTargetResource(ResourceResultByPage& page, SmartXRequest &req)
{
    if (m_smartxClient == nullptr) {
        ERRLOG("m_smartxClient nullptr! Ip: %s", req.GetEnvAddress().c_str());
        return FAILED;
    }
    if (m_appEnv.subType.empty()) {
        ERRLOG("m_appEnv.subType is empty!");
        return FAILED;
    }
    
    if (typeMap.find(m_appEnv.subType) == typeMap.end()) {
        ERRLOG("Unknown subtype: %s", m_appEnv.subType.c_str());
        return FAILED;
    }
    std::shared_ptr<ResponseModel> response = std::make_shared<ResponseModel>();
    SmartXType parentType = typeMap.at(m_appEnv.subType);
    std::string subType;
    if (!GetResourceType(subType)) {
        ERRLOG("Get Resource type error! Type: %s", subType.c_str());
        return FAILED;
    }
    if (subType.empty()) {
        ERRLOG("Empty resource type");
        return FAILED;
    }
    if (subType == "SmartXOrganization") {
        return GetOrganization(page, req);
    } else if (subType == "SmartXHostPool") {
        return GetDatacenter(page, req);
    } else if (subType == "SmartXCluster") {
        return GetCluster(page, req);
    } else if (subType == "SmartXHost") {
        return GetHost(page, req);
    } else if (subType == "SmartXVm") {
        return GetVm(page, req);
    } else if (subType == "SmartXDisk") {
        return GetDisks(page, req);
    }
    ERRLOG("No such resource type %s", subType.c_str());
    return FAILED;
    
}

/*void SmartXResourceManager::SetStorageDetails(const StoragePool &storage, ApplicationResource &result)
{
    Json::Value storageExtendInfo;
    Json::Value storageDetails;
    Json::FastWriter jsonWriter;
    storageDetails["capacity"] = storage.m_capacity;
    storageDetails["available"] = storage.m_available;
    storageDetails["storageSanId"] = storage.m_storageSanId;
    storageDetails["storageSanName"] = storage.m_storageSanName;
    storageDetails["storageType"] = storage.m_storageType;
    storageDetails["storageResourceName"] = storage.m_storageResourceName;
    storageDetails["type"] = storage.m_type;
    storageDetails["useType"] = storage.m_useType;
    storageDetails["status"] = storage.m_status;
    std::string detail = jsonWriter.write(storageDetails);
    Utils::RemoveSpecialSymbols(detail);
    storageExtendInfo["details"] = detail;
    storageExtendInfo["status"] = storage.m_status;
    result.__set_extendInfo(jsonWriter.write(storageExtendInfo));
}*/

int32_t SmartXResourceManager::GetOrganization(ResourceResultByPage &page, SmartXRequest &req)
{
    if (m_smartxClient == nullptr) {
        ERRLOG("GetOrganization m_smartxClient nullptr!");
        return FAILED;
    }
    OrganizationInfoList storageInfo;
    int32_t start = 0;
    std::vector<ApplicationResource> resourceResults;
    int32_t pageNum = Module::ConfigReader::getInt("SmartXConfig", "RequestPageNums");
    if (pageNum <= 0) {
        ERRLOG("GetOrganization pageNum error!");
        return FAILED;
    }
    do {
        start++;
        std::shared_ptr<OrganizationResponse> response = m_smartxClient->GetOrganizationInfo(req);
        if (response == nullptr) {
            ERRLOG("GetOrganizationInfo failed.");
            return FAILED;
        }
        storageInfo = response->GetOrganizationInfo();
        page.__set_pageNo(1);
        page.__set_total(storageInfo.m_responses.size());
        page.__set_pageSize(storageInfo.m_responses.size());
        for (OrganizationInfo &storage : storageInfo.m_responses) {
            ApplicationResource result;
            result.__set_type("SmartX");
            result.__set_id(storage.m_id);
            result.__set_name(storage.m_name);
            //result.__set_parentId(m_vmId);
            //result.__set_parentName(m_vmId);
            //SetStorageDetails(storage, result);
            resourceResults.emplace_back(result);
        }
    } while (storageInfo.m_responses.size() > (start * pageNum));
    page.__set_items(resourceResults);
    return SUCCESS;
}

int32_t SmartXResourceManager::GetDatacenter(ResourceResultByPage &page, SmartXRequest &req)
{
    //DBGLOG()
    if (m_smartxClient == nullptr) {
        ERRLOG("GetDatacenter m_smartxClient nullptr!");
        return FAILED;
    }
    DatacenterDetailInfoList storageInfo;
    int32_t start = 0;
    std::vector<ApplicationResource> resourceResults;
    int32_t pageNum = Module::ConfigReader::getInt("SmartXConfig", "RequestPageNums");
    if (pageNum <= 0) {
        ERRLOG("GetDatacenter pageNum error!");
        return FAILED;
    }
    INFOLOG("do GetDatacenter start. pageNum: %d", pageNum);
    do {
        start++;
        std::shared_ptr<DatacenterResponse> response = m_smartxClient->GetDatacenterInfo(req);
        if (response == nullptr) {
            ERRLOG("GetDatacenter failed.");
            return FAILED;
        }
        storageInfo = response->GetDatacenterInfo();
        if (!response->Serial()) {
            ERRLOG("Serial SmartX DatacenterResponse fail");
            return FAILED;
        }
        page.__set_pageNo(0);
        page.__set_total(storageInfo.m_responses.size());
        page.__set_pageSize(storageInfo.m_responses.size());
        for (DatacenterDetailInfo &storage : storageInfo.m_responses) {
            ApplicationResource result;
            result.__set_type("SmartX");
            result.__set_subType("SmartXHostPool");
            result.__set_id(storage.m_id);
            result.__set_name(storage.m_name);
            result.__set_parentId(m_appEnv.id);
            result.__set_parentName(m_appEnv.name);
            Json::Value hostExtendInfo;
            Json::Value hostDetails;
            hostDetails["remark"] = "";
            Json::FastWriter jsonWriter;
            std::string detail = jsonWriter.write(hostDetails);
            Utils::RemoveSpecialSymbols(detail);
            hostExtendInfo["details"] = detail;
            hostExtendInfo["remark"] = "";
            result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
            DBGLOG("GetDatacenter id: %s, name: %s, parentId:%s, parentName:%s", storage.m_id.c_str(), storage.m_name.c_str(), m_appEnv.id.c_str(), m_appEnv.name.c_str());
            resourceResults.emplace_back(result);
        }
    } while (storageInfo.m_responses.size() > (start * pageNum));
    page.__set_items(resourceResults);
    return SUCCESS;
}

int32_t SmartXResourceManager::GetCluster(ResourceResultByPage &page, SmartXRequest &req)
{
    if (m_smartxClient == nullptr)
    {
        ERRLOG("GetCluster m_smartxClient nullptr!");
        return FAILED;
    }
    try
    {
        ClusterDetailInfoList storageInfo;
        int32_t start = 0;
        std::vector<ApplicationResource> resourceResults;
        int32_t pageNum = Module::ConfigReader::getInt("SmartXConfig", "RequestPageNums");
        if (pageNum <= 0)
        {
            ERRLOG("GetCluster pageNum error!");
            return FAILED;
        }
        do
        {
            start++;
            std::shared_ptr<ClusterResponse> response = m_smartxClient->GetClusterInfo(req);
            if (response == nullptr)
            {
                ERRLOG("GetCluster failed.");
                return FAILED;
            }
            storageInfo = response->GetClusterInfo();
            page.__set_pageNo(0);
            page.__set_total(storageInfo.m_responses.size());
            page.__set_pageSize(storageInfo.m_responses.size());
            for (ClusterDetailInfo &storage : storageInfo.m_responses)
            {
                ApplicationResource result;
                result.__set_type("SmartX");
                result.__set_subType("SmartXCluster");
                result.__set_id(storage.m_id);
                result.__set_name(storage.m_name);
                if (storage.m_datacenters.empty())
                {
                    WARNLOG("GetCluster id: %s, name: %s, datacenter is empty!", storage.m_id.c_str(), storage.m_name.c_str());
                    continue;
                }
                result.__set_parentId(storage.m_datacenters.front().m_id);
                result.__set_parentName(storage.m_datacenters.front().m_name);
                DBGLOG("GetCluster id: %s, name: %s, parentId:%s, parentName:%s",
                       storage.m_id.c_str(),
                       storage.m_name.c_str(),
                       storage.m_datacenters.front().m_id.c_str(),
                       storage.m_datacenters.front().m_name.c_str());
                Json::Value hostExtendInfo;
                Json::Value hostDetails;
                hostDetails["remark"] = "";
                Json::FastWriter jsonWriter;
                std::string detail = jsonWriter.write(hostDetails);
                Utils::RemoveSpecialSymbols(detail);
                hostExtendInfo["details"] = detail;
                hostExtendInfo["remark"] = "";
                result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
                resourceResults.emplace_back(result);
            }
        } while (storageInfo.m_responses.size() > (start * pageNum));
        page.__set_items(resourceResults);
        return SUCCESS;
    }
    catch (const std::exception &e)
    {
        ERRLOG("Exception in GetCluster: %s", e.what());
        return FAILED;
    }
    catch (...)
    {
        ERRLOG("Unknown exception in GetCluster");
        return FAILED;
    }
}

int32_t SmartXResourceManager::GetHost(ResourceResultByPage &page, SmartXRequest &req)
{
    if (m_smartxClient == nullptr) {
        ERRLOG("GetHost m_smartxClient nullptr!");
        return FAILED;
    }
    HostDetailInfoList hostInfo;
    int32_t start = 0;
    std::vector<ApplicationResource> resourceResults;
    int32_t pageNum = Module::ConfigReader::getInt("SmartXConfig", "RequestPageNums");
    if (pageNum <= 0) {
        ERRLOG("GetHost pageNum error!");
        return FAILED;
    }
    do {
        start++;
        std::shared_ptr<HostResponse> response = m_smartxClient->GetHostInfo(req);
        if (response == nullptr) {
            ERRLOG("GetHost failed.");
            return FAILED;
        }
        hostInfo = response->GetHostInfo();
        page.__set_pageNo(0);
        page.__set_total(hostInfo.m_responses.size());
        page.__set_pageSize(hostInfo.m_responses.size());
        for (HostDetailInfo &host : hostInfo.m_responses) {
            ApplicationResource result;
            result.__set_type("SmartX");
            result.__set_subType("SmartXHost");
            result.__set_id(host.m_id);
            result.__set_name(host.m_name);
            result.__set_parentId(host.m_cluster.m_id);
            result.__set_parentName(host.m_cluster.m_name);
            Json::Value hostExtendInfo;
            // extendInfo
            Json::Value hostDetails;
            hostDetails["isMaintain"] = (host.m_host_state.m_state == "MAINTENANCE_MODE") ? "1" : "0";
            hostDetails["status"] = (host.m_host_state.m_state == "IN_USE") ? "RUNNING" : "UNKNOWN";
            hostDetails["cpuArchitecture"] = host.m_compatible_cpu_models.empty() ? "" : host.m_compatible_cpu_models.front();
            hostDetails["remark"] = host.m_data_ip;
            hostDetails["ip"] = host.m_management_ip;
            Json::FastWriter jsonWriter;
            std::string detail = jsonWriter.write(hostDetails);
            Utils::RemoveSpecialSymbols(detail);
            hostExtendInfo["details"] = detail;
            hostExtendInfo["remark"] = "";
            hostExtendInfo["status"] = (host.m_host_state.m_state == "IN_USE") ? "RUNNING" : "UNKNOWN";
            result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
            DBGLOG("GetHost id: %s, name: %s, parentId:%s, parentName:%s, IP:%s", 
                    host.m_id.c_str(), 
                    host.m_name.c_str(), 
                    host.m_cluster.m_id.c_str(), 
                    host.m_cluster.m_name.c_str(),
                    host.m_management_ip.c_str());
            resourceResults.emplace_back(result);
        }
    } while (hostInfo.m_responses.size() > (start * pageNum));
    page.__set_items(resourceResults);
    return SUCCESS;
}

int32_t SmartXResourceManager::GetVm(ResourceResultByPage &page, SmartXRequest &req)
{
    if (m_smartxClient == nullptr) {
        ERRLOG("GetVm m_smartxClient nullptr!");
        return FAILED;
    }
    SmartXVMInfoList vmInfo;
    int32_t start = 0;
    std::vector<ApplicationResource> resourceResults;
    int32_t pageNum = Module::ConfigReader::getInt("SmartXConfig", "RequestPageNums");
    if (pageNum <= 0) {
        ERRLOG("GetVm pageNum error!");
        return FAILED;
    }
    do {
        start++;
        //GetVMInfoRequest inforeq;
        //inforeq.SetVmId(req.GetResourceId());
        std::shared_ptr<GetVMInfoResponse> response = m_smartxClient->GetVMInfo(req);
        if (response == nullptr) {
            ERRLOG("GetVM failed.");
            return FAILED;
        }
        vmInfo = response->GetVmInfo();
        page.__set_pageNo(0);
        page.__set_total(vmInfo.m_responses.size());
        page.__set_pageSize(vmInfo.m_responses.size());
        for (VMInfoResponseItem &vm : vmInfo.m_responses) {
            ApplicationResource result;
            result.__set_type("SmartX");
            result.__set_subType("SmartXVm");
            result.__set_id(vm.m_id);
            result.__set_name(vm.m_name);
            result.__set_parentId(vm.m_host.m_id);
            result.__set_parentName(vm.m_host.m_name);
            // extendInfo
            Json::Value hostExtendInfo;
            Json::Value hostDetails;
            
            hostDetails["status"] = vm.m_status;//(vm.m_status == "RUNNING") ? "1" : "0";   
            hostDetails["remark"] = vm.m_localId;
            hostDetails["osVersion"] = vm.m_os;
            hostDetails["osType"] = 0;
            if (vm.m_guestOsType =="LINUX") {
                hostDetails["osType"] = 1;
            } else if (vm.m_guestOsType == "WINDOWS") {
                hostDetails["osType"] = 2;
            }            
            hostDetails["ip"] = vm.m_ips;
            Json::FastWriter jsonWriter;
            std::string detail = jsonWriter.write(hostDetails);
            Utils::RemoveSpecialSymbols(detail);
            hostExtendInfo["os_type"] = vm.m_guestOsType;
            hostExtendInfo["remark"] = vm.m_nodeIp;
            hostExtendInfo["status"] = vm.m_status;//(vm.m_status == "RUNNING") ? "1" : "0";            
            hostExtendInfo["details"] = detail;
            result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
            resourceResults.emplace_back(result);
        }
    } while (vmInfo.m_responses.size() > (start * pageNum));
    page.__set_items(resourceResults);
    return SUCCESS;
}

int32_t SmartXResourceManager::GetDisks(ResourceResultByPage &page, SmartXRequest &req)
{
    //DBGLOG("*-*-*GetDisks*-*-*");
    if (m_smartxClient == nullptr) {
        ERRLOG("GetDisks m_smartxClient nullptr!");
        return FAILED;
    }
    req.SetResourceId(m_vmId);
    //DBGLOG("GetVM req: %s", req.GetBody().c_str());
    std::shared_ptr<GetVMInfoResponse> response = m_smartxClient->GetVMInfo(req);
    if (response == nullptr)
    {
        ERRLOG("GetVM failed.");
        return FAILED;
    }
    auto vmInfo = response->GetVmInfo();
    std::vector<std::string> diskIds;
    for(auto& disk : vmInfo.m_responses[0].m_vmDisks) {
        DBGLOG("*-*-*Disk id: %s", disk.m_id.c_str());
        diskIds.push_back(disk.m_id);
    }

    int32_t start = 0;
    std::vector<ApplicationResource> resourceResults;
    int32_t pageNum = Module::ConfigReader::getInt("SmartXConfig", "RequestPageNums");
    if (pageNum <= 0) {
        ERRLOG("GetVm pageNum error!");
        return FAILED;
    }
    int32_t szpage = 0;
    do {
        start++;
        try
        {
            for (int i = 0; i < diskIds.size(); i++)
            {
                GetVMDiskInfoRequest inforeq(req);
                inforeq.SetVmDiskId(diskIds[i]);
                inforeq.BuildBody();
                //DBGLOG("*-*-*GetDisk req: %s", inforeq.GetBody().c_str());
                std::shared_ptr<GetVMDiskInfoResponse> response = m_smartxClient->GetVMDiskInfo(inforeq);
                if (response == nullptr)
                {
                    ERRLOG("GetDisk[%d] failed.", i);
                    continue;
                }
                auto diskInfo = response->GetInfo().m_responses.front();
                if (diskInfo.m_type != "DISK")
                {
                    //DBGLOG("*-*-*GetDisk[%d] type [%s], skip.", i, diskInfo.m_type.c_str());
                    continue;
                }
                // GetVolumeInfo
                szpage++;
                SmartXRequest volReq(req);
                volReq.SetResourceId(diskInfo.m_vmVolume.m_id);
                std::shared_ptr<GetVMVolumeInfoResponse> responsev = m_smartxClient->GetVMVolumeInfo(volReq);
                if (responsev == nullptr)
                {
                    ERRLOG("GetVolume[%d] failed.", i);
                    return FAILED;
                }
                //DBGLOG("*-*-*GetVolume succeeed.");
                const auto &volInfoList = responsev->GetInfo();
                if (volInfoList.m_responses.empty())
                {
                    ERRLOG("Volume info list is empty");
                    return FAILED;
                }
                const auto &volInfo = volInfoList.m_responses.front();
                ApplicationResource result;
                result.__set_type("SmartX");
                result.__set_subType("SmartXDisk");
                result.__set_id(volInfo.m_id);
                result.__set_name(volInfo.m_name);
                result.__set_parentId(diskInfo.m_vm.m_id); // 父级设为vm，跳过disk
                result.__set_parentName(diskInfo.m_vm.m_name);
                DBGLOG("*-*-*Volume id: %s, name: %s, parentId:%s, parentName:%s",
                       volInfo.m_id.c_str(),
                       volInfo.m_name.c_str(),
                       diskInfo.m_vm.m_id.c_str(),
                       diskInfo.m_vm.m_name.c_str());
                //--------TODO: 填写磁盘信息----------------
                Json::Value hostExtendInfo;
                Json::Value hostDetails;
                hostDetails["name"] = volInfo.m_name;
                hostDetails["bootOrder"] = std::to_string(diskInfo.m_boot);
                hostDetails["status"] = volInfo.m_mounting ? "1" : "0";
                hostDetails["size"] = volInfo.m_used_size;
                hostDetails["bus"] = diskInfo.m_bus;
                hostDetails["storage"] = volInfo.m_local_id;
                hostExtendInfo["storageId"] = volInfo.m_lun.m_id;
                hostDetails["preallocation"] = std::to_string(volInfo.m_size);
                hostDetails["sourceFile"] = volInfo.m_path;
                std::string strDiskInfo;
                if (!Module::JsonHelper::StructToJsonString(diskInfo, strDiskInfo)) {
                    WARNLOG("Convert DiskInfo to json string failed, DiskID:[%s]", diskInfo.m_id.c_str());
                }
                hostDetails["metadata"] = strDiskInfo;
                Json::FastWriter jsonWriter;
                std::string detail = jsonWriter.write(hostDetails);
                Utils::RemoveSpecialSymbols(detail);
                hostExtendInfo["details"] = detail;
                hostExtendInfo["bus"] = diskInfo.m_bus;
                hostExtendInfo["status"] = volInfo.m_mounting ? "1" : "0";
                hostExtendInfo["metadata"] = strDiskInfo;
                std::string ext = jsonWriter.write(hostExtendInfo);
                result.__set_extendInfo(ext);
                DBGLOG("*-*-*GetDisk result:[%s]", ext.c_str());
                resourceResults.emplace_back(std::move(result));
            }
        }
        catch (const std::exception &e)
        {
            ERRLOG("Exception occurred during GetDisks: %s", e.what());
            return FAILED;
        }
    } while (szpage > (start * pageNum));
    page.__set_pageNo(1);
    page.__set_total(szpage);
    page.__set_pageSize(szpage);
    page.__set_items(std::move(resourceResults));
    return SUCCESS;
}

/*int32_t SmartXResourceManager::GetPortGroup(ResourceResultByPage &page, SmartXRequest &req)
{
    if (m_smartxClient == nullptr) {
        ERRLOG("Get PortGroup m_smartxClient nullptr!");
        return FAILED;
    }
    std::shared_ptr<PortGroupResponse> response = m_smartxClient->GetPortGroupInfo(req, m_vmId);
    if (response == nullptr) {
        ERRLOG("Get PortGroup Info failed.");
        return FAILED;
    }
    std::vector<PortGroup> portGroupInfo = response->GetPortGroupInfo();
    page.__set_pageNo(0);
    page.__set_total(portGroupInfo.size());
    page.__set_pageSize(0);
    std::vector<ApplicationResource> resourceResults;
    Json::FastWriter jsonWriter;
    for (PortGroup &portGroup : portGroupInfo) {
        ApplicationResource result;
        result.__set_type("SmartX");
        result.__set_id(portGroup.m_id);
        result.__set_name(portGroup.m_name);
        result.__set_parentId(portGroup.m_dvswitchId);
        result.__set_parentName(portGroup.m_dvswitchName);
        Json::Value portGroupExtendInfo;
        Json::Value portGroupDetails;
        portGroupDetails["vlanId"] = portGroup.m_vlanId;
        portGroupDetails["dvswitchId"] = portGroup.m_dvswitchId;
        portGroupDetails["dvswitchName"] = portGroup.m_dvswitchName;
        portGroupDetails["networkStrategy"] = portGroup.m_networkStrategy;
        portGroupDetails["portNum"] = portGroup.m_portNum;
        portGroupDetails["distributedFlag"] = portGroup.m_distributedFlag;
        std::string detail = jsonWriter.write(portGroupDetails);
        Utils::RemoveSpecialSymbols(detail);
        portGroupExtendInfo["details"] = detail;
        result.__set_extendInfo(jsonWriter.write(portGroupExtendInfo));
        resourceResults.emplace_back(result);
    }
    page.__set_items(resourceResults);
    return SUCCESS;
}*/

/*int32_t SmartXResourceManager::GetVMTags(ResourceResultByPage &page, SmartXRequest &req)
{
    DBGLOG("Enter.");
    if (m_smartxClient == nullptr) {
        ERRLOG("Get VMTags m_smartxClient nullptr!");
        return FAILED;
    }
    std::shared_ptr<AssociateResponse> response = m_smartxClient->PostVMTagsInfo(req, m_condition);
    if (response == nullptr) {
        ERRLOG("Get VMTags Info failed.");
        return FAILED;
    }
    TagsInfo tagsInfo = response->GetTagsInfo();
    page.__set_pageNo(tagsInfo.m_pages);
    page.__set_total(tagsInfo.m_total);
    page.__set_pageSize(tagsInfo.m_size);
    std::vector<ApplicationResource> resourceResults;
    for (const ResourceRecord &record : tagsInfo.m_records) {
        ApplicationResource result;
        result.__set_type("SmartX");
        result.__set_id(record.m_resourceId);
        result.__set_name(record.m_resourceName);
        result.__set_parentId(m_appEnv.id);
        result.__set_parentName(m_appEnv.name);
        Json::Value tagsExtendInfo;
        Json::Value tagsJson;
        Module::JsonHelper::TypeToJsonValue(record.m_tags, tagsJson);
        Json::FastWriter jsonWriter;
        tagsExtendInfo["tags"] = jsonWriter.write(tagsJson);
        result.__set_extendInfo(jsonWriter.write(tagsExtendInfo));
        resourceResults.emplace_back(result);
    }
    page.__set_items(resourceResults);
    return SUCCESS;
}*/

bool SmartXResourceManager::GetResourceType(std::string &subType)
{
    if (m_condition.conditions.empty()) {
        ERRLOG("Empty conditions string");
        return false;
    }

    Json::Value conditionJson;
    if (!Module::JsonHelper::JsonStringToJsonValue(m_condition.conditions, conditionJson)) {
        ERRLOG("JsonStringToJsonValue error, str: %s", m_condition.conditions.c_str());
        return false;
    }
    if (conditionJson.isMember("resourceType") &&
        urlMap.find(conditionJson["resourceType"].asString()) != urlMap.end()) {
        subType = conditionJson["resourceType"].asString();
        if (conditionJson.isMember("uuid")) {
            m_vmId = conditionJson["uuid"].asString();
        }
        return true;
    } else {
        ERRLOG("Resource type not found! Type: %s", subType.c_str());
        return false;
    }    
}


int32_t SmartXResourceManager::SetResourceUrl(SmartXRequest &req, const std::string &subType)
{
    if (urlMap.find(subType) == urlMap.end()) {
        ERRLOG("Type not find! Str: %s", subType.c_str());
        return FAILED;
    }
    req.SetResourceId(m_vmId);
    if (subType == "SmartXDisk") {
        req.url = req.url + "/v2/api/get-vm-disks";
    } else {
        req.url = req.url + "/v2/api/get-" + urlMap[subType];
    }
    if (subType == "SmartXVm") {
        req.url = m_vmId.empty() ? req.url : req.url + "/" + m_vmId;
        Json::Value extendJson;
        if (!Module::JsonHelper::JsonStringToJsonValue(m_appEnv.extendInfo, extendJson)) {
            ERRLOG("SetResourceUrl JsonStringToJsonValue error, str: %s", m_appEnv.extendInfo.c_str());
            return false;
        }
        std::string domain = extendJson.isMember("nameLike") ? extendJson["nameLike"].asString() : "";
        req.SetDomain(domain);
    }
    INFOLOG("Get Type url: %s", req.url.c_str());
    return SUCCESS;
}

int32_t SmartXResourceManager::ParseResponse(ResourceResultByPage &page, std::shared_ptr<ResponseModel> response,
    const std::string &subType)
{
    Json::Value jsonValue;
    std::vector<ApplicationResource> resourceResults;
    if (!Module::JsonHelper::JsonStringToJsonValue(response->GetBody(), jsonValue)) {
        ERRLOG("JsonStringToJsonValue response Body error.");
        return FAILED;
    }
    Json::Value conditionJson;
    if (!Module::JsonHelper::JsonStringToJsonValue(m_condition.conditions, conditionJson)) {
        ERRLOG("JsonStringToJsonValue error, str: %s", m_condition.conditions.c_str());
        return FAILED;
    }
    ParseJsonValue(jsonValue, conditionJson, resourceResults, subType);
    page.__set_items(resourceResults);
    if (jsonValue.isMember("start") && jsonValue.isMember("total") && jsonValue.isMember("size")) {
        page.__set_pageNo(jsonValue["start"].asInt());
        page.__set_total(jsonValue["total"].asInt());
        page.__set_pageSize(jsonValue["size"].asInt());
    }
    return SUCCESS;
}

void SmartXResourceManager::ParseJsonValue(const Json::Value &jsonValue, const Json::Value &conditionJson,
    std::vector<ApplicationResource> &resourceResults, const std::string &subType)
{
    if (jsonValue.isMember("data") && jsonValue["data"].isArray()) {
        for (auto &items : jsonValue["data"]) {
            if (!items.isObject()) {
                ERRLOG("Get data item error, item str: %s", WIPE_SENSITIVE(items.toStyledString()).c_str());
            }
            if (conditionJson.isMember("isTree") && (conditionJson["isTree"].asString() == "1") && items.isMember(
                "clusterId") && (!items["clusterId"].asString().empty())) {
                continue;
            }
            ApplicationResource result;
            if (SetResourceResult(result, items, subType) != SUCCESS) {
                ERRLOG("Set resource result error, item str: %s",
                    WIPE_SENSITIVE(items.toStyledString()).c_str());
            } else {
                resourceResults.emplace_back(result);
            }
        }
    } else if (subType == "SmartXDisk" && jsonValue.isMember("diskDevices") && jsonValue["diskDevices"].isArray()) {
        for (auto &items : jsonValue["diskDevices"]) {
            if (!items.isObject()) {
                ERRLOG("Get data item error, item str: %s",
                    WIPE_SENSITIVE(items.toStyledString()).c_str());
            }
            ApplicationResource result;
            if (SetResourceResult(result, items, subType) != SUCCESS) {
                ERRLOG("Set resource result error, item str: %s",
                    WIPE_SENSITIVE(items.toStyledString()).c_str());
            } else {
                resourceResults.emplace_back(result);
            }
        }
    } else if (subType == "SmartXVm" && !m_vmId.empty()) {
        ApplicationResource result;
        SetUuidVm(result, jsonValue);
        resourceResults.emplace_back(result);
        return;
    }
}

int32_t SmartXResourceManager::SetResourceResult(ApplicationResource &result, const Json::Value &items,
    const std::string &subType)
{
    result.__set_type("SmartX");
    if (m_resourceFuncMap.find(subType) == m_resourceFuncMap.end()) {
        ERRLOG("Subtype not find! Str: %s", subType.c_str());
        return FAILED;
    }
    auto func = m_resourceFuncMap[subType];
    if (func(result, items) != SUCCESS) {
        ERRLOG("Set resource failed! subType: %s, Items: %s",
            subType.c_str(), WIPE_SENSITIVE(items.toStyledString()).c_str());
        return FAILED;
    }
    return SUCCESS;
}

int32_t SmartXResourceManager::SetOrganization(ApplicationResource &result, const Json::Value &items)
{
    result.__set_subType("SmartXOrganization");
    INFOLOG("Set resource Items: %s, %s", items["name"].asString().c_str(), items["id"].asString().c_str());
    if (items.isMember("name") && items.isMember("id") && items.isMember("remark")) {
        INFOLOG("Set resource Items: %s, %s", items["name"].asString().c_str(), items["id"].asString().c_str());
        result.__set_name(items["name"].asString());
        result.__set_id(items["id"].asString());
        result.__set_parentId(m_appEnv.id);
        result.__set_parentName(m_appEnv.name);
        Json::Value hostExtendInfo;
        Json::Value hostDetails;
        hostDetails["remark"] = items["remark"].asString();
        Json::FastWriter jsonWriter;
        std::string detail = jsonWriter.write(hostDetails);
        Utils::RemoveSpecialSymbols(detail);
        hostExtendInfo["details"] = detail;
        hostExtendInfo["remark"] = items["remark"].asString();
        result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
        return SUCCESS;
    }
    return FAILED;
}

int32_t SmartXResourceManager::SetDatacenter(ApplicationResource &result, const Json::Value &items)
{
    result.__set_subType("SmartXHostPool");
    INFOLOG("Set resource Items: %s, %s", items["name"].asString().c_str(), items["id"].asString().c_str());
    if (items.isMember("name") && items.isMember("id") && items.isMember("remark")) {
        INFOLOG("Set resource Items: %s, %s", items["name"].asString().c_str(), items["id"].asString().c_str());
        result.__set_name(items["name"].asString());
        result.__set_id(items["id"].asString());
        result.__set_parentId(m_appEnv.id);
        result.__set_parentName(m_appEnv.name);
        Json::Value hostExtendInfo;
        Json::Value hostDetails;
        hostDetails["remark"] = items["remark"].asString();
        Json::FastWriter jsonWriter;
        std::string detail = jsonWriter.write(hostDetails);
        Utils::RemoveSpecialSymbols(detail);
        hostExtendInfo["details"] = detail;
        hostExtendInfo["remark"] = items["remark"].asString();
        result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
        return SUCCESS;
    }
    return FAILED;
}

int32_t SmartXResourceManager::SetHost(ApplicationResource &result, const Json::Value &items)
{
    result.__set_subType("SmartXHost");
    if (items.isMember("name") && items.isMember("id")) {
        result.__set_name(items["name"].asString());
        result.__set_id(items["id"].asString());
    }
    if (items.isMember("isMaintain") && items.isMember("isConnected") && items.isMember("cpuArchitecture")
        && items.isMember("remark") && items.isMember("ip")) {
        Json::Value hostExtendInfo;
        Json::Value hostDetails;
        hostDetails["isMaintain"] = items["isMaintain"].asBool() ? "1" : "0";
        hostDetails["status"] = items["isConnected"].asBool() ? "1" : "0";
        hostDetails["cpuArchitecture"] = items["cpuArchitecture"];
        hostDetails["remark"] = items["remark"].asString();
        hostDetails["ip"] = items["ip"].asString();
        Json::FastWriter jsonWriter;
        std::string detail = jsonWriter.write(hostDetails);
        Utils::RemoveSpecialSymbols(detail);
        hostExtendInfo["details"] = detail;
        hostExtendInfo["remark"] = items["remark"].asString();
        hostExtendInfo["status"] = items["isConnected"].asBool() ? "1" : "0";
        result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
    }
    if (items.isMember("clusterName") && items.isMember("clusterId") && !items["clusterId"].empty()) {
        result.__set_parentId(items["clusterId"].asString());
        result.__set_parentName(items["clusterName"].asString());
        return SUCCESS;
    }
    if (items.isMember("poolName") && items.isMember("poolId")) {
        result.__set_parentId(items["poolId"].asString());
        result.__set_parentName(items["poolName"].asString());
        return SUCCESS;
    }
    return FAILED;
}

int32_t SmartXResourceManager::SetCluster(ApplicationResource &result, const Json::Value &items)
{
    result.__set_subType("SmartXCluster");
    if (items.isMember("name") && items.isMember("id")) {
        result.__set_name(items["name"].asString());
        result.__set_id(items["id"].asString());
    }
    if (items.isMember("poolName") && items.isMember("poolId") && items.isMember("remark")) {
        result.__set_parentId(items["poolId"].asString());
        result.__set_parentName(items["poolName"].asString());
        Json::Value hostExtendInfo;
        Json::Value hostDetails;
        hostDetails["remark"] = items["remark"].asString();
        Json::FastWriter jsonWriter;
        std::string detail = jsonWriter.write(hostDetails);
        Utils::RemoveSpecialSymbols(detail);
        hostExtendInfo["details"] = detail;
        hostExtendInfo["remark"] = items["remark"].asString();
        result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
        return SUCCESS;
    }
    return FAILED;
}

int32_t SmartXResourceManager::SetVm(ApplicationResource &result, const Json::Value &items)
{
    result.__set_subType("SmartXVm");
    if (items.isMember("name") && items.isMember("id")) {
        result.__set_name(items["name"].asString());
        result.__set_id(items["id"].asString());
    }
    if (items.isMember("status") && items.isMember("remark") && items.isMember("osType")
        && items.isMember("osVersion") && items.isMember("bridgeInterfaces")) {
        Json::Value hostExtendInfo;
        Json::Value hostDetails;
        if (items["remark"].asString() == MGM_NODE_REMARK) {
            WARNLOG("Find MGM node %s, skip!", items["name"].asString().c_str());
            return FAILED;
        }
        hostDetails["status"] = items["status"].asString();
        hostDetails["remark"] = items["remark"].asString();
        hostDetails["osVersion"] = items["osVersion"].asString();
        hostDetails["osType"] = items["osType"].asInt();
        std::string ip = "";
        for (const auto &inter : items["bridgeInterfaces"]) {
            if (inter.isMember("ip") && !inter["ip"].asString().empty()) {
                ip = ip + inter["ip"].asString() + ",";
            }
        }
        if (!ip.empty()) {
            ip.pop_back();
        }
        hostDetails["ip"] = ip;
        Json::FastWriter jsonWriter;
        std::string detail = jsonWriter.write(hostDetails);
        Utils::RemoveSpecialSymbols(detail);
        hostExtendInfo["os_type"] = "other";
        hostExtendInfo["remark"] = items["remark"].asString();
        hostExtendInfo["status"] = items["status"].asString();
        if (osTypeMap.count(items["osType"].asInt()) != 0) {
            hostExtendInfo["os_type"] = osTypeMap[items["osType"].asInt()];
        }
        hostExtendInfo["details"] = detail;
        result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
    }
    if (items.isMember("hostName") && items.isMember("hostId")) {
        result.__set_parentId(items["hostId"].asString());
        result.__set_parentName(items["hostName"].asString());
        return SUCCESS;
    }
    return FAILED;
}

int32_t SmartXResourceManager::SetUuidVm(ApplicationResource &result, const Json::Value &items)
{
    result.__set_subType("SmartXVm");
    if (items.isMember("name") && items.isMember("id")) {
        result.__set_name(items["name"].asString());
        result.__set_id(items["id"].asString());
    }
    if (items.isMember("status") && items.isMember("remark") && items.isMember("osType")
        && items.isMember("osVersion") && items.isMember("bootType")) {
        Json::Value hostExtendInfo;
        Json::Value hostDetails;
        hostDetails["status"] = items["status"].asString();
        hostDetails["remark"] = items["remark"].asString();
        hostDetails["osVersion"] = items["osVersion"].asString();
        hostDetails["osType"] = items["osType"].asInt();
        hostDetails["bootType"] = std::to_string(items["bootType"].asInt());
        Json::FastWriter jsonWriter;
        std::string detail = jsonWriter.write(hostDetails);
        Utils::RemoveSpecialSymbols(detail);
        hostExtendInfo["os_type"] = "other";
        hostExtendInfo["remark"] = items["remark"].asString();
        hostExtendInfo["status"] = items["status"].asString();
        if (osTypeMap.count(items["osType"].asInt()) != 0) {
            hostExtendInfo["os_type"] = osTypeMap[items["osType"].asInt()];
        }
        hostExtendInfo["details"] = detail;
        result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
    }
    if (items.isMember("hostName") && items.isMember("hostId")) {
        result.__set_parentId(items["hostId"].asString());
        result.__set_parentName(items["hostName"].asString());
        return SUCCESS;
    }
    return SUCCESS;
}
int32_t SmartXResourceManager::SetDisk(ApplicationResource &result, const Json::Value &items)
{
    result.__set_subType("SmartXDisk");
    result.__set_parentId(m_appEnv.id);
    result.__set_parentName(m_appEnv.name);
    if (items.isMember("volId") && items.isMember("dev")) {
        result.__set_name(items["dev"].asString());
        result.__set_id(items["volId"].asString());
    }
    if (!items["status"]) {
        ERRLOG("Disk status failed! Status: %s", items["status"].asString().c_str());
        return FAILED;
    }
    if (items.isMember("bootOrder") && items.isMember("capacity") && items.isMember("storagePoolId")
        && items.isMember("bus") && items.isMember("storagePoolName") && items.isMember("dev"),
        items.isMember("sourceFile") && items.isMember("preallocation")) {
        std::vector<std::string> sourceFileSpliteStrs;
        (void)boost::split(sourceFileSpliteStrs, items["sourceFile"].asString(),
            boost::is_any_of("/"));
        if (sourceFileSpliteStrs.back().empty()) {
            WARNLOG("Get empty sourceFileSpliteStrs sourcefile: %s",
                items["sourceFile"].asString());
            return FAILED;
        }
        Json::Value hostExtendInfo;
        Json::Value hostDetails;
        hostDetails["name"] = sourceFileSpliteStrs.back();
        hostDetails["bootOrder"] = items["bootOrder"].asString();
        hostDetails["status"] = items["status"].asBool() ? "1" : "0";
        hostDetails["size"] = items["capacity"];
        hostDetails["storageId"] = items["storagePoolId"].asString();
        hostDetails["storage"] = items["storagePoolName"].asString();
        hostDetails["bus"] = items["bus"].asString();
        hostDetails["dev"] = items["dev"].asString();
        hostDetails["preallocation"] = items["preallocation"].asString();
        hostDetails["sourceFile"] = items["sourceFile"].asString();
        Json::FastWriter jsonWriter;
        std::string detail = jsonWriter.write(hostDetails);
        Utils::RemoveSpecialSymbols(detail);
        hostExtendInfo["details"] = detail;
        hostExtendInfo["bus"] = items["bus"].asString();
        hostExtendInfo["storage"] = items["storagePoolName"].asString();
        hostExtendInfo["storageId"] = items["storagePoolId"].asString();
        hostExtendInfo["status"] = items["status"].asBool() ? "1" : "0";
        result.__set_extendInfo(jsonWriter.write(hostExtendInfo));
        return SUCCESS;
    }
    return FAILED;
}
}