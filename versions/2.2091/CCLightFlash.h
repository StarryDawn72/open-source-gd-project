#pragma once

#include "cocos2d.h"

class CCLightFlash : public cocos2d::CCNode {
public:
    void cleanupFlash();
    void removeLights();

    ~CCLightFlash();
    CREATE_FUNC();

    void fadeAndRemove();
    void showFlash();
    void playEffect(
        cocos2d::CCPoint pos,
        cocos2d::ccColor3B color,
        float startWidth,
        float startWidthVariation,
        float endWidth,
        float endWidthVariation,
        float endHeight,
        float stripDuration,
        float stripDurationVariation,
        float stripInterval,
        float stripStartDelay,
        float stripStartDelayVariation,
        float stripRotation,
        float stripRotationVariation,
        float stripOpacity,
        float stripOpacityVariation,
        int stripCount,
        bool circleRotation,
        bool showScreenFlash,
        float delay
    );

    cocos2d::CCArray* m_lightStripArray = NULL;
    cocos2d::CCLayerColor* m_layerColor = NULL;

    bool m_showScreenFlash = false;

    cocos2d::CCNode* m_mainLayer = NULL;
    int m_layerColorZOrder = 0;
};