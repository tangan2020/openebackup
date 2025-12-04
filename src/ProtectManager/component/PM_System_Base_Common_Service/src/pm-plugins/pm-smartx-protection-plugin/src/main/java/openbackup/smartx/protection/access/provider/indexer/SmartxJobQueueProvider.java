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
package openbackup.smartx.protection.access.provider.indexer;

import com.alibaba.fastjson.JSON;
import com.alibaba.fastjson.serializer.SerializerFeature;
import com.huawei.oceanprotect.job.sdk.JobQueueProvider;
import lombok.extern.slf4j.Slf4j;
import openbackup.data.protection.access.provider.sdk.resource.ProtectedObject;
import openbackup.data.protection.access.provider.sdk.resource.ProtectedResource;
import openbackup.data.protection.access.provider.sdk.resource.ResourceService;
import openbackup.data.protection.access.provider.sdk.resourcegroup.resp.ResourceGroupDetailVo;
import openbackup.data.protection.access.provider.sdk.resourcegroup.resp.ResourceGroupProtectedObjectVo;
import openbackup.data.protection.access.provider.sdk.resourcegroup.service.ResourceGroupService;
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

import java.util.*;
import java.util.concurrent.atomic.AtomicBoolean;


/**
 * smartx自定义任务排队规则
 *
 */
@Slf4j
@Component
public class SmartxJobQueueProvider implements JobQueueProvider {
    private static final Set<String> ALLOWED_JOB_TYPE = ImmutableSet.of(JobTypeEnum.BACKUP.getValue());
    @Autowired
    private ResourceService resourceService;
    @Autowired
    private ResourceGroupService resourceGroupService;
    @Override
    public boolean applicable(Job job) {
        return ResourceSubTypeEnum.SMARTX_VM.getType().equals(job.getSourceSubType()) && ALLOWED_JOB_TYPE.contains(
            job.getType());
    }
    @Override
    public List<JobSchedulePolicy> getCustomizedSchedulePolicy(Job job) {

        log.info("smartx customize schedulePolicy");
        JSONObject payload = Optional.ofNullable(job.message().getPayload()).orElse(new JSONObject());
        log.info("payload....{}", JSON.toJSONString(payload));

        JobSchedulePolicy jobSchedulePolicy = new JobSchedulePolicy();
        jobSchedulePolicy.setStrictScope(false);
        jobSchedulePolicy.setJobType(job.getType());

        fillMaxConcurrentJobNumber(job,jobSchedulePolicy);
        log.info("jobSchedulePolicy:{}",JSON.toJSONString(jobSchedulePolicy));
        return Collections.singletonList(jobSchedulePolicy);

    }

    /***
     *  虚拟机是否属于虚拟机组
     *  虚拟机组是否处于保护状态
     *
     *  然后查询判断host 或集群， 根据资源的parentId。
     *
     *   父的slaId和资源的slaId 是否一致。 简化为 父资源是否有sla，因为会继承。
     *
     *   否则就返回一个空。符合的就走当前的逻辑。
     *
     *   目前是全局的。
     *  。

     */
    private void  fillMaxConcurrentJobNumber(Job job,JobSchedulePolicy jobSchedulePolicy) {
        if (JobTypeEnum.BACKUP.getValue().equals(job.getType())) {
            String resourceId = job.getSourceId();
            ProtectedResource resource = resourceService.getBasicResourceById(resourceId)
                .orElseThrow(() -> new LegoCheckedException(CommonErrorCode.OBJ_NOT_EXIST,
                    "Protected Resource is not exists. uuid: " + resourceId));
            ProtectedObject protectedObject=resource.getProtectedObject();

            AtomicBoolean hasGroupSlaId = new AtomicBoolean(false);
            Optional.ofNullable(resource.getResourceGroupId())
                    .map(resourceGroupService::queryResourceGroupDetail)
                    .map(ResourceGroupDetailVo::getProtectedObject)
                    .map(ResourceGroupProtectedObjectVo::getSlaId)
                    .ifPresent(slaId -> {
                        hasGroupSlaId.set(Boolean.TRUE);
                        log.info("current vm has group slaId:{}",slaId);
                    });
            if(Objects.nonNull(resource.getResourceGroupId())&&!hasGroupSlaId.get()){
                //虚拟机属于资源组，且已经继承了 组里的sla
                return ;
            }
            Map<String, Object> stringObjectMap= Optional.ofNullable(protectedObject.getExtParameters()).orElse(new HashMap<>());
            log.info("stringObjectMap with nulls: {}", JSON.toJSONString(stringObjectMap, SerializerFeature.WriteMapNullValue));
            String concurrentRequests = Optional.ofNullable(stringObjectMap.get("concurrent_requests"))
                    .map(Object::toString)
                    .orElse("8");

            String concurrentRequestsUuid = Optional.ofNullable(stringObjectMap.get("concurrent_requests_uuid"))
                    .map(Object::toString)
                    .orElse("000000");
            fillJobPayLoad(job,concurrentRequestsUuid,concurrentRequests,jobSchedulePolicy);
            log.info("fillJobPayLoad,concurrentRequests:{},concurrentRequestsUuid:{}",concurrentRequests,concurrentRequestsUuid);


            JSONArray jsonArray = new JSONArray();
            jsonArray.add(concurrentRequestsUuid);
            jobSchedulePolicy.setScope(jsonArray);
            jobSchedulePolicy.setStrictScope(false);
        }
    }


    private void fillJobPayLoad(Job job,String concurrentRequestsUuid,String concurrentRequests,JobSchedulePolicy jobSchedulePolicy){
        JobMessage jobMessage=Optional.ofNullable(JSONObject.toBean(job.getMessage(),JobMessage.class)).orElse(new JobMessage());
        JSONObject payload=Optional.ofNullable(jobMessage.getPayload()).orElse(new JSONObject());
        payload.put(concurrentRequestsUuid,concurrentRequests);
        jobMessage.setPayload(payload);
        job.setMessage(JSONObject.writeValueAsString(jobMessage));

        // 设置最大并发数，取负数，
        // 设置为全局的最大任务数，正数是单控的限制
        jobSchedulePolicy.setScopeJobLimit(-Math.abs(Integer.valueOf(concurrentRequests)));
    }
}
