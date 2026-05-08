#pragma once
#include <string>
#include <vector>
#include "DataManager.h"
#include "../Model/Sample.h"

struct SampleResult {
    bool        success = false;
    std::string message;
    Sample      sample;
};

class SampleController {
    DataManager& dm;
public:
    explicit SampleController(DataManager& dm) : dm(dm) {}

    SampleResult          registerSample(const std::string& name,
                                         double avgTime,
                                         double yieldRate);
    std::vector<Sample>   getAllSamples()  const;
    std::vector<Sample>   searchSamples(const std::string& query) const;
};
