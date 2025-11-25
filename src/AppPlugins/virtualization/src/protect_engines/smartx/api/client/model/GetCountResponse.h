#ifndef __GET_COUNT_RESPONSE_H__
#define __GET_COUNT_RESPONSE_H__

#include <string>
#include <vector>
#include <common/JsonHelper.h>
#include "common/model/ResponseModel.h"

namespace SmartXPlugin {

// 数量聚合信息结构体
struct CountAggregate {
    int32_t m_count = 0;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_count, count);
    END_SERIAL_MEMEBER;
};

// 获取数量响应信息结构体
struct GetCountResponseItem {
    CountAggregate m_aggregate;

    BEGIN_SERIAL_MEMEBER;
    SERIAL_MEMBER_TO_SPECIFIED_NAME(m_aggregate, aggregate);
    END_SERIAL_MEMEBER;
};

class GetCountResponse : public VirtPlugin::ResponseModel {
public:
    GetCountResponse() {}
    ~GetCountResponse() {}

    bool Serial()
    {
        if (m_body.empty()) {
            return false;
        }
        if (!Module::JsonHelper::JsonStringToStruct(m_body, m_Rsp)) {
            ERRLOG("Convert %s failed.", WIPE_SENSITIVE(m_body).c_str());
            return false;
        }
        DBGLOG("GetCountResponse Body: %s", WIPE_SENSITIVE(m_body).c_str());
        return true;
    }

    int32_t GetCount()
    {
        return m_Rsp.m_aggregate.m_count;
    }

private:
GetCountResponseItem m_Rsp;
};

} // namespace SmartXPlugin

#endif // __GET_COUNT_RESPONSE_H__