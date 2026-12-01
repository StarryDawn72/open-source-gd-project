#include "AnimatedShopKeeper.h"

using namespace cocos2d;

bool AnimatedShopKeeper::init(ShopType type)
{
    const char* def;

    m_type = type;
    switch (type) {
        case ShopType::Secret:    def = "GJShopKeeper2"; break;
        case ShopType::Community: def = "GJShopKeeper3"; break;
        case ShopType::Mechanic:  def = "GJShopKeeper4"; break;
        case ShopType::Diamond:   def = "GJShopKeeper5"; break;
        default:        def = "GJShopKeeper";  break;
    }

    if (!initWithType(def, NULL, false)) {
        return false;
    }

    m_idleInt2 = CC_RANDOM_0_1() * 5.0f + 10.0f; // range [10, 15]
    m_idleInt1 = CC_RANDOM_0_1() * 2.0f + 1.0f;  // range [1, 3]
    m_animationManager->stopAnimations();

    return true;
}

AnimatedShopKeeper* AnimatedShopKeeper::create(ShopType type)
{
    AnimatedShopKeeper* ret = new AnimatedShopKeeper();

    if (ret->init(type)) {
        ret->autorelease();
        return ret;
    }
    else {
        delete ret;
        return NULL;
    }
}

void AnimatedShopKeeper::startAnimating()
{
    runAnimationForced("idle00");
}

void AnimatedShopKeeper::playReactAnimation()
{
	if ( !m_reacting )
	{
		m_gruntIndex++;
		if (m_gruntIndex > 3) m_gruntIndex = 1;

		std::string path = CCString::createWithFormat("grunt0%i.ogg", m_gruntIndex)->getCString();
		FMODAudioEngine::sharedEngine()->playEffect(path, 1.0f, 0.0f, 0.65f);

		runAnimationForced("react01");
		m_reacting = true;
		m_reactCount++;
	}
}

void AnimatedShopKeeper::animationFinished(const char* key)
{
	m_idleInt1--;
	m_idleInt2--;
	std::string keyString = std::string(key);

	if (keyString == "react01")
		m_reacting = false;

	if (keyString != "idle03" && m_idleInt2 <= 0 && m_type != ShopType::Diamond) {
		m_looking = false;
		m_idleInt2 = CCRANDOM_0_1() * 5.0f + 10.0f; // range [10, 15]
		runAnimationForced("idle03");
		return;
	}

	bool shouldReactIdle = (keyString == "idle00") && (m_idleInt1 <= 0);

	if (shouldReactIdle) {
		if (CCRANDOM_0_1() <= 0.9f || m_type == ShopType::Diamond)
			runAnimationForced("idle02");
		else
			runAnimationForced("idle01");
		m_idleInt1 = CCRANDOM_0_1() * 3.0f + 2.0f;
		return;
	}

	bool shouldLook = (keyString == "idle03" && !m_looking) && (CCRANDOM_0_1() > 0.6f);
	if (!shouldLook) {
		runAnimationForced("idle00");
		return;
	}

	runAnimationForced("idle03");
	m_looking = true;
}