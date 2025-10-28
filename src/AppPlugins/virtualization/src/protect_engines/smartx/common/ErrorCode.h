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
#ifndef SMARTX_ERRORCODE_H
#define SMARTX_ERRORCODE_H

namespace SmartXPlugin {

namespace SmartXErrorCode {

/* smartx restore label */
const std::string SMARTX_RESTORE_PRECHECK_LABEL = "virtual_plugin_smartx_restore_precheck_label";
const std::string SMARTX_VMNAME_CHECK_LABEL = "virtual_plugin_smartx_vmname_check_label";
const std::string SMARTX_VMNAME_NOTUNIQUE_LABEL = "virtual_plugin_smartx_vmname_notunique_label";
const std::string SMARTX_ARCH_CHECK_LABEL = "virtual_plugin_smartx_arch_check_label";
const std::string SMARTX_ARCH_CHECK_FAILED_LABEL = "virtual_plugin_smartx_arch_check_failed_label";
const std::string SMARTX_STORAGEPOOL_CHECK_LABEL = "virtual_plugin_smartx_storagepool_check_label";
const std::string SMARTX_STORAGEPOOL_NOTAVAILABLE_LABEL = "virtual_plugin_smartx_storagepool_notavailable_label";
const std::string SMARTX_STORAGEPOOL_FAILED_LABEL = "virtual_plugin_smartx_storagepool_failed_label";
const std::string SMARTX_CREATE_MACHINE_LABEL = "virtual_plugin_smartx_create_machine_label";
const std::string SMARTX_CREATE_MACHINE_FAILED_LABEL = "virtual_plugin_smartx_create_machine_failed_label";
const std::string SMARTX_POWEROFF_MACHINE_LABEL = "virtual_plugin_smartx_poweroff_machine_label";
const std::string SMARTX_POWEROFF_MACHINE_FAILED_LABEL = "virtual_plugin_smartx_poweroff_machine_failed_label";
const std::string SMARTX_POWERON_MACHINE_LABEL = "virtual_plugin_smartx_poweron_machine_label";
const std::string SMARTX_POWERON_MACHINE_FAILED_LABEL = "virtual_plugin_smartx_poweron_machine_failed_label";
const std::string SMARTX_DELETE_MACHINE_LABEL = "virtual_plugin_smartx_delete_machine_label";
const std::string SMARTX_DELETE_MACHINE_FAILED_LABEL = "virtual_plugin_smartx_delete_machine_failed_label";
const std::string SMARTX_CREATE_VOLUME_LABEL = "virtual_plugin_smartx_create_volume_label";
const std::string SMARTX_CREATE_VOLUME_FAILED_LABEL = "virtual_plugin_smartx_create_volume_failed_label";
const std::string SMARTX_DETACH_VOLUME_LABEL = "virtual_plugin_smartx_detach_volume_label";
const std::string SMARTX_DETACH_VOLUME_FAILED_LABEL = "virtual_plugin_smartx_detach_volume_failed_label";
const std::string SMARTX_ATTACH_VOLUME_LABEL = "virtual_plugin_smartx_attach_volume_label";
const std::string SMARTX_ATTACH_VOLUME_FAILED_LABEL = "virtual_plugin_smartx_attach_volume_failed_label";
const std::string SMARTX_NOT_SUPPORT_BLOCK_LUN_LABEL = "virtual_plugin_smartx_unsupport_blocklun_label";
const std::string SMARTX_VM_ABNORMAL_LABEL = "virtual_plugin_smartx_vm_abnormal_label";
const std::string SMARTX_VM_MIGRATE_LABEL = "virtual_plugin_smartx_vm_migrate_label";
const std::string SMARTX_VM_MIGRATE_FAILED_LABEL = "virtual_plugin_smartx_vm_migrate_failed_label";
const std::string SMARTX_ADD_STORAGE_LABEL = "virtual_plugin_smartx_add_storage_label";
const std::string SMARTX_ADD_STORAGE_FAILED_LABEL = "virtual_plugin_smartx_add_storage_failed_label";
const std::string SMARTX_SCAN_STORAGE_FAILED_LABEL = "virtual_plugin_smartx_scan_storage_failed_label";
const std::string SMARTX_CREATE_STORAGE_POOL_LABEL = "virtual_plugin_smartx_create_storage_pool_label";
const std::string SMARTX_CREATE_STORAGE_POOL_FAILED_LABEL = "virtual_plugin_smartx_create_storage_pool_failed_label";
const std::string SMARTX_REFRESH_STORAGE_POOL_FAILED_LABEL = "virtual_plugin_smartx_refresh_storage_pool_failed_label";
const std::string SMARTX_BACKUP_CHECK_LABEL = "virtual_plugin_smartx_backup_check_label";
const std::string SMARTX_HOST_CHECK_FAILED_LABEL = "virtual_plugin_smartx_host_check_failed_label";
const std::string SMARTX_HOST_CPU_LIMIT_LABEL = "virtual_plugin_smartx_host_cpu_limit_label";
const std::string SMARTX_CHECK_CPU_USAGE_FAILED_LABEL = "virtual_plugin_smartx_cpu_usage_limit_label";
const std::string SMARTX_CHECK_MEMORY_USAGE_FAILED_LABEL = "virtual_plugin_smartx_memory_usage_limit_label";
const std::string SMARTX_CHECK_STORAGE_USAGE_FAILED_LABEL = "virtual_plugin_smartx_storage_usage_limit_label";
const std::string SMARTX_NAS_PREALLOCATION_WARNING_LABEL = "virtual_plugin_smartx_nas_preallocation_warning_label";
const std::string SMARTX_VOLUME_STATUS_UNNORMAL_LABEL = "virtual_plugin_smartx_volume_status_unnormal_label";
const std::string SMARTX_STORAGE_STATUS_UNNORMAL_LABEL = "virtual_plugin_smartx_storage_status_unnormal_label";
const std::string SMARTX_RESOURCE_NOT_FIND_LABEL = "virtual_plugin_smartx_resource_not_find_label";

/* smartx restore error code */
constexpr int64_t SMARTX_VMNAME_CHECK_ERROR = 0x5E025E75;
constexpr int64_t SMARTX_ARCH_CHECK_FAILED_ERROR = 0x5E025E76;
constexpr int64_t SMARTX_STORAGEPOOL_NOTAVAILABLE_ERROR = 0x5E025E77;
constexpr int64_t SMARTX_CREATE_MACHINE_FAILED_ERROR = 0x5E025E78;
constexpr int64_t SMARTX_POWEROFF_MACHINE_FAILED_ERROR = 0x5E025E79;
constexpr int64_t SMARTX_POWERON_MACHINE_FAILED_ERROR = 0x5E025E7A;
constexpr int64_t SMARTX_CREATE_VOLUME_FAILED_ERROR = 0x5E025E7B;
constexpr int64_t SMARTX_DETACH_VOLUME_FAILED_ERROR = 0x5E025E7C;
constexpr int64_t SMARTX_ATTACH_VOLUME_FAILED_ERROR = 0x5E025E7D;

constexpr int64_t SMARTX_AUTH_FAILED = 1577213541;
constexpr int64_t SMARTX_ERR_PARAM = 1677929218;
constexpr int64_t SMARTX_CONNECT_FAILED = 1677931275;
constexpr int64_t SMARTX_CERT_FAILED = 1577213574;
constexpr int64_t SMARTX_DISK_NOT_FOUND = 1677931451;
constexpr int64_t ALLOW_COMMON_ERROR = 1677929228;
};
}
#endif // SMARTX_ERRORCODE_H