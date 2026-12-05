#include "CurrencyRewardLayer.h"

#include "GameStatsManager.h"

using namespace cocos2d;

#define kTagCurrencySpritePulse 99

CurrencyRewardLayer::~CurrencyRewardLayer()
{
    if (m_objects) m_objects->release();
}

void CurrencyRewardLayer::pulseSprite(CCSprite* sprite)
{
    if (sprite->getActionByTag(kTagCurrencySpritePulse) == NULL) {

        CCSequence* seq = CCSequence::create(
            CCEaseOut::create(CCScaleTo::create(0.08f, sprite->getScale() * 1.5f), 1.8f),
            CCEaseIn::create(CCScaleTo::create(0.08f, sprite->getScale()), 1.8f),
            NULL
        );

        seq->setTag(kTagCurrencySpritePulse);
        sprite->runAction(seq);
    }
}

void CurrencyRewardLayer::incrementCount(int count)
{
    if (!m_orbsLabel) return;

    m_orbs += count;
    pulseSprite(m_orbsSprite);

    fmt::MemoryWriter writer;
    writer << m_orbs;
    m_orbsLabel->setString(writer.c_str());
}

void CurrencyRewardLayer::incrementStarsCount(int count)
{
    if (!m_starsLabel) return;

    m_stars += count;
    pulseSprite(m_starsSprite);

    fmt::MemoryWriter writer;
    writer << m_stars;
    m_starsLabel->setString(writer.c_str());
}

void CurrencyRewardLayer::incrementMoonsCount(int count)
{
    if (!m_moonsLabel) return;

    m_moons += count;
    pulseSprite(m_moonsSprite);

    fmt::MemoryWriter writer;
    writer << m_moons;
    m_moonsLabel->setString(writer.c_str());
}

void CurrencyRewardLayer::incrementDiamondsCount(int count)
{
    if (!m_diamondsLabel) return;

    m_diamonds += count;
    pulseSprite(m_diamondsSprite);

    fmt::MemoryWriter writer;
    writer << m_diamonds;
    m_diamondsLabel->setString(writer.c_str());
}

void CurrencyRewardLayer::incrementSpecialCount1(int count)
{
    if (!m_keysLabel) return;

    m_keys += count;
    pulseSprite(m_keysSprite);

    fmt::MemoryWriter writer;
    writer << m_keys;
    m_keysLabel->setString(writer.c_str());
}

void CurrencyRewardLayer::incrementSpecialCount2(int count)
{
    if (!m_shardsLabel) return;

    m_shards += count;
    pulseSprite(m_shardsSprite);

    fmt::MemoryWriter writer;
    writer << m_shards;
    m_shardsLabel->setString(writer.c_str());
}

void CurrencyRewardLayer::createUnlockObject(CCSprite* sprite, CCPoint position, float time)
{
    createObjectsFull(CurrencySpriteType::Icon, 1, sprite, position, time);
}

void CurrencyRewardLayer::createObjects(CurrencySpriteType type, int count, CCPoint position, float time)
{
    createObjectsFull(type, count, NULL, position, time);
}

CurrencyRewardLayer* CurrencyRewardLayer::create(int orbs, int stars, int moons, int diamonds, CurrencySpriteType demonKey, int keyCount, CurrencySpriteType shardType, int shardsCount, CCPoint position, CurrencyRewardType rewardType, float yOffset, float time)
{
    CurrencyRewardLayer* ret = new CurrencyRewardLayer();

    if (ret->init(orbs, stars, moons, diamonds, demonKey, keyCount, shardType, shardsCount, position, rewardType, yOffset, time)) {
        ret->autorelease();
    }
    else {
        ret = NULL;
        delete ret;
    }
    return ret;
}