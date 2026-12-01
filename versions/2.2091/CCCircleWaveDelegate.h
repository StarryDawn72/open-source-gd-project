#pragma once

#include "CCCircleWave.h"

class CCCircleWaveDelegate {
public:

    // virtual function extended by PlayLayer. Does nothing in here.
    virtual void circleWaveWillBeRemoved(CCCircleWave* circleWave) {}
};