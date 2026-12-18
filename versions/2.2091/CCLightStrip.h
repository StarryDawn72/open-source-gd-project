#pragma once

#include "cocos2d.h"

class CCLightStrip : public cocos2d::CCNode {
public:
    virtual void draw();
    bool init(float width, float toWidth, float toHeight, float duration, float delay);
    static CCLightStrip* create(float width, float toWidth, float toHeight, float duration, float delay);
    virtual void updateTweenAction(float value, const char* key);

    float m_objectWidth = 0.0f;
    float m_toWidth = 0.0f;
    float m_toHeight = 0.0f;
    float m_duration = 0.0f;
    cocos2d::ccColor4B m_color;
    float m_opacity = 0.0f;
    float m_width = 0.0f;
    float m_height = 0.0f;
};