#pragma once
#include <string>
#include "../Json.h"

struct Sample {
    std::string id;
    std::string name;
    double      avgProductionTime = 0.0;  // min/ea (시스템 내부에서 sec/ea로 사용)
    double      yieldRate         = 1.0;  // 0.0 ~ 1.0
    int         inventory         = 0;

    Json::Value toJson() const {
        Json::Object o;
        o["id"]                = Json::Value(id);
        o["name"]              = Json::Value(name);
        o["avgProductionTime"] = Json::Value(avgProductionTime);
        o["yieldRate"]         = Json::Value(yieldRate);
        o["inventory"]         = Json::Value(inventory);
        return Json::Value(std::move(o));
    }

    static Sample fromJson(const Json::Value& v) {
        Sample s;
        s.id                = v["id"].asString();
        s.name              = v["name"].asString();
        s.avgProductionTime = v["avgProductionTime"].asDouble();
        s.yieldRate         = v["yieldRate"].asDouble(1.0);
        s.inventory         = v["inventory"].asInt(0);
        return s;
    }
};
