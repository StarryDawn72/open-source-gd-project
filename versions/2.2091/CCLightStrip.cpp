#include "CCLightStrip.h"

using namespace cocos2d;

void CCLightStrip::draw()
{
    if (!isVisible()) return;

    ccGLBlendFunc(GL_SRC_ALPHA, GL_ONE);
    ccDrawColor4B(m_color.r, m_color.g, m_color.b, m_opacity);

    float baseWidth = m_objectWidth + (m_width - m_objectWidth) * 0.25f;

    CCPoint points[4] = {
        ccp(-(baseWidth * 0.5f), 0.0f),   // bottom left
        ccp(  baseWidth * 0.5f,  0.0f),   // bottom right
        ccp(  m_width * 0.5f,  m_height), // top right
        ccp(-(m_width * 0.5f), m_height)  // top left
    };

    ccColor4F color = ccc4f(0, 0, 0, 0);

    color.r = m_color.r / 255.0f;
    color.g = m_color.g / 255.0f;
    color.b = m_color.b / 255.0f;
    color.a = m_opacity / 255.0f;

    ccDrawSolidPoly(points, 4, color);

    ccGLBlendFunc(CC_BLEND_SRC, CC_BLEND_DST);
}

bool CCLightStrip::init(float width, float toWidth, float toHeight, float duration, float delay)
{
    m_toWidth = toWidth;
    m_objectWidth = width;
    m_toHeight = toHeight;
    m_height = 1.0f;
    m_width = width;
    m_opacity = 255.0f;
    m_duration = duration;
    
    setVisible(false);

    CCSequence* seq = CCSequence::create(
        CCDelayTime::create(delay),
        CCShow::create(),
        CCSpawn::create(
            CCEaseOut::create(CCActionTween::create(duration, "height", m_height, toHeight), 2.0f),
            CCEaseOut::create(CCActionTween::create(duration, "width", m_width, m_toWidth), 2.0f),
            NULL
        ),
        NULL
    );

    CCDirector::get()->getActionManager()->addAction(seq, this, false);
    return true;
}

CCLightStrip* CCLightStrip::create(float width, float toWidth, float toHeight, float duration, float delay)
{
    CCLightStrip* ret = new CCLightStrip();

    if (ret->init(width, toWidth, toHeight, duration, delay)) {
        ret->autorelease();
    }
    else {
        ret = NULL;
        delete ret;
    }

    return ret;
}

void CCLightStrip::updateTweenAction(float value, const char* key)
{
    if (std::string(key) == "height") {
        m_height = value;
    }
    else if (std::string(key) == "width") {
        m_width = value;
    }
    else if (std::string(key) == "opacity") {
        m_opacity = value;
    }
}