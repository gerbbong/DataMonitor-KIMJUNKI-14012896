#pragma once
#include <string>
#include <vector>
#include <mutex>
#include "../Model/Sample.h"
#include "../Model/Order.h"
#include "../Model/ProductionItem.h"

class DataManager {
public:
    std::vector<Sample>         samples;
    std::vector<Order>          orders;
    std::vector<ProductionItem> productionQueue;
    int                         lastOrderNum = 0;
    mutable std::mutex          mtx;

    explicit DataManager(const std::string& path);

    void load();
    void save();

    Sample*         findSample(const std::string& id);
    Order*          findOrder(const std::string& orderNumber);

    std::string     nextSampleId();
    std::string     nextOrderNum();

    int  totalInventory() const;
    int  producingCount() const;   // 현재 생산 중 (FIFO 1번째)
    int  waitingCount()   const;   // 대기 중 (FIFO 2번째 이후)

private:
    std::string dataPath;
};
