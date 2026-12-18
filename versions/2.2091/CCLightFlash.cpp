#include "CCLightFlash.h"
#include "CCLightStrip.h"

using namespace cocos2d;

void CCLightFlash::cleanupFlash()
{
    m_layerColor->removeFromParentAndCleanup(true);
    this->removeFromParentAndCleanup(true);
}

void CCLightFlash::removeLights()
{
    for (int i = 0; i < m_lightStripArray->count(); i++) {
        ((CCLightStrip*)m_lightStripArray->objectAtIndex(i))->removeFromParentAndCleanup(true);
    }
}

CCLightFlash::~CCLightFlash()
{
    if (m_lightStripArray) m_lightStripArray->release();
}

void CCLightFlash::fadeAndRemove()
{
    float totalDelay = 0.0f;

    for (int i = 0; i < m_lightStripArray->count(); i++) {
        CCLightStrip* strip = (CCLightStrip*)m_lightStripArray->objectAtIndex(i);

        float startDelay = CCRANDOM_0_1() * 0.2f;
        float tweenDuration = (CCRANDOM_MINUS1_1() * 0.1f) + 0.5f; // range: [-0.6, 0.6]

        CCSequence* seq = CCSequence::create(
            CCDelayTime::create(startDelay), 
            CCActionTween::create(tweenDuration, "opacity", strip->m_opacity, 0.0f),
            CCCallFunc::create(strip, callfunc_selector(CCNode::removeMeAndCleanup)),
            NULL
        );

        strip->runAction(seq);

        float totalTime = startDelay + tweenDuration;
        totalDelay = MAX(totalDelay, totalTime);
    }

    CCSequence* seq = CCSequence::create(
        CCDelayTime::create(totalDelay),
        CCCallFunc::create(this, callfunc_selector(CCNode::removeMeAndCleanup)),
        NULL
    );

    runAction(seq);
}

void CCLightFlash::showFlash()
{
    // m_showScreenFlash is always false in vanilla gd
    if (!m_showScreenFlash) {
        fadeAndRemove();
        return;
    }

    if (!m_mainLayer)
        m_mainLayer = this;

    CCLayerColor* layer = CCLayerColor::create(ccc4(255, 255, 255, 0));
    m_layerColor = layer;

    layer->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
    m_mainLayer->addChild(m_layerColor, m_layerColorZOrder);

    // Unused fullscreen flashbang effect

    // fade in over 0.3 seconds,
    // remove lights,
    // wait for 0.5 seconds,
    // fade out over 1.5 seconds,
    // remove self.
    CCSequence* seq = CCSequence::create(
        CCEaseIn::create(CCFadeIn::create(0.3f), 2.0f),
        CCCallFunc::create(this, callfunc_selector(CCLightFlash::removeLights)),
        CCDelayTime::create(0.5f),
        CCEaseInOut::create(CCFadeOut::create(1.5f), 2.0f),
        CCCallFunc::create(this, callfunc_selector(CCLightFlash::cleanupFlash)),
        NULL
    );

    m_layerColor->runAction(seq);
}

/*
    Spawn the sequence of light strips during level complete.
*/
void CCLightFlash::playEffect(
    CCPoint position,
    ccColor3B color,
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
    float delay)
{
    m_lightStripArray = CCArray::create();
    m_lightStripArray->retain();
    m_showScreenFlash = showScreenFlash;

    CCArray* rotations = CCArray::create();

    float step = 0.0f;

    if (circleRotation) {

        step = ((stripRotation + stripRotationVariation) - (stripRotation - stripRotationVariation)) / stripCount;

        for (int i = 0; i < stripCount; i++) {
            rotations->addObject(
                CCString::createWithFormat("%0.1f", (stripRotation - stripRotationVariation) + (i * step))
            );
        }
    }

    float totalDelay = 0.0f;

    for (int i = 0; i < stripCount; i++) {

        float startDelay = (stripStartDelay + (i * stripInterval)) + (stripStartDelayVariation * CCRANDOM_MINUS1_1());
        float stripStartWidth = startWidth + (startWidthVariation * CCRANDOM_MINUS1_1());
        float stripEndWidth = endWidth + (endWidthVariation * CCRANDOM_MINUS1_1());
        float duration = stripDuration + (stripDurationVariation * CCRANDOM_MINUS1_1());

        CCLightStrip* strip = CCLightStrip::create(
                  stripStartWidth,
                  stripEndWidth,
                  endHeight,
                  duration,
                  startDelay);

        addChild(strip, 1);
        strip->setPosition(position);

        if (circleRotation) {

            int angles = rotations->count();
            if (angles > 0) {
                float var = CCRANDOM_0_1();
                if (var == 1.0f) var = 0.0f;

                float idx = floorf(angles * var);
                float rotation = ((CCString*)rotations->objectAtIndex(idx))->floatValue();

                rotations->removeObjectAtIndex(idx, true);
                strip->setRotation(rotation + (step * CCRANDOM_0_1()));
            }
        }
        else {
            strip->setRotation(stripRotation + (stripRotationVariation * CCRANDOM_MINUS1_1()));
        }

        strip->m_color.r = color.r;
        strip->m_color.g = color.g;
        strip->m_color.b = color.b;
        strip->m_opacity = stripOpacity + (stripOpacityVariation * CCRANDOM_MINUS1_1());

        m_lightStripArray->addObject(strip);
        
        totalDelay = MAX(totalDelay, startDelay);
    }

    runAction(CCSequence::create(
        CCDelayTime::create(totalDelay + delay),
        CCCallFunc::create(this, callfunc_selector(CCLightFlash::showFlash)),
        NULL
    ));
}