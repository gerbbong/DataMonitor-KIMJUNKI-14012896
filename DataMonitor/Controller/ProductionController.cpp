#include "ProductionController.h"
#include <chrono>
#include <thread>
#include <mutex>
#include <cmath>
#include <algorithm>

double ProductionController::now() {
    using namespace std::chrono;
    return duration<double>(system_clock::now().time_since_epoch()).count();
}

void ProductionController::start() {
    running = true;
    worker  = std::thread(&ProductionController::loop, this);
}

void ProductionController::stop() {
    running = false;
    if (worker.joinable()) worker.join();
}

void ProductionController::loop() {
    while (running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        tick();
    }
}

void ProductionController::tick() {
    std::lock_guard<std::mutex> lk(dm.mtx);
    if (dm.productionQueue.empty()) return;

    auto& item = dm.productionQueue.front();

    // 아직 시작 안 된 경우 startTime 설정
    if (item.startTime <= 0.0) {
        item.startTime = now();
        dm.save();
        return;
    }

    Sample* sample = dm.findSample(item.sampleId);
    if (!sample) {
        dm.productionQueue.erase(dm.productionQueue.begin());
        dm.save();
        return;
    }

    double elapsed     = now() - item.startTime;
    double timePerItem = sample->avgProductionTime; // sec/ea

    // 현재까지 생산된 수량 업데이트
    if (timePerItem > 0)
        item.quantityProduced = std::min((int)(elapsed / timePerItem), item.quantityToProduce);

    // 생산 완료 여부 확인
    if (elapsed >= item.totalTime) {
        int goodItems = (int)(item.quantityToProduce * sample->yieldRate);
        sample->inventory += goodItems;

        Order* order = dm.findOrder(item.orderNumber);
        if (order) {
            sample->inventory -= order->quantity;
            if (sample->inventory < 0) sample->inventory = 0;
            order->status = OrderStatus::CONFIRMED;
        }

        dm.productionQueue.erase(dm.productionQueue.begin());
        dm.save();
    }
}

ProductionProgress ProductionController::getProgress(
    const ProductionItem& item, double avgProductionTime) const
{
    ProductionProgress p;
    p.total    = item.quantityToProduce;
    p.produced = item.quantityProduced;

    if (p.total > 0)
        p.percent = (double)p.produced / p.total * 100.0;

    double elapsed      = (item.startTime > 0.0) ? (now() - item.startTime) : 0.0;
    double remaining    = std::max(0.0, item.totalTime - elapsed);
    p.remainingSec      = remaining;

    return p;
}
