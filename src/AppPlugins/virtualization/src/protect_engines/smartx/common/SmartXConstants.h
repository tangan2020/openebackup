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
#ifndef SMARTX_CONSTANTS_H
#define SMARTX_CONSTANTS_H

#include <vector>
#include <string>
#include "protect_engines/smartx/common/StorageStruct.h"

namespace SmartXPlugin {

/*enum PoolType {
    None,
    FCSAN,
    IPSAN,
    NAS,
    Distribute,
    Local,
    NVMe
};

enum PoolStatus {
    CREATING = 1,
    USED,
    UNUSED
};

enum NameType {
    UnSet = 0,
    PoolName,
    Resource,
    Device
};

enum DriverType {
    QOCW2 = 1,  // 智能
    RAW         // 高速
};*/

const std::map<std::string, SmartXType> typeMap = {
{"SmartXOrganization", SmartXType::Organization},
{"SmartXHostPool",   SmartXType::Datacenter},
{"SmartXCluster",  SmartXType::Cluster},
{"SmartXHost",     SmartXType::Host},
{"SmartXVm",       SmartXType::VM},
{"SmartXDisk",     SmartXType::Disk},
{"SmartX",     SmartXType::All}
};
const std::string SMARTX_VERSION_V1 = "4.6.1";
//const std::string PREALLOCATION_OFF = "off";  // 精简置备类型
//const std::string SMARTX_LIVEMOUNT_PREFIX = "LiveMounting-";

}
#endif // SMARTX_CONSTANTS_H