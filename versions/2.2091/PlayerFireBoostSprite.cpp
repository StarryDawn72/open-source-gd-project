#include "PlayerFireBoostSprite.h"

using namespace cocos2d;

bool PlayerFireBoostSprite::init()
{
    if (!CCSprite::initWithFile("fireBoost_001.png")) {
        return false;
    }

    setAnchorPoint(ccp(0.5f, 1.0f));
    return true;
}

void PlayerFireBoostSprite::loopFireAnimation()
{
    stopAllActions();
    
    CCSequence* animation = CCSequence::create(
        CCScaleTo::create(0.06f, m_size * 1.2f, m_size),
        CCScaleTo::create(0.06f, m_size * 0.6f, m_size * 1.5f),
        NULL
    );

    runAction(CCRepeatForever::create(animation));
}

void PlayerFireBoostSprite::animateFireIn()
{
    stopAllActions();

    CCSequence* animateSequence = CCSequence::create(
        CCScaleTo::create(0.06f, m_size * 0.6f, m_size * 1.5f),
        CCCallFunc::create(this, callfunc_selector(PlayerFireBoostSprite::loopFireAnimation)),
        NULL
    );

    runAction(animateSequence);
}

void PlayerFireBoostSprite::animateFireOut()
{
    stopAllActions();
    runAction(CCScaleTo::create(0.4f, 0.01f, 0.01f));
}