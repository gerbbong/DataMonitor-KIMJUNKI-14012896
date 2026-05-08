#pragma once
#include "../Controller/DataManager.h"
#include "../Controller/ProductionController.h"

class ProductionView {
    DataManager&         dm;
    ProductionController& prod;
public:
    ProductionView(DataManager& dm, ProductionController& prod)
        : dm(dm), prod(prod) {}

    void run();
};
