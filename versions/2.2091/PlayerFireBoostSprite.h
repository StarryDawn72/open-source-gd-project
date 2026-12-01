#pragma once

#include "cocos2d.h"

class PlayerFireBoostSprite : public cocos2d::CCSprite {
public:
    virtual bool init();
    void loopFireAnimation();

    CREATE_FUNC(PlayerFireBoostSprite)

    void animateFireIn();
    void animateFireOut();

    float m_size = 1.0f;
};