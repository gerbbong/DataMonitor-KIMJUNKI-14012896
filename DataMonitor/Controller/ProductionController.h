#pragma once
#include <thread>
#include <atomic>
#include "DataManager.h"
#include "../Model/ProductionItem.h"

struct ProductionProgress {
    int    produced      = 0;
    int    total         = 0;
    double percent       = 0.0;
    double remainingSec  = 0.0;
};

class ProductionController {
    DataManager&       dm;
    std::thread        worker;
    std::atomic<bool>  running{ false };

    void               loop();
    void               tick();
    static double      now();

public:
    explicit ProductionController(DataManager& dm) : dm(dm) {}
    ~ProductionController() { stop(); }

    void start();
    void stop();

    ProductionProgress getProgress(const ProductionItem& item,
                                   double avgProductionTime) const;
};
