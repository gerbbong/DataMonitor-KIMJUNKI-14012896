#pragma once
#include "../Controller/DataManager.h"
#include "../Controller/ReleaseController.h"
#include "../Controller/SampleController.h"

class ReleaseView {
    DataManager&      dm;
    ReleaseController& releaseCtrl;
    SampleController&  sampleCtrl;
public:
    ReleaseView(DataManager& dm, ReleaseController& releaseCtrl, SampleController& sampleCtrl)
        : dm(dm), releaseCtrl(releaseCtrl), sampleCtrl(sampleCtrl) {}

    void run();
};
