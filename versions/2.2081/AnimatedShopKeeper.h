#pragma once

#include "cocos2d.h"
#include "CCAnimatedSprite.h"

class AnimatedShopKeeper : public CCAnimatedSprite {
public:
    virtual bool init(ShopType type);

    AnimatedShopKeeper* create(ShopType type);

    void startAnimating();
    void playReactAnimation();
    void animationFinished(const char* key);
};