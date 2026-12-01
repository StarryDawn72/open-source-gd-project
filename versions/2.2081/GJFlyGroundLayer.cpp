#include "GJFlyGroundLayer.h"

using namespace cocos2d;

bool GJFlyGroundLayer::init()
{
    if (!CCLayer::init()) {
        return false;
    }

    m_showGround = false;
    return true;
}