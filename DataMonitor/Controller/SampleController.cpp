#include "SampleController.h"
#include <mutex>
#include <algorithm>

SampleResult SampleController::registerSample(
    const std::string& name,
    double avgTime,
    double yieldRate)
{
    std::lock_guard<std::mutex> lk(dm.mtx);

    if (name.empty())
        return { false, "시료명을 입력해주세요." };
    if (avgTime <= 0)
        return { false, "평균 생산시간은 0보다 커야 합니다." };
    if (yieldRate <= 0 || yieldRate > 1.0)
        return { false, "수율은 0 초과 1 이하여야 합니다." };
    if ((int)dm.samples.size() >= 999)
        return { false, "시료 최대 등록 수(999개)를 초과했습니다." };

    Sample s;
    s.id                = dm.nextSampleId();
    s.name              = name;
    s.avgProductionTime = avgTime;
    s.yieldRate         = yieldRate;
    s.inventory         = 0;

    dm.samples.push_back(s);
    dm.save();

    return { true, "등록 완료", s };
}

std::vector<Sample> SampleController::getAllSamples() const {
    std::lock_guard<std::mutex> lk(dm.mtx);
    return dm.samples;
}

std::vector<Sample> SampleController::searchSamples(const std::string& query) const {
    std::lock_guard<std::mutex> lk(dm.mtx);
    std::vector<Sample> result;
    std::string q = query;
    std::transform(q.begin(), q.end(), q.begin(), ::tolower);

    for (const auto& s : dm.samples) {
        std::string id   = s.id;   std::transform(id.begin(),   id.end(),   id.begin(),   ::tolower);
        std::string name = s.name; std::transform(name.begin(), name.end(), name.begin(), ::tolower);
        if (id.find(q) != std::string::npos || name.find(q) != std::string::npos)
            result.push_back(s);
    }
    return result;
}
