#include "DataManager.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <iostream>

DataManager::DataManager(const std::string& path) : dataPath(path) {
    load();
}

void DataManager::load() {
    std::ifstream f(dataPath);
    if (!f.is_open()) return;

    std::ostringstream ss;
    ss << f.rdbuf();
    std::string content = ss.str();
    if (content.empty()) return;

    try {
        Json::Value root = Json::parse(content);

        if (root.contains("samples")) {
            for (size_t i = 0; i < root["samples"].size(); ++i)
                samples.push_back(Sample::fromJson(root["samples"].getArray()[i]));
        }
        if (root.contains("orders")) {
            for (size_t i = 0; i < root["orders"].size(); ++i)
                orders.push_back(Order::fromJson(root["orders"].getArray()[i]));
        }
        if (root.contains("productionQueue")) {
            for (size_t i = 0; i < root["productionQueue"].size(); ++i)
                productionQueue.push_back(ProductionItem::fromJson(root["productionQueue"].getArray()[i]));
        }
        lastOrderNum = root["lastOrderNum"].asInt(0);
    } catch (const std::exception& e) {
        std::cerr << "[DataManager] 로드 오류: " << e.what() << "\n";
    }
}

void DataManager::save() {
    Json::Object root;

    Json::Array sa;
    for (const auto& s : samples) sa.push_back(s.toJson());
    root["samples"] = Json::Value(std::move(sa));

    Json::Array oa;
    for (const auto& o : orders) oa.push_back(o.toJson());
    root["orders"] = Json::Value(std::move(oa));

    Json::Array pa;
    for (const auto& p : productionQueue) pa.push_back(p.toJson());
    root["productionQueue"] = Json::Value(std::move(pa));

    root["lastOrderNum"] = Json::Value(lastOrderNum);

    std::ofstream f(dataPath);
    if (f.is_open())
        f << Json::stringify(Json::Value(std::move(root)));
}

Sample* DataManager::findSample(const std::string& id) {
    for (auto& s : samples)
        if (s.id == id) return &s;
    return nullptr;
}

Order* DataManager::findOrder(const std::string& orderNumber) {
    for (auto& o : orders)
        if (o.orderNumber == orderNumber) return &o;
    return nullptr;
}

std::string DataManager::nextSampleId() {
    int maxNum = 0;
    for (const auto& s : samples) {
        if (s.id.size() >= 3 && s.id.substr(0, 2) == "S-") {
            try { maxNum = std::max(maxNum, std::stoi(s.id.substr(2))); }
            catch (...) {}
        }
    }
    std::ostringstream oss;
    oss << "S-" << std::setfill('0') << std::setw(3) << (maxNum + 1);
    return oss.str();
}

std::string DataManager::nextOrderNum() {
    ++lastOrderNum;
    if (lastOrderNum > 9999) lastOrderNum = 1;
    std::ostringstream oss;
    oss << "ORD-" << std::setfill('0') << std::setw(4) << lastOrderNum;
    return oss.str();
}

int DataManager::totalInventory() const {
    int total = 0;
    for (const auto& s : samples) total += s.inventory;
    return total;
}

int DataManager::producingCount() const {
    return productionQueue.empty() ? 0 : 1;
}

int DataManager::waitingCount() const {
    return productionQueue.size() > 1
        ? (int)productionQueue.size() - 1 : 0;
}
