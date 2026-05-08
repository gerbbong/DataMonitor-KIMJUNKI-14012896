#pragma once
#include <string>
#include "../Json.h"

enum class OrderStatus {
    RESERVED,
    REJECTED,
    PRODUCING,
    CONFIRMED,
    RELEASE
};

inline std::string orderStatusToStr(OrderStatus s) {
    switch (s) {
        case OrderStatus::RESERVED:  return "RESERVED";
        case OrderStatus::REJECTED:  return "REJECTED";
        case OrderStatus::PRODUCING: return "PRODUCING";
        case OrderStatus::CONFIRMED: return "CONFIRMED";
        case OrderStatus::RELEASE:   return "RELEASE";
    }
    return "UNKNOWN";
}

inline OrderStatus strToOrderStatus(const std::string& s) {
    if (s == "RESERVED")  return OrderStatus::RESERVED;
    if (s == "REJECTED")  return OrderStatus::REJECTED;
    if (s == "PRODUCING") return OrderStatus::PRODUCING;
    if (s == "CONFIRMED") return OrderStatus::CONFIRMED;
    if (s == "RELEASE")   return OrderStatus::RELEASE;
    return OrderStatus::RESERVED;
}

struct Order {
    std::string  orderNumber;
    std::string  customer;
    std::string  sampleId;
    int          quantity    = 0;
    OrderStatus  status      = OrderStatus::RESERVED;
    std::string  createdAt;

    Json::Value toJson() const {
        Json::Object o;
        o["orderNumber"] = Json::Value(orderNumber);
        o["customer"]    = Json::Value(customer);
        o["sampleId"]    = Json::Value(sampleId);
        o["quantity"]    = Json::Value(quantity);
        o["status"]      = Json::Value(orderStatusToStr(status));
        o["createdAt"]   = Json::Value(createdAt);
        return Json::Value(std::move(o));
    }

    static Order fromJson(const Json::Value& v) {
        Order o;
        o.orderNumber = v["orderNumber"].asString();
        o.customer    = v["customer"].asString();
        o.sampleId    = v["sampleId"].asString();
        o.quantity    = v["quantity"].asInt();
        o.status      = strToOrderStatus(v["status"].asString());
        o.createdAt   = v["createdAt"].asString();
        return o;
    }
};
