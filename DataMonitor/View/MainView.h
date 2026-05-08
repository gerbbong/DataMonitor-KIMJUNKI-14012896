#pragma once
#include "../Controller/DataManager.h"
#include "../Controller/ProductionController.h"

class MainView {
    DataManager&        dm;
    ProductionController& prod;
public:
    MainView(DataManager& dm, ProductionController& prod)
        : dm(dm), prod(prod) {}

    void display();
};
