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
package openbackup.hci.protection.access.provider.indexer;

import com.alibaba.fastjson.JSON;
import com.huawei.oceanprotect.job.sdk.JobQueueProvider;
import lombok.extern.slf4j.Slf4j;
import openbackup.data.protection.access.provider.sdk.resource.ProtectedResource;
import openbackup.data.protection.access.provider.sdk.resource.ResourceService;
import openbackup.hci.protection.access.constant.HciConstant;
import openbackup.system.base.common.constants.CommonErrorCode;
import openbackup.system.base.common.exception.LegoCheckedException;
import openbackup.system.base.common.model.job.Job;
import openbackup.system.base.common.utils.JSONArray;
import openbackup.system.base.common.utils.JSONObject;
import openbackup.system.base.sdk.job.model.JobTypeEnum;
import openbackup.system.base.sdk.job.model.request.JobMessage;
import openbackup.system.base.sdk.job.model.request.JobSchedulePolicy;
import openbackup.system.base.sdk.resource.model.ResourceSubTypeEnum;
import org.apache.curator.shaded.com.google.common.collect.ImmutableSet;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Component;

import java.util.Collections;
import java.util.List;
import java.util.Optional;
import java.util.Set;

import static openbackup.hci.protection.access.constant.HciConstant.CONCURRENT_REQUEST_MAX;
import static openbackup.hci.protection.access.constant.HciConstant.MAX_CONCURRENT_JOB_NUMBER;

/**
 * ndmp自定义任务排队规则
 *
 */
@Slf4j
@Component
public class HciJobQueueProvider implements JobQueueProvider {
    private static final String HCI_JOB_TYPE = "hci_queue_job_type";

    private static final String HCI_STORAGE_EQUIPMENT_ID = "hci_storage_equipment_id";

    private static final int DEFAULT_MAX_CONCURRENT_JOB_NUMBER = 8;

    private static final Set<String> ALLOWED_JOB_TYPE = ImmutableSet.of(JobTypeEnum.BACKUP.getValue(),
        JobTypeEnum.RESTORE.getValue());

    @Autowired
    private ResourceService resourceService;

    @Override
    public boolean applicable(Job job) {
        return ResourceSubTypeEnum.HCI_VM.getType().equals(job.getSourceSubType()) && ALLOWED_JOB_TYPE.contains(
            job.getType());
    }

    @Override
    public List<JobSchedulePolicy> getCustomizedSchedulePolicy(Job job) {
        log.info("hci customize schedulePolicy");
        JSONObject payload = Optional.ofNullable(job.message().getPayload()).orElse(new JSONObject());
        log.info("payload....{}", JSON.toJSONString(payload));
        return null;

    }

    private String getEnvId(Job job, JSONObject payload) {
        if (JobTypeEnum.BACKUP.getValue().equals(job.getType())) {
            String resourceId = job.getSourceId();
            ProtectedResource resource = resourceService.getBasicResourceById(resourceId)
                .orElseThrow(() -> new LegoCheckedException(CommonErrorCode.OBJ_NOT_EXIST,
                    "Protected Resource is not exists. uuid: " + resourceId));
            return resource.getRootUuid();
        } else {
            return payload.getJSONObject(HciConstant.TARGET_ENV).getString(HciConstant.UUID);
        }
    }

    private int getMaxConcurrentJobNumber(String resourceId) {
        // 任务并发数默认为8
        int maxConcurrentJobNumber = DEFAULT_MAX_CONCURRENT_JOB_NUMBER;
        Optional<ProtectedResource> resource = resourceService.getBasicResourceById(resourceId);
        if (resource.isPresent()) {
            maxConcurrentJobNumber = Integer.parseInt(resource.get()
                .getExtendInfo()
                .getOrDefault(HciConstant.MAX_CONCURRENT_JOB_NUMBER,
                    String.valueOf(DEFAULT_MAX_CONCURRENT_JOB_NUMBER)));
        }
        log.info("hci storage equipment is present: {}, id: {}, maxConcurrentJobNumber: {}", resource.isPresent(), resourceId, maxConcurrentJobNumber);
        return maxConcurrentJobNumber;
    }
    private Optional<JobSchedulePolicy> createJobSchedulePolicy(Job job,String concurrentRequestsUuidString) {
        JobMessage jobMessage = Optional.ofNullable(JSONObject.toBean(job.getMessage(), JobMessage.class))
                .orElse(new JobMessage());
        JSONObject payload = Optional.ofNullable(jobMessage.getPayload()).orElse(new JSONObject());
        payload.put(HCI_JOB_TYPE, job.getType());
        String environmentId = getEnvId(job, payload);
        payload.put(HCI_STORAGE_EQUIPMENT_ID, environmentId);

        int concurrentRequests=getMaxConcurrentJobNumber(getEnvId(job, payload));

        if(concurrentRequests<1 ||Math.abs(concurrentRequests)>CONCURRENT_REQUEST_MAX){
            log.warn("Job:{} concurrentRequests error.",job.getJobId());
        }
        JobSchedulePolicy jobSchedulePolicy=new JobSchedulePolicy();
        jobSchedulePolicy.setJobType(JobTypeEnum.BACKUP.getValue());

        jobSchedulePolicy.setScopeJobLimit(-MAX_CONCURRENT_JOB_NUMBER.charAt(concurrentRequests));
        JSONArray jsonArray=new JSONArray();
        jsonArray.add(concurrentRequestsUuidString);
        jobSchedulePolicy.setScope(jsonArray);
        jobSchedulePolicy.setStrictScope(false);
        log.info("job:{},get hci customized schedule policy,type:{},concurrent_requests:{}",job.getJobId(),job.getType(),concurrentRequests);
        return Optional.ofNullable(jobSchedulePolicy);
    }
    private void fillJobPayLoad(Job job,String uuid,String concurrentRequestsUuidString){
        JobMessage jobMessage=Optional.ofNullable(JSONObject.toBean(job.getMessage(),JobMessage.class)).orElse(new JobMessage());

        JSONObject payload=Optional.ofNullable(jobMessage.getPayload()).orElse(new JSONObject());
        payload.put(concurrentRequestsUuidString,uuid);
        jobMessage.setPayload(payload);
        job.setMessage(JSONObject.writeValueAsString(jobMessage));
    }
}
