#pragma once
#include <string>
#include "../Json.h"

struct ProductionItem {
    std::string orderNumber;
    std::string sampleId;
    int         quantityNeeded    = 0;   // shortage (부족분)
    int         quantityToProduce = 0;   // ceil(shortage / (yield * 0.9))
    double      startTime         = 0.0; // unix timestamp (0 = 미시작)
    double      totalTime         = 0.0; // 총 생산 소요 시간(초)
    int         quantityProduced  = 0;   // 현재까지 생산된 수량

    Json::Value toJson() const {
        Json::Object o;
        o["orderNumber"]      = Json::Value(orderNumber);
        o["sampleId"]         = Json::Value(sampleId);
        o["quantityNeeded"]   = Json::Value(quantityNeeded);
        o["quantityToProduce"]= Json::Value(quantityToProduce);
        o["startTime"]        = Json::Value(startTime);
        o["totalTime"]        = Json::Value(totalTime);
        o["quantityProduced"] = Json::Value(quantityProduced);
        return Json::Value(std::move(o));
    }

    static ProductionItem fromJson(const Json::Value& v) {
        ProductionItem p;
        p.orderNumber       = v["orderNumber"].asString();
        p.sampleId          = v["sampleId"].asString();
        p.quantityNeeded    = v["quantityNeeded"].asInt();
        p.quantityToProduce = v["quantityToProduce"].asInt();
        p.startTime         = v["startTime"].asDouble();
        p.totalTime         = v["totalTime"].asDouble();
        p.quantityProduced  = v["quantityProduced"].asInt();
        return p;
    }
};
