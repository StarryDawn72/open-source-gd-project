#pragma once

#include "cocos2d.h"
#include "CCCircleWaveDelegate.h"

class CCCircleWave : public cocos2d::CCNode {
public:
    void updatePosition(float dt);
    ~CCCircleWave();

    virtual void setPosition(const cocos2d::CCPoint& position);
    virtual void draw();
    virtual void removeMeAndCleanup();
    
    void baseSetup(float radius);
    virtual bool init(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut);

    CCCircleWave* create(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut);
    CCCircleWave* create(float startRadius, float endRadius, float duration, bool fadeIn);

    void followObject(cocos2d::CCNode* newTarget, bool staticPosition);
    virtual void updateTweenAction(float value, const char* key);

    
    cocos2d::CCNode* m_target = NULL;

    float m_width = 0.0f;
    float m_radius = 0.0f;
    float m_opacity = 0.0f;

    cocos2d::ccColor3B m_color;
    cocos2d::CCPoint m_position = CCPoint();
    CircleMode m_circleMode = CircleMode::Filled;

    int m_lineWidth = 0;
    float m_opacityMod = 0.0f;
    bool m_blendAdditive = false;

    CCCircleWaveDelegate* m_delegate = NULL;

};