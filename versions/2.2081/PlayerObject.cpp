#include "PlayerObject.h"

#include "GameManager.h"
#include "OBB2D.h"
#include "CustomFunctions.h"
#include "CCCircleWave.h"
#include "PlayerFireBoostSprite.h"
#include "GJRobotSprite.h"
#include "GJSpiderSprite.h"
#include "GhostTrailEffect.h"
#include "DashRingObject.h"
#include "GameObject.h"
#include "RingObject.h"
#include "TeleportPortalObject.h"

using namespace cocos2d;
using namespace std;

#define kMaxBirdFrame 149
#define kMaxDartFrame 96
#define kMaxDashLength 17.310005f
#define kMaxJetpackFrame 8
#define kMaxPlayerFrame 485
#define kMaxPlayerStreak 7
#define kMaxRobotFrame 68
#define kMaxRollFrame 118
#define kMaxShipFrame 169
#define kMaxSwingFrame 43
#define kFollowPlayerYStoreTimeInterval 0.01f

#define kTagBirdParticles 7
#define kTagGroundFade 3
#define kTagGroundLine 2
#define kTagGroundShadowLeft 0
#define kTagGroundShadowRight 1
#define kTagPlatformerJumpAnimation 13
#define kTagPlatformerJumpUnk 14 // TODO: find usage and name
#define kTagPlayerBlink 11
#define kTagPlayerScaleEffect 6
#define kTagScaleSpider 10
#define kTagFadeOutStreak 8
#define kTagActionCompletionPlayerFadeOut 4

#define kStickDistance 5.0f
#define kStickDistancePlatformer 10.0f
#define kPlayerCommandStopSlide 543

OBB2D* PlayerObject::getOrientedBox()
{
	updateOrientedBox();
	return m_orientedBox;
}

float PlayerObject::getObjectRotation()
{
    return getRotation();
}

/*
    Quicksort comparison functions for spider jump.
*/
int boxCompMin(const void* a, const void* b)
{
    GameObject* objA = *(GameObject**)a;
    GameObject* objB = *(GameObject**)b;

    return (int)(objA->getObjectRect().getMinY() * 10.0f) -
           (int)(objB->getObjectRect().getMinY() * 10.0f);
}

int boxCompMax(const void* a, const void* b)
{
    GameObject* objA = *(GameObject**)a;
    GameObject* objB = *(GameObject**)b;

    return (int)(objB->getObjectRect().getMaxY() * 10.0f) -
           (int)(objA->getObjectRect().getMaxY() * 10.0f);
}

int boxCompMinX(const void* a, const void* b)
{
    GameObject* objA = *(GameObject**)a;
    GameObject* objB = *(GameObject**)b;

    return (int)(objA->getObjectRect().getMinX() * 10.0f) -
           (int)(objB->getObjectRect().getMinX() * 10.0f);
}

int boxCompMaxX(const void* a, const void* b)
{
    GameObject* objA = *(GameObject**)a;
    GameObject* objB = *(GameObject**)b;

    return (int)(objB->getObjectRect().getMaxX() * 10.0f) -
           (int)(objA->getObjectRect().getMaxX() * 10.0f);
}

void PlayerObject::setScaleX(float scale)
{
    GameObject::setScaleX(scale);
}

void PlayerObject::setScaleY(float scale)
{
    GameObject::setScaleY(scale);
}

void PlayerObject::setScale(float scale)
{
    GameObject::setScale(scale);
}

void PlayerObject::setVisible(bool visible)
{
	if (m_isHidden) visible = false;
	GameObject::setVisible(visible);
}

void PlayerObject::setRotation(float rotation)
{
	GameObject::setRotation(rotation);
}

void PlayerObject::setOpacity(unsigned char opacity)
{
	GameObject::setOpacity(opacity);
	m_iconSprite->setOpacity(opacity);
	m_iconSpriteSecondary->setOpacity(opacity);
	m_iconSpriteWhitener->setOpacity(opacity);
	m_iconGlow->setOpacity(opacity);
	m_vehicleSprite->setOpacity(opacity);
	m_vehicleSpriteSecondary->setOpacity(opacity);
	m_birdVehicle->setOpacity(opacity);
	m_vehicleSpriteWhitener->setOpacity(opacity);
	m_vehicleGlow->setOpacity(opacity);
	m_robotSprite->setOpacity(opacity);
	m_spiderSprite->setOpacity(opacity);
}

void PlayerObject::setFlipY(bool flip) {
    GameObject::setFlipY(flip);
}

CCPoint PlayerObject::getRealPosition()
{
    return getPosition();
}

void PlayerObject::deactivateParticle()
{
    if (m_hasGroundParticles)
        m_playerGroundParticles->stopSystem();
		
    m_hasGroundParticles = false;
}

void PlayerObject::stopBurstEffect()
{
    m_ufoClickParticles->stopSystem();
}

void PlayerObject::setColor(const ccColor3B& color)
{
	setColor(color);
	m_iconSprite->setColor(color);
	m_vehicleSprite->setColor(color);
	m_robotSprite->updateColor01(color);
	m_spiderSprite->updateColor01(color);
}

void PlayerObject::setFlipX(bool flipX)
{
    GameObject::setFlipX(flipX);
    m_iconSprite->setFlipX(flipX);
    m_iconSpriteSecondary->setFlipX(flipX);
    m_vehicleSprite->setFlipX(flipX);
    m_vehicleSpriteSecondary->setFlipX(flipX);
    m_birdVehicle->setFlipX(flipX);
    m_vehicleGlow->setFlipX(flipX);
}

void PlayerObject::spawnCircle()
{
	if (!GM->m_performanceMode)
	{
		// Start radius: 70
		// End radius:   2
		// Duration:     0.3s
		// Fade in:      true
		CCCircleWave* circleEffect = CCCircleWave::create(70.0f, 2.0f, 0.3f, true);

		circleEffect->m_color.r = m_playerColor1.r;
		circleEffect->m_color.g = m_playerColor1.g;
		circleEffect->m_color.b = m_playerColor1.b;
		
		setPosition(getPosition());
		m_parentLayer->addChild(circleEffect, 0);

		circleEffect->followObject(this, true);
		circleEffect->m_delegate = PL;

		PL->addCircle(circleEffect);
		circleEffect->m_circleMode = CircleMode::Outline;
	}
}

int getFramesForStreak(ShipStreak streak)
{
    switch(streak) {
        case ShipStreak::ShipFire2: return 9;
        case ShipStreak::ShipFire3: return 10;
        case ShipStreak::ShipFire4: return 6;
        case ShipStreak::ShipFire5: return 16;
        case ShipStreak::ShipFire6: return 5;
        default: return 0;
    }
}

float getFrameTimeForStreak(ShipStreak streak)
{
    if (streak == ShipStreak::ShipFire5)
        return 1.0f / 20.0f; // 20fps
    if (streak == ShipStreak::ShipFire6 || streak == ShipStreak::ShipFire4 )
        return 1.0f / 24.0f; // 24fps
    else
        return 1.0f / 32.0f; // 32fps
}

int getSettingsForStreak(int streakType, float playerSpeed, float playerScale, float& fadeTimeOut, float& strokeWidthOut)
{
    float scaleMod = (playerScale != 1.0f) ? 0.5f : 1.0f;

    switch ((ShipStreak)streakType) {
        case ShipStreak::ShipFire2:
            if (playerSpeed == 0.7f) {
                fadeTimeOut = (scaleMod * 0.12f) * 0.6f;
                strokeWidthOut = scaleMod * 14.0f;
            }
            else if (playerSpeed == 0.9f) {
                fadeTimeOut = (scaleMod * 0.115f) * 0.6f;
                strokeWidthOut = scaleMod * 16.0f;
            }
            else if (playerSpeed == 1.1f) {
                fadeTimeOut = (scaleMod * 0.11f) * 0.6f;
                strokeWidthOut = scaleMod * 18.0f;
            }
            else if (playerSpeed == 1.3f) {
                fadeTimeOut = (scaleMod * 0.108f) * 0.6f;
                strokeWidthOut = scaleMod * 20.0f;
            }
            else if (playerSpeed == 1.6f) {
                fadeTimeOut = (scaleMod * 0.106f) * 0.6f;
                strokeWidthOut = scaleMod * 22.0f;
            }
            break;
        case ShipStreak::ShipFire3:
            if (playerSpeed == 0.7f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.9f;
                strokeWidthOut = (scaleMod * 12.0f) * 1.3f;
            }
            else if (playerSpeed == 0.9f) {
                fadeTimeOut = (scaleMod * 0.148f) * 0.9f;
                strokeWidthOut = (scaleMod * 14.0f) * 1.3f;
            }
            else if (playerSpeed == 1.1f) {
                fadeTimeOut = (scaleMod * 0.146f) * 0.9f;
                strokeWidthOut = (scaleMod * 16.0f) * 1.3f;
            }
            else if (playerSpeed == 1.3f) {
                fadeTimeOut = (scaleMod * 0.144f) * 0.9f;
                strokeWidthOut = (scaleMod * 18.0f) * 1.3f;
            }
            else if (playerSpeed == 1.6f) {
                fadeTimeOut = (scaleMod * 0.142f) * 0.9f;
                strokeWidthOut = (scaleMod * 22.0f) * 1.3f;
            }
            break;
        case ShipStreak::ShipFire4:
            if (playerSpeed == 0.7f) {
                fadeTimeOut = (scaleMod * 0.145f) * 0.7f;
                strokeWidthOut = (scaleMod * 12.0f) * 1.3f;
            }
            else if (playerSpeed == 0.9f) {
                fadeTimeOut = (scaleMod * 0.152f) * 0.7f;
                strokeWidthOut = (scaleMod * 14.0f) * 1.3f;
            }
            else if (playerSpeed == 1.1f) {
                fadeTimeOut = (scaleMod * 0.155f) * 0.7f;
                strokeWidthOut = (scaleMod * 16.0f) * 1.3f;
            }
            else if (playerSpeed == 1.3f) {
                fadeTimeOut = (scaleMod * 0.151f) * 0.7f;
                strokeWidthOut = (scaleMod * 18.0f) * 1.3f;
            }
            else if (playerSpeed == 1.6f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.7f;
                strokeWidthOut = (scaleMod * 22.0f) * 1.3f;
            }
            break;
        case ShipStreak::ShipFire5:
            if (playerSpeed == 0.7f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.6f;
                strokeWidthOut = (scaleMod * 12.0f) * 1.1f;
            }
            else if (playerSpeed == 0.9f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.6f;
                strokeWidthOut = (scaleMod * 14.0f) * 1.1f;
            }
            else if (playerSpeed == 1.1f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.6f;
                strokeWidthOut = (scaleMod * 15.0f) * 1.1f;
            }
            else if (playerSpeed == 1.3f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.6f;
                strokeWidthOut = (scaleMod * 16.0f) * 1.1f;
            }
            else if (playerSpeed == 1.6f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.6f;
                strokeWidthOut = (scaleMod * 17.0f) * 1.1f;
            }
            break;
        case ShipStreak::ShipFire6:
            if (playerSpeed == 0.7f) {
                fadeTimeOut = (scaleMod * 0.15f) * 0.6f;
                strokeWidthOut = (scaleMod * 12.0f) * 1.5f;
            }
            else if (playerSpeed == 0.9f) {
                fadeTimeOut = (scaleMod * 0.151f) * 0.6f;
                strokeWidthOut = (scaleMod * 14.0f) * 1.5f;
            }
            else if (playerSpeed == 1.1f) {
                fadeTimeOut = (scaleMod * 0.152f) * 0.6f;
                strokeWidthOut = (scaleMod * 15.0f) * 1.5f;
            }
            else if (playerSpeed == 1.3f) {
                fadeTimeOut = (scaleMod * 0.155f) * 0.6f;
                strokeWidthOut = (scaleMod * 16.0f) * 1.5f;
            }
            else if (playerSpeed == 1.6f) {
                fadeTimeOut = (scaleMod * 0.16f) * 0.6f;
                strokeWidthOut = (scaleMod * 18.0f) * 1.5f;
            }
            break;
    }

    if (playerSpeed == 0.7f)
    {
        fadeTimeOut *= 1.3f;
        strokeWidthOut *= 1.3f;
    }
    else if (playerSpeed == 0.9f)
    {
        fadeTimeOut *= 1.2f;
        strokeWidthOut *= 1.2f;
    }
    else if (playerSpeed == 1.1f)
    {
        fadeTimeOut *= 1.1f;
        strokeWidthOut *= 1.1f;
    }
    else if (playerSpeed == 1.3f)
    {
        fadeTimeOut *= 1.05f;
        strokeWidthOut *= 1.05f;
    }

    return streakType - 2; // ???
}

 
int getSettingsForStreak(int streakType, PlayerObject* player, float& fadeTimeOut, float& strokeWidthOut)
{
    return getSettingsForStreak(streakType, player->m_playerSpeed, player->m_vehicleSize, fadeTimeOut, strokeWidthOut);
}

void updateStreakSettings(CCMotionStreak* streak, int streakType, PlayerObject* player)
{
    float fadeTime = 0.0f;
    float strokeWidth = 0.0f;

    getSettingsForStreak(streakType, player, fadeTime, strokeWidth);
    
    streak->updateFade(fadeTime);
    streak->setStroke(strokeWidth);
}

float SquareDistance(float x1, float y1, float x2, float y2)
{
    return ((y2 - y1) * (y2 - y1)) + ((x2 - x1) * (x2 - x1));
}

void PlayerObject::togglePlatformerMode(bool platformerMode)
{
    m_isPlatformer = platformerMode;
}

void PlayerObject::addAllParticles()
{
	m_parentLayer->addChild(m_playerGroundParticles, 39);
	m_parentLayer->addChild(m_ufoClickParticles, 39);
	m_parentLayer->addChild(m_dashParticles, 39);
	m_parentLayer->addChild(m_robotBurstParticles, 39);
	m_parentLayer->addChild(m_trailingParticles, 39);
	m_parentLayer->addChild(m_shipClickParticles, 39);
	m_parentLayer->addChild(m_vehicleGroundParticles, 61);
	m_parentLayer->addChild(m_landParticles0, 61);
	m_parentLayer->addChild(m_landParticles1, 61);
	m_parentLayer->addChild(m_swingBurstParticles1, 39);
	m_parentLayer->addChild(m_swingBurstParticles2, 39);
}

void PlayerObject::removeAllParticles()
{
	for (int i = 0; i < m_particleSystems->count(); i++)
	{
		CCParticleSystem* particle = (CCParticleSystem*)(m_particleSystems->objectAtIndex(i));
		particle->resetSystem();
		particle->stopSystem();
		particle->removeFromParentAndCleanup(false);
	}
}

void PlayerObject::updateStreakBlend(bool blend)
{
	ccBlendFunc blendFunc;

    if (blend) {
        blendFunc.src = GL_SRC_ALPHA;
        blendFunc.dst = GL_ONE;
    } else {
		blendFunc.src = GL_SRC_ALPHA;
    	blendFunc.dst = GL_ONE_MINUS_SRC_ALPHA;
	}

    m_regularTrail->setBlendFunc(blendFunc);
    m_waveTrail->m_isSolid = !blend;
    m_waveTrail->setBlendFunc(blendFunc);
}

void PlayerObject::updateStreaks(float dt)
{
    if (m_shipStreak) m_shipStreak->update(dt);
}

/*
	 	
	This function sets the current player's vertical velocity
	with a rounding to the third decimal place. This function was added in update 2.2.
	
*/
void PlayerObject::setYVelocity(double velocity, int unused)
{
    double truncated = (int)velocity;

    if (velocity != truncated)
        velocity = truncated + round((velocity - truncated) * 1000.0f) / 1000.0f;

    m_yVelocity = velocity;
}

double PlayerObject::getYVelocity()
{
    return m_yVelocity;
}

void PlayerObject::addToYVelocity(double yVelocity, int unused)
{
    setYVelocity(yVelocity + m_yVelocity, unused);
}

double PlayerObject::getCurrentXVelocity()
{
	if (m_isPlatformer)
		return m_platformerXVelocity;
	else
		return m_playerSpeed * m_speedMultiplier;
}

void PlayerObject::updateSpecial(float dt)
{
    m_followPlayerYTimer += dt;
    if (m_followPlayerYTimer >= kFollowPlayerYStoreTimeInterval)
    {
        m_followPlayerYTimer -= kFollowPlayerYStoreTimeInterval;
        m_followPlayerYIndex++;
    }
    m_followPlayerYPositions[m_followPlayerYIndex % 200] = m_obPosition.y;
}

void PlayerObject::updateEffects(float dt)
{
	m_waveTrail->updateStroke(dt);
}

float PlayerObject::getOldPosition(float timeAgo)
{
    if (timeAgo <= 0.0f)
        return m_obPosition.y;

    int timeIndex = std::min((int)floorf(timeAgo / kFollowPlayerYStoreTimeInterval), 199);

    int index = m_followPlayerYIndex;
    if (timeIndex >= 0)
        index -= timeIndex;

    if (index < 0)
        index += 200;

    return m_followPlayerYPositions[index];
}

void PlayerObject::resetAllParticles()
{
	for (int i = 0; i < m_particleSystems->count(); i++) {
		CCParticleSystem* particle = (CCParticleSystem*)(m_particleSystems->objectAtIndex(i));
		particle->resetSystem();
		particle->stopSystem();
	}
}

void PlayerObject::stopParticles()
{
    deactivateParticle();
    m_trailingParticles->stopSystem();
    m_shipClickParticles->stopSystem();
    m_vehicleGroundParticles->stopSystem();
    m_robotBurstParticles->stopSystem();
}

void PlayerObject::incrementJumps()
{
	if (m_isInPlayLayer) {
		PL->incrementJumps();
		m_hasEverJumped = true;
	}
}

void PlayerObject::exitPlatformerAnimateJump()
{
	if (m_iconSprite->getActionByTag(kTagPlatformerJumpAnimation)) {
		m_iconSprite->stopActionByTag(kTagPlatformerJumpAnimation);
		m_iconSprite->stopActionByTag(kTagPlatformerJumpUnk);

		CCScaleTo* scaleAction = CCScaleTo::create(0.1f, 1.0f);
		CCEaseInOut* exitAnim = CCEaseInOut::create(scaleAction, 2.0f);

		exitAnim->setTag(kTagPlatformerJumpUnk);
		m_iconSprite->runAction(exitAnim);

		m_iconGlow->stopActionByTag(kTagPlatformerJumpAnimation);
		m_iconGlow->stopActionByTag(kTagPlatformerJumpUnk);

		CCScaleTo* scaleAction2 = CCScaleTo::create(0.1f, 1.0f);
		CCEaseInOut* exitAnim2 = CCEaseInOut::create(scaleAction2, 2.0f);

		exitAnim2->setTag(kTagPlatformerJumpUnk);
		m_iconGlow->runAction(exitAnim2);
	}
}

void PlayerObject::stopPlatformerJumpAnimation() {
    if (!m_isPlatformer)
        return;

    m_iconSprite->stopActionByTag(kTagPlatformerJumpAnimation);
    m_iconSprite->stopActionByTag(kTagPlatformerJumpUnk);
    m_iconSprite->setScale(1.0f);
    m_iconGlow->stopActionByTag(kTagPlatformerJumpAnimation);
    m_iconGlow->stopActionByTag(kTagPlatformerJumpUnk);
    m_iconGlow->setScale(1.0f);
}

/*
	 	
	Resets all rotation flags and freezes the player spin
	instantly.
	
*/
void PlayerObject::stopRotation(bool ground, int unused)
{
	m_isRotating = false;
	m_isBallRotating2 = false;
	m_ballRotationMultiplierActive = false;
	m_rotationSpeed = 0;
}

void PlayerObject::handlePlayerCommand(int command)
{
    if (command == kPlayerCommandStopSlide)
    {
        m_isAccelerating = false;
        m_affectedByForces = false;
    }
}

void PlayerObject::resetCollisionLog(bool full)
{
    m_collisionLogTop->removeAllObjects();
    m_collisionLogBottom->removeAllObjects();
    m_collisionLogLeft->removeAllObjects();
    m_collisionLogRight->removeAllObjects();

    if (full)
    {
        // Probably something like m_prevLastCollisionBottom/Top
        m_unk50C = -1;
        m_unk510 = -1;
    } else {
        m_unk50C = m_lastCollisionBottom;
        m_unk510 = m_lastCollisionTop;
    }
    m_lastCollisionBottom = -1;
    m_lastCollisionTop = -1;
    m_lastCollisionLeft = -1;
    m_lastCollisionRight = -1;
}

void PlayerObject::storeCollision(PlayerCollisionDirection direction, int id) {
    switch (direction)
    {
        case PlayerCollisionDirection::Top:
            if (id != m_lastCollisionTop) {
                m_lastCollisionTop = id;
                m_collisionLogTop->setObject(m_maybeLastGroundObject, id); // TODO: find more suitable name
            }
            break;
        case PlayerCollisionDirection::Bottom:
            if (id != m_lastCollisionBottom) {
                m_lastCollisionBottom = id;
                m_collisionLogBottom->setObject(m_maybeLastGroundObject, id);
            }
            break;
        case PlayerCollisionDirection::Left:
            if (id != m_lastCollisionLeft) {
                m_lastCollisionLeft = id;
                m_collisionLogLeft->setObject(m_maybeLastGroundObject, id);
            }
            break;
        case PlayerCollisionDirection::Right:
            if (id != m_lastCollisionRight) {
                m_lastCollisionRight = id;
                m_collisionLogRight->setObject(m_maybeLastGroundObject, id);
            }
            break;
    }
}

bool PlayerObject::testForMoving(float dt, GameObject* object)
{
    CCPoint lastPos = object->getLastPosition();
    CCPoint currPos = object->getRealPosition();
    
    if (currPos.x == lastPos.x && currPos.y == lastPos.y)
        return false;

    if ((!m_isUpsideDown && lastPos.y <= currPos.y) || // Object is moving down
        (m_isUpsideDown  && lastPos.y >= currPos.y)    // Object is moving up
    ) return false;

    // Proceed if the object is launching the player up

    float margin = dt * 5.0f;

    CCRect oRect = object->getObjectRect();
    oRect.size.height = oRect.size.height + margin;

    if (m_isUpsideDown)
        oRect.origin.y = oRect.origin.y - margin;

    if (getObjectRect().intersectsRect(oRect)) {
        this->m_collidedObject = object;
        return true;
    }

    return false;
}

bool PlayerObject::isBoostValid(float yVelocity)
{
	bool m_isGoingDownSlope = m_slopeFlipGravityRelated;

	if (m_isUpsideDown) {
		if (m_isCurrentSlopeTop || !m_isGoingDownSlope)
			return m_yVelocity > yVelocity;
	}
	else if (m_isCurrentSlopeTop && m_isGoingDownSlope)
		return m_yVelocity > yVelocity;
	
	return m_yVelocity < yVelocity;
}

/*
	This function calculates the final Y velocity that the
	player needs to launch when exiting a slope. If it
	detects that you've been on the slope for less than 0.1
	seconds, it uses the time you've been on the slope as a
	final multiplier, capped to a minimum of 0.4.
	
*/
float PlayerObject::getModifiedSlopeYVel()
{
    double timeOnSlope = m_totalTime - m_slopeStartTime;
    double boostMod = 1.0f;

    if (timeOnSlope < 0.1f) {
        boostMod = MAX(0.4f, timeOnSlope * 10.0f);
    }

    return m_slopeYVelocity * boostMod;
}

void PlayerObject::performSlideCheck()
{
    if (m_lastSlope && (m_isOnSlope || m_wasOnSlope) && !m_hitSlopeTop && !m_lastSlope->m_isGripSlope) {
        float slopeAngleDeg = fabsf(CC_RADIANS_TO_DEGREES(m_slopeAngle));
        if (slopeAngleDeg > 40.0f) {

            bool forceLeft = m_isSlopeUphillRelative;
            bool wasForceLeft = m_slopeForceLeft;
            bool wasForceRight = m_slopeForceRight;
            bool forceRight = m_isUpsideDown;

            if (m_isSlopeUphillRelative) {
                forceLeft = !m_isUpsideDown;
            }
            else {
                forceLeft = m_isUpsideDown;
                forceRight = !forceRight;
            }

            m_slopeForceRight = forceRight;
            m_slopeForceLeft = forceLeft;

            if (wasForceLeft != forceLeft || wasForceRight != forceRight)
                m_changedDirectionsTime = m_totalTime;

            m_lastPlatformerSlopeAngle = slopeAngleDeg;
            m_hasPlatformMomentum = true; // TODO
            // I'm keeping an eye on you...
        }
    }
    else {
        m_slopeForceLeft = false;
        m_slopeForceRight = false;
    }
}

/*
	This function was scrapped or had an unconditional early return.
*/
void PlayerObject::updateSlopeYVelocity(float yVelocity)
{

}

void PlayerObject::resetCollisionValues()
{
    m_collidedTopMinY = 0.0;
    m_collidedBottomMaxY = 0.0;
    m_collidedLeftMaxX = 0.0;
    m_collidedRightMinX = 0.0;
}

void PlayerObject::updateLastGroundObject(GameObject* object)
{
    if (!object)
        return;
    m_lastGroundObject = object;
    if (object->m_isDontBoostY)
        m_boostXTimer = 2;
    if (object->m_isDontBoostX)
        m_boostYTimer = 2;
}

void PlayerObject::updateCollideBottom(float y, GameObject* object)
{
    int uniqueId = 0;
    if (object)
        uniqueId = object->m_uniqueID;

    if (m_collidedBottomMaxY == 0)
        m_collidedBottomMaxY = y;
    else {
        if (m_isUpsideDown)
            m_collidedBottomMaxY = std::min(m_collidedBottomMaxY, (double)y);
        else
            m_collidedBottomMaxY = std::max(m_collidedBottomMaxY, (double)y);
    }

    if (uniqueId)
        storeCollision(PlayerCollisionDirection::Bottom, uniqueId);
}

void PlayerObject::updateCollideTop(float y, GameObject* object)
{
    int uniqueId = 0;
    if (object)
        uniqueId = object->m_uniqueID;

    if (m_collidedTopMinY == 0)
        m_collidedTopMinY = y;
    else {
        if (m_isUpsideDown)
            m_collidedTopMinY = std::max(m_collidedTopMinY, (double)y);
        else
            m_collidedTopMinY = std::min(m_collidedTopMinY, (double)y);
    }

    if (uniqueId)
        storeCollision(PlayerCollisionDirection::Top, uniqueId);
}

void PlayerObject::updateCollideLeft(float x, GameObject* object)
{
    int uniqueId = 0;
    if (object)
        uniqueId = object->m_uniqueID;

    if (m_collidedLeftMaxX == 0.0 || x > m_collidedLeftMaxX)
        m_collidedLeftMaxX = x;

    if (uniqueId)
    {
        storeCollision(PlayerCollisionDirection::Left, uniqueId);
        m_collidingWithLeft = object;
        m_collidingWithRight = NULL;
    }
}

void PlayerObject::updateCollideRight(float x, GameObject* object)
{
    int uniqueId = 0;
    if (object)
        uniqueId = object->m_uniqueID;

    if (m_collidedRightMinX == 0.0 || x < m_collidedRightMinX)
        m_collidedRightMinX = x;

    if (uniqueId)
    {
        storeCollision(PlayerCollisionDirection::Right, uniqueId);
        m_collidingWithRight = object;
        m_collidingWithLeft = NULL;
    }
}

void snapRotation360(float& rotation)
{
	if (rotation <= 180.0f) {
		if (rotation < -180.0f) {
			rotation += 360.0f;
		}
	}
	else {
		rotation -= 360.0f;
	}
}

/*
	Limits the dash angle in classic mode to ±70 degrees, preventing
	the player from shooting up into the world ceiling from a near-vertical
	dash ring.

*/
void PlayerObject::limitDashRotation(float& rotation)
{
	float limit = 70.0f;
    float offset = m_isSideways ? -90.0f : 0.0f;
    if (m_isGoingLeft) offset += 180.0f;

    if (offset != 0.0f) {
        rotation += offset;
        snapRotation360(rotation);
    }

    if (fabs(rotation) > 90.0f) {
        float baseRotation = (rotation <= 0.0f) ? -180.0f : 180.0f;
        rotation = baseRotation - rotation;
        snapRotation360(rotation);
    }

    if (rotation > limit)
		rotation = (rotation >= 180.0f) ? -limit : limit;
    else if (rotation < -limit)
		rotation = (rotation > -180.0f) ? -limit : limit;

    if (offset != 0.0f) {
        rotation -= offset;
        snapRotation360(rotation);
    }
}

 
void PlayerObject::updateDashAnimation()
{
    float frameDuration = (0.04f / m_playerSpeed) * (1.0f - fabsf(m_dashFireSprite->getRotation()) / 70.0 * 0.4f);
    float animProgress = m_totalTime / frameDuration;
    int frame = (int)floorf(animProgress) % 12 + 1;
    
    if (frame == m_dashFireFrame)
        return;

    m_dashFireFrame = frame;

    CCSprite* currentAnimFrame = (CCSprite*)m_dashFireSprite->getChildren()->objectAtIndex(0);

    CCString* dash = CCString::createWithFormat("playerDash2_%03d.png", frame);
    CCString* dashOutline = CCString::createWithFormat("playerDash2_outline_%03d.png", frame);

    if (dash->getCString())
    {
        m_dashFireSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(dash->getCString()));
        currentAnimFrame->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(dashOutline->getCString()));

        CCSize spriteSize = m_dashFireSprite->getContentSize();
        currentAnimFrame->setPosition(ccp(spriteSize.width * 0.5f, spriteSize.height * 0.5f));
    }
}

/*
	 	
	This function handles the player blink and ripple
	effects when respawning.
	
*/
void PlayerObject::playSpawnEffect()
{

	if (m_isBeingSpawnedByDualPortal) return;
	stopActionByTag(kTagPlayerBlink);

	float blinkDuration = 0.4f;
	unsigned int blinks = 4;

	CCSequence* blinkSequence = CCSequence::create(
        (CCFiniteTimeAction *)CCBlink::create(blinkDuration, blinks),
        CCShow::create(),
        NULL
    );

	blinkSequence->setTag(kTagPlayerBlink);
	runAction(blinkSequence);

	if (!GM->m_performanceMode) {

		for (int i = 0; i < 4; i++) {
			float rippleInterval = 0.1f;

			CCSequence* rippleSequence = CCSequence::create(
                (CCFiniteTimeAction *)CCDelayTime::create(i * rippleInterval),
                CCCallFunc::create(this, callfunc_selector(PlayerObject::spawnCircle)), 
                NULL
            );

			runAction(rippleSequence);	
		}
	}
}

void PlayerObject::spawnCircle2()
{
	if (!GM->m_performanceMode) {

		// Start radius: 5
		// End radius:   50
		// Duration:     0.3s
		// Fade in:      false
		CCCircleWave* circleEffect = CCCircleWave::create(5.0f, 50.0f, 0.3f, false);

		circleEffect->m_color.r = m_playerColor2.r;
		circleEffect->m_color.g = m_playerColor2.g;
		circleEffect->m_color.b = m_playerColor2.b;

		circleEffect->setPosition(getPosition());
		m_parentLayer->addChild(circleEffect, 0);
	}
}

void PlayerObject::spawnPortalCircle(ccColor3B color, float startRadius)
{
	if (
		m_isInPlayLayer &&
		!m_isRespawning &&
		!PL->m_skipArtReload &&
		!GM->m_performanceMode &&
		!m_lastEffectObjectPos.equals(CCPointZero) )
	{
		CCCircleWave* circleEffect = CCCircleWave::create(startRadius, 5.0f, 0.3f, true);
		circleEffect->m_color = color;
		circleEffect->setPosition(m_lastEffectObjectPos);

		if (m_lastEffectObject)
		{
			circleEffect->followObject(m_lastEffectObject, true);
			circleEffect->m_delegate = PL;
			PL->addCircle(circleEffect);
		}
		m_parentLayer->addChild(circleEffect, 0);
	}
}

void PlayerObject::spawnScaleCircle()
{
	if (!m_isRespawning && !PL->m_skipArtReload ) {
		if (!GM->m_performanceMode) {

			// Mini
			float startRadius = 50.0f;
			float endRadius = 2.0f;
			float duration = 0.25f;
			GLubyte r = 255;
			GLubyte g = 0;
			bool fadeIn = true;

			// Regular size
			if (m_vehicleSize == 1.0) {
				startRadius = 10.0f;
				endRadius = 40.0f;
				duration = 0.3f;
				r = 0;
				g = 255;
				fadeIn = false;
			}

			CCCircleWave* circleEffect = CCCircleWave::create(startRadius, endRadius, duration, fadeIn);
			
			circleEffect->m_color.r = r;
			circleEffect->m_color.g = g;
			circleEffect->m_color.b = 150;

			circleEffect->setPosition(getPosition());
			m_parentLayer->addChild(circleEffect, 0);

			circleEffect->followObject(this, true);
			circleEffect->m_delegate = PL;

			PL->addCircle(circleEffect);
		}
	}
}

void PlayerObject::spawnDualCircle()
{
	if (!m_isRespawning && !PL->m_skipArtReload) {
		if (!GM->m_performanceMode) {

			// Start radius: 50
			// End radius:   2
			// Duration:     0.25
			// Fade in:      true
			CCCircleWave* circleEffect = CCCircleWave::create(50.0f, 2.0f, 0.25f, true);

			circleEffect->m_color.r = m_playerColor1.r;
			circleEffect->m_color.g = m_playerColor1.g;
			circleEffect->m_color.b = m_playerColor1.b;
			
			circleEffect->setPosition(getPosition());
			m_parentLayer->addChild(circleEffect, 0);

			circleEffect->followObject(this, true);
			circleEffect->m_delegate = PL;

			PL->addCircle(circleEffect);
		}
	}
}

void PlayerObject::removePlacedCheckpoint()
{
    if (m_checkpointTimeout)
    {
        PL->removeCheckpoint(false);
        m_checkpointTimeout = false;
    }
}

bool PlayerObject::buttonDown(PlayerButton button)
{
    return button == PlayerButton::Jump && m_holdingJump;
}

/*
    Used to make the wave trail fade out when reversing or
    changing gameplay orientation.
*/
void PlayerObject::createFadeOutDartStreak()
{
    HardStreak* fadeOutStreak = m_waveTrail->createDuplicate();
    m_waveTrail->getParent()->addChild(fadeOutStreak, m_waveTrail->getZOrder());

    fadeOutStreak->setPosition(m_waveTrail->getPosition());
    fadeOutStreak->resumeStroke();
    fadeOutStreak->scheduleAutoUpdate();

    CCSequence* fadeSequence = CCSequence::create(
        CCFadeTo::create(0.5f, 0),
        CCCallFunc::create(fadeOutStreak, callfunc_selector(CCNode::removeMeAndCleanup))
        NULL
    );

    fadeOutStreak->runAction(fadeSequence);
}

void PlayerObject::gameEventTriggered(int gameEvent, int material)
{
	if (m_gameLayer)
		m_gameLayer->gameEventTriggered((GJGameEvent)gameEvent, material, m_uniqueID);
}

int PlayerObject::flipMod()
{
	return m_isUpsideDown ? -1 : 1;
}

/*
	Runs every frame when the player is colliding with a solid
	object. It determines if you're going off sync when climbing or
	descending a specific set of staircases to nudge you back towards
	the center of the block and prevent you from eventually falling off.
	
*/
void PlayerObject::checkSnapJumpToObject(GameObject *object)
{
    
    if (!object) return;

    GameObject* previousObject = m_objectSnappedTo;
    GameObject* currentObject = object;

    if (
		previousObject != NULL &&
		previousObject->m_uniqueID != currentObject->m_uniqueID &&
		previousObject->getType() == GameObjectType::Solid
	) {

		CCPoint prevPos = previousObject->getRealPosition();
		CCPoint currPos = currentObject->getRealPosition();
		
		float speed = m_playerSpeed;
		float playerScale = m_vehicleSize;

		float stepUpDist = 120.0f;
		float stepDownDist = 150.0f;
		float doubleStepUpDist = 90.0f;
		float tolerance = 1.0f;

		if (speed == 0.9f) {
			if (playerScale != 1.0f) stepUpDist = 90.0f;
		}
		else if (speed == 0.7f) {
			stepUpDist = 90.0f;
			stepDownDist = 120.0f;
			doubleStepUpDist = 60.0f;
		}
		else if (speed == 1.1f) {
			stepUpDist = 150.0f;
			stepDownDist = 195.0f;
			doubleStepUpDist = 120.0f;
			tolerance = 2.0f;
			if (playerScale != 1.0f) stepUpDist = 90.0f;
		}
		else if (speed == 1.3f) {
			stepUpDist = 180.0f;
			stepDownDist = 225.0f;
			doubleStepUpDist = 135.0f;
			tolerance = 2.0f;
			if (playerScale != 1.0f) stepUpDist = 90.0f;
		}

		bool isStepUp = fabs(currPos.x - (prevPos.x + stepUpDist)) <= tolerance &&
						fabs(currPos.y - (prevPos.y + flipMod() * 30.0f)) <= tolerance;

        bool isStepDown = fabs(currPos.x - (prevPos.x + stepDownDist)) <= tolerance &&
						  fabs(currPos.y - (prevPos.y - flipMod() * 30.0f)) <= tolerance;

        bool isDoubleStepUp = fabs(currPos.x - (prevPos.x + doubleStepUpDist)) <= tolerance &&
							  fabs(currPos.y - (prevPos.y + flipMod() * 60.0f)) <= tolerance;

		if (isStepUp || isStepDown || isDoubleStepUp) {

			float objX = object->getPosition().x;
			double finalX = objX + m_snapDistance;
			double playerX = getPosition().x;

			if (fabs(finalX - playerX) > (double)tolerance) {

				if (finalX <= playerX)
					finalX = playerX - (double)tolerance;
				else
					finalX = playerX + (double)tolerance;
			}

			setPosition(ccp(finalX, getPosition().y));			
		}
	}

    m_objectSnappedTo = object;
    m_snapDistance = getPosition().x - object->getPosition().x;
}

void PlayerObject::updateCollide(PlayerCollisionDirection direction, GameObject *object)
{
	float halfHeight = getObjectRect().size.height / 2;
	float halfWidth = getObjectRect().size.width / 2;

	switch (direction) { 
		case PlayerCollisionDirection::Top:
			updateCollideTop(getPosition().y + (halfHeight * flipMod()), object);
			break;
		case PlayerCollisionDirection::Bottom:
			updateCollideBottom(getPosition().y - (halfHeight * flipMod()), object);
			break;
		case PlayerCollisionDirection::Left:
			updateCollideLeft(getPosition().x - halfWidth, object);
			break;
		case PlayerCollisionDirection::Right:
			updateCollideRight(getPosition().x + halfWidth, object);
			break;
		default:
			break;
	}
}

/*
	 	
	Returns the movement direction as an integer.
	Does not account for external forces in Platformer mode.
	
*/
int PlayerObject::reverseMod()
{
	return m_isGoingLeft ? -1 : 1;
}

/*
	 	
	This function behaves as the standard rotation
	initiator for the Ball game mode. Once invoked,
	the new speed assigned to m_rotationSpeed will be
	picked up by updateRotation and the player will
	start spinning.
	
*/
void PlayerObject::runBallRotation(float speed)
{
	if (m_isDashing || m_isPlatformer) return;

	float duration = 1.0f;

	m_ballRotationMultiplierActive = speed != 1.0f;
	m_ballRotationMultiplier = speed;

	float scaleMod = (m_playerScale == 1.0f) ? 1.0f : 0.8f;
	float playerSpeed = m_playerSpeed;

	if (playerSpeed == 0.7f) {
		duration = 1.2405638f; // 311.5801 / 251.16
	}
	else if (playerSpeed == 1.1f) {
		duration = 0.80424345f; // 311.5801 / 387.4201
	}
	else if (playerSpeed == 1.3f) {
		duration = 0.6657693f; // 311.5801 / 468.0002
	}
	else if (playerSpeed == 1.6f) {
		duration = 0.5409375f; // 311.5801 / 576.0002
	}

	float finalSpeed = (flipMod() * 120.0f * reverseMod()) / (scaleMod * 0.2 * duration);
	m_rotationSpeed = finalSpeed;
	if (m_isSideways) m_rotationSpeed *= -1.0f;
	m_isRotating = true;
}

/*
	 	
	Alternate version of runBallRotation with slower
	rotation speed and inverted rotation direction. Called
	in the Ball game mode when you flip gravity or perform a
	ring jump.
	
*/
void PlayerObject::runBallRotation2()
{
	if (m_isDashing) return;

	float duration = 1.0f;
	float scaleMod = (m_playerScale == 1.0f) ? 1.0f : 0.8f;

	float playerSpeed = m_playerSpeed;
	if (playerSpeed == 0.7f) {
		duration = 1.2405638f; // 311.5801 / 251.16
	}
	else if (playerSpeed == 1.1f) {
		duration = 0.80424345f; // 311.5801 / 387.4201
	}
	else if (playerSpeed == 1.3f) {
		duration = 0.6657693f; // 311.5801 / 468.0002
	}
	else if (playerSpeed == 1.6f) {
		duration = 0.5409375f; // 311.5801 / 576.0002
	}

	m_isBallRotating2 = true;
	m_rotationSpeed = (flipMod() * -340.0f * reverseMod() * m_gravityMod) / (scaleMod * 0.8f * duration);
}

/*
	Returns true if the player is falling past a given threshold.
*/
bool PlayerObject::playerIsFalling(float yVelocity)
{
	return m_isUpsideDown ? -yVelocity < m_yVelocity : m_yVelocity < yVelocity;
}

/*
	Determines if the player is falling. Returns true if
	the player's vertical velocity is inferior (or superior if
	upside down) to double the current gravity value (usually around ~1.9).
	This is where to famous pre-2.2 upside-down physics are split,
	although sideways mode, Platformer, and Swing all bypass this
	and force the game to use the new physics.
*/
bool PlayerObject::playerIsFallingBugged()
{
    if (m_isSideways || m_isPlatformer || m_isSwing || m_fixGravityBug) {
		// Use new physics
        return playerIsFalling(m_gravity + m_gravity);
    }

	// Use legacy physics
    double gravity = m_isInDualMode ? -m_gravity : m_gravity;
	double threshold = gravity + gravity;

	return m_isUpsideDown ? (m_yVelocity > threshold) : (m_yVelocity < threshold);
}

bool PlayerObject::playerIsMovingUp()
{
    if (m_isUpsideDown)
        return m_yVelocity < 0;
    else
        return m_yVelocity > 0;
}

bool PlayerObject::canStickToGround()
{
    return !m_isShip && !m_isDart || !m_isJumpUnused;
}

bool PlayerObject::isFlying()
{
	return m_isShip || m_isBird || m_isDart || m_isSwing;
}

float PlayerObject::convertToClosestRotation(float rotation)
{
    if (!isFlying() && !m_isRobot && !m_isSpider && !m_isDashing)
    {
        float closest = rotation;
        int current = (int)getRotation() % 360;

        if (rotation < current) {
            while (true) {
                rotation += 90.0f;
                if (rotation >= current)
                    break;
                closest = rotation;
            }
        }
        else {
            while (true) {
                rotation -= 90.0f;
                if (rotation <= current)
                    break;
                closest = rotation;
            }
        }
        if (fabsf(current - rotation) >= fabsf(current - closest))
            return closest;
    }
    return rotation;
}

/*
	 	
	This function is what begins the continuous visual spin of
	the cube and ball game modes. It takes "speed" as a final modifier,
	as well as player scale, gravity direction, movement direction, and
	gravity scale.
	
*/
void PlayerObject::runNormalRotation(bool isNormalMode, float speed)
{
    bool isBall = !isFlying() && !m_isRobot && !m_isSpider;
    
    if (isNormalMode || (isBall && !m_isDashing && (!m_isPlatformer || m_holdingLeft || m_holdingRight || m_slopeForceLeft || m_slopeForceRight))) {

		m_isRotating = true;

		float rotationDuration = (m_playerScale != 1.0f) ? (20.0f / 60.0f) : (26.0f / 60.0f);
		int rotatedMod = m_isSideways ? -1 : 1;

        m_rotationSpeed = (180.0f * flipMod() * reverseMod() * rotatedMod * m_gravityMod * speed) / rotationDuration;
    }
}

/*
	Function overload with default parameters.
*/
void PlayerObject::runNormalRotation()
{
    runNormalRotation(false, 1.0f);
}

void PlayerObject::runRotateAction(bool ground, int unused)
{
    if (!m_isLocked && !m_isDashing)
    {
        stopRotation(ground, 22);
        if (m_isBall)
            runBallRotation(1.0f);
        else
            runNormalRotation();
    }
}

/*
    Applies to all four flying game modes (Ship, Wave, UFO, Swing),
    not just ship.
*/
void PlayerObject::updateShipRotation(float dt)
{
    if (m_isOnSlope || m_isDashing)
        return;

    CCPoint pos = getPosition();

    bool isFlyingMode = m_isBird || m_isShip || m_isSwing || m_isDart; // wow robtop

    float dx = isFlyingMode && m_isGoingLeft
                ? fabsf(pos.x -  m_lastPlayerPosition.x)
                : pos.x -  m_lastPlayerPosition.x;
    float dy = -(pos.y - m_lastPlayerPosition.y);

    if (m_isSideways) {
        dx = isFlyingMode && m_isGoingLeft
            ? fabsf(pos.y - m_lastPlayerPosition.y)
            : pos.y - m_lastPlayerPosition.y;

        dy = pos.x -  m_lastPlayerPosition.x;
    }

    if (SquareDistance(0, 0, dx, dy) < dt * 1.2f && (!m_isPlatformer || !m_isShip && !m_isBird))
        return;

    float angle = atan2(dy, dx);
    float currentRotation = getRotation();

    if (m_isBird)
        angle *= -0.4f;

    if (m_isCollidingWithSlope && isFlying())
        angle = 0.0f;

    if (isFlyingMode && m_isGoingLeft)
        angle = -angle;

    float radians = CC_DEGREES_TO_RADIANS(currentRotation);
    float speed = 0.0f;

    if (m_isBird) {

        if (m_isGoingLeft == m_isUpsideDown)
            angle = std::max(angle, -0.1f);
        else
            angle = std::min(angle, 0.1f);

        if (m_isPlatformer) {
            speed = 0.07f;

            if (fabs(m_platformerXVelocity) > 0.5f) {
                if (m_onGround)
                    angle = 0.0f;

            }
            else
                angle = 0.0f;
        }
        else speed = 0.07f;
    }
    else if (m_isDart) {
        speed = (m_playerScale != 1.0) ? 0.4f : 0.25f;
    }
    else if (!m_isPlatformer || !m_isShip) {
        speed = 0.15f;
    }
    else if (!m_holdingLeft
        && !m_holdingRight
        && !m_slopeForceLeft
        && !m_slopeForceRight)
    {
        speed = 0.06f;
        angle = 0;
    }
    else {
        // Jetpack rotation (platformer ship)

        float dirMod = (m_isUpsideDown == m_isSideways) ? 1.0f : -1.0f;
        float mod = reverseMod() * dirMod;

        angle = mod * CC_DEGREES_TO_RADIANS(30.0f);

        if (fabsf(mod * CC_DEGREES_TO_RADIANS(30.0f)) - fabsf(radians) < 0.1f)
        {
            angle = mod * CC_DEGREES_TO_RADIANS(45.0f);
            speed = 0.015f;
        }
        else
            speed = 0.07f;
    }

    if (m_isCollidingWithSlope && isFlying())
        speed *= 0.25f;

    dt = std::min(dt, speed * dt);

    setRotation(CC_RADIANS_TO_DEGREES(Slerp2D(radians, angle, dt)));
}

/*
	Use spherical lerp to smoothly face the target angle.
*/
void PlayerObject::updateRotation(float dt, float rotation)
{
    if (m_isDashing)
        return;
	
    float rotationRad = CC_DEGREES_TO_RADIANS(getRotation());
    float speed = m_playerSpeed * 0.175f;

    if (m_isShip)
        speed *= 0.5f;
    else if (!isFlying() && !m_isBall && m_onGround && !m_isOnSlope && !m_wasOnSlope)
        speed *= 3.0f;

	float t = std::min(dt, dt * speed);

	if (m_isPlatformer && isFlying() && m_isOnSlope && m_reverseTimer > 0)
		setRotation(rotation);
		// Instantly snap rotation when reversing direction on a slope
		// in Platformer UFO/Jetpack mode to prevent the vehicle from spinning
		// to face the other way. Pretty cool
	else
		setRotation(CC_RADIANS_TO_DEGREES(Slerp2D(rotationRad, CC_DEGREES_TO_RADIANS(rotation), t)));
}

/*
	 	
	This function runs every frame that the player is
	riding a slope's edge. It makes the player smoothly
	face the angle of the slope, or reset rotation entirely
	if you're in platformer mode and are undergoing a force from
	gravity on a slope greater than 80 degrees, presumably for the Robot.
	
*/
void PlayerObject::updateSlopeRotation(float dt)
{
	float targetSlopeAngle = m_slopeRotation;
	float rotationDegrees = convertToClosestRotation(CC_RADIANS_TO_DEGREES(targetSlopeAngle));

	bool forcedByGravity = m_slopeForceLeft || m_slopeForceRight;

	if (m_isPlatformer && m_lastPlatformerSlopeAngle > 80.0f && forcedByGravity) {
		rotationDegrees = 0.0f;
	}

	updateRotation(dt, rotationDegrees);
}

/*
	Per-tick rotation update loop for the player, handles all game modes.
*/
void PlayerObject::updateRotation(float dt)
{
    if (m_isLocked || m_isDashing)
        return;

    if (!m_isBall) {

        if (m_isOnSlope)
            updateSlopeRotation(dt);

        else if (isFlying())
            updateShipRotation(dt);

        else if ( 
		    !m_isBall
          && m_onGround
          && !playerIsFalling(-0.25f)
          && !m_isOnSlope
          && !m_wasOnSlope)
        {
            if (!m_isPlatformer || !m_isRotating) {
				stopRotation(false, 2);
				updateRotation(dt, convertToClosestRotation(0.0f));			
			}
        }

        else if ((m_isRobot || m_isSpider) && !m_isOnSlope && !m_wasOnSlope) {
            updateRotation(dt * 0.5f, 0.0f);
        }
    }
	
    if (m_rotationSpeed != 0.0f) {
		float multiplier = (m_ballRotationMultiplierActive && m_isBall)
			? m_ballRotationMultiplier
			: 1.0f;

        setRotation(getRotation() + (((dt / 60.0f) * m_rotationSpeed) * multiplier));
    }
}

GameObjectType PlayerObject::getActiveMode()
{
    if (isFlying())
        return GameObjectType::ShipPortal;
    if (m_isBall)
        return GameObjectType::BallPortal;
    if (m_isSpider)
        return GameObjectType::SpiderPortal;
    return GameObjectType::CubePortal;
}

void PlayerObject::disableSwingFire()
{
    m_swingFireMiddle->setVisible(false);
    m_swingFireMiddle->stopAllActions();
    m_swingFireBottom->setVisible(false);
    m_swingFireBottom->stopAllActions();
    m_swingFireTop->setVisible(false);
    m_swingFireTop->stopAllActions();
    m_swingBurstParticles1->stopSystem();
    m_swingBurstParticles2->stopSystem();
}

bool PlayerObject::levelFlipping()
{
	if (m_isInPlayLayer) {

		float levelFlipProgress = PL->m_gameState.m_levelFlipping;
		return levelFlipProgress != 0.0f &&
				levelFlipProgress != 1.0f;
	}

	return false;
}

void PlayerObject::resetStreak()
{
	if (!levelFlipping())
	{
		m_regularTrail->reset();
		m_regularTrail->setPosition(getPosition() + ccp(-5.0f, 0.0f));

		m_waveTrail->reset();
		m_waveTrail->setOpacity(255);
		m_waveTrail->stopAllActions();
		m_waveTrail->setPosition(getPosition());
	}
}

void PlayerObject::playBurstEffect()
{
    if (!levelFlipping() && !m_isHidden) {
		m_ufoClickParticles->resumeSystem();
		stopActionByTag(kTagBirdParticles);

		CCSequence* effectSequence = CCSequence::create(
            CCDelayTime::create(0.12f),
            CCCallFunc::create(this, callfunc_selector(PlayerObject::stopBurstEffect)),
            NULL
        );

		effectSequence->setTag(kTagBirdParticles);
		runAction(effectSequence);
    }
}

bool PlayerObject::isInNormalMode()
{
	return !isFlying() && !m_isBall && !m_isRobot && !m_isSpider;
}

void PlayerObject::animatePlatformerJump(float scale) {
    if (
        m_holdingLeft || m_holdingRight ||
        m_slopeForceLeft || m_slopeForceRight ||
        !isInNormalMode()
    ) {
        return;
    }

    scale *= 1.35f;

    for (int iconTarget = 0; iconTarget < 2; iconTarget++) {
        int rot = fabsf(getRotation());

        float scaleX1, scaleY1;
        float scaleX2, scaleY2;

        if ((rot >= 46 && rot <= 134) || (rot >= 226 && rot < 315)) {
            scaleX1 = scale;
            scaleY1 = 0.8f;
            scaleX2 = 0.9f;
            scaleY2 = 1.1f;
        } else { // X and Y values flipped
            scaleX1 = 0.8f;
            scaleY1 = scale;
            scaleX2 = 1.1f;
            scaleY2 = 0.9f;
        }

        CCSequence* seq = CCSequence::create(
            CCEaseInOut::create(CCScaleTo::create(0.1f  / m_gravityMod, scaleX1, scaleY1), 2.0f),
            CCEaseInOut::create(CCScaleTo::create(0.25f / m_gravityMod, scaleX2, scaleY2), 2.0f),
            CCEaseInOut::create(CCScaleTo::create(0.15f / m_gravityMod, 1.0f, 1.0f), 2.0f),
            NULL
        );

        seq->setTag(kTagPlatformerJumpAnimation);

        if (iconTarget == 0)
            m_iconSprite->runAction(seq);
        else
            m_iconGlow->runAction(seq);
    }
}

/*
    Depending on whether the player is upsideDown or
    sideways. It flips/rotates the players icon and
    also flips/rotates the gravity, angle and posVar of
    that certain particles from the player.
    
    This usually only gets called if the player changes
    gravity (sideways as well) or changes gamemode.
*/
void PlayerObject::updatePlayerArt()
{
    m_mainLayer->setScaleX(reverseMod());
    
    float playerScaleY = 1.0f;
    
    if (!m_isSwing && !m_isBall && !isInNormalMode())
        playerScaleY = flipMod() * (m_isSideways ? -1.0f : 1.0f);
    
    m_mainLayer->setScaleY(playerScaleY);
    m_mainLayer->setRotation(m_isSideways ? -90.0f : 0.0f);

    float upwardAngle = m_isSideways
        ? m_isUpsideDown ? 180.0f : 0.0f
        : 90 * flipMod();
    
    m_playerGroundParticles->setAngle(upwardAngle);
    m_trailingParticles->setAngle(upwardAngle);
    m_shipClickParticles->setAngle(upwardAngle);

    CCPoint gravity = ccp(0.0f, -300 * flipMod());
    if (m_isSideways) CC_SWAP(gravity.y, gravity.x, float)
    
    m_playerGroundParticles->setGravity(gravity);
    m_trailingParticles->setGravity(gravity);
    m_shipClickParticles->setGravity(gravity);

    CCPoint posVar = ccp(0.0f, 2.0f);
    if (m_isSideways) CC_SWAP(posVar.y, posVar.x, float)

    m_trailingParticles->setPosVar(posVar);
    m_shipClickParticles->setPosVar(posVar);

    float forwardDownAngle = m_isSideways
        ? m_isUpsideDown ? 60.0f : 240.0f
        : 330 * flipMod();
    
    m_ufoClickParticles->setAngle(forwardDownAngle);
    m_robotBurstParticles->setAngle(forwardDownAngle);

    posVar = ccp(5.0f, 1.0f);
    if (m_isSideways) CC_SWAP(posVar.y, posVar.x, float)

    m_ufoClickParticles->setPosVar(posVar);
    m_robotBurstParticles->setPosVar(posVar);

    posVar = ccp(5.0f, 1.0f);

    if (m_isRobot || m_isSpider)
        posVar = ccp(15.0f, 0.0f);

    if (m_isSideways) CC_SWAP(posVar.y, posVar.x, float)

    m_playerGroundParticles->setPosVar(posVar);
}

void PlayerObject::rotateGameplayOnly(bool sideways)
{
    m_isSideways = sideways;
    updatePlayerArt();
}

bool PlayerObject::isInBasicMode()
{
	return !isFlying() && !m_isBall && !m_isSpider;
}

bool PlayerObject::destroyFromHitHead()
{
    if (isFlying() || m_isBall || m_isSpider)
        return false;
	
    return m_stateHitHead <= 0;
}

void PlayerObject::setSecondColor(const ccColor3B& color)
{
	m_iconSpriteSecondary->setColor(color);
	m_vehicleSpriteSecondary->setColor(color);
	m_robotSprite->updateColor02(color);
	m_spiderSprite->updateColor02(color);
}

void PlayerObject::flashPlayer(float flashDuration, float flashDelay, ccColor3B mainColor, ccColor3B secondColor)
{
    m_flashMainColor = mainColor;
    m_flashSecondColor = secondColor;

    setColor(m_flashMainColor);
    setSecondColor(m_flashSecondColor);

    m_flashTime = m_totalTime;
    m_flashDuration = flashDuration;
    m_flashDelay = flashDelay;
}

void PlayerObject::playSpiderDashEffect(CCPoint from, CCPoint to)
{
    if (m_isInPlayLayer && !m_isHidden) {

        from.x += reverseMod() * 7.5f;
        to.x += reverseMod() * 7.5f;

        if (!GM->m_performanceMode) {
            to.x += 6.0f;

            CCCircleWave* ripple1 = CCCircleWave::create((m_playerScale * 10.0f) * 1.3f, 1.0f, 0.15f, false, false);

            ccColor3B color1 = m_swapColors ? m_playerColor1 : m_playerColor2;

            ripple1->m_color.r = color1.r;
            ripple1->m_color.g = color1.g;
            ripple1->m_color.b = color1.b;

            ripple1->setPosition(from);
            m_parentLayer->addChild(ripple1, 0);
            ripple1->m_delegate = PL;

            PL->addCircle(ripple1);
            ripple1->m_opacityMod = 0.42000002f;

            CCCircleWave* ripple2 = CCCircleWave::create((m_playerScale * 20.0f) * 1.3f, 2.0f, 0.25f, false, false);

            ccColor3B color2 = m_swapColors ? m_playerColor1 : m_playerColor2;

            ripple2->m_color.r = color2.r;
            ripple2->m_color.g = color2.g;
            ripple2->m_color.b = color2.b;

            ripple2->setPosition(to);
            m_parentLayer->addChild(ripple2, 0);
            ripple2->m_delegate = PL;

            PL->addCircle(ripple2);
            ripple2->m_opacityMod = 0.84000003f;

            CCCircleWave* ripple3 = CCCircleWave::create(m_playerScale * 10.0f, (m_playerScale * 30.0f) * 1.5f, 0.25f, false, false);

            ccColor3B color3 = m_swapColors ? m_playerColor1 : m_playerColor2;

            ripple3->m_color.r = color3.r;
            ripple3->m_color.g = color3.g;
            ripple3->m_color.b = color3.b;

            ripple3->setPosition(to);
            m_parentLayer->addChild(ripple3, 0);
            ripple3->m_delegate = PL;

            GM->m_playLayer->addCircle(ripple3);
            ripple3->m_circleMode = CircleMode::Outline;
        }

        flashPlayer(0.3f, 0.05f, ccWHITE, ccWHITE);

        m_spiderSprite->stopActionByTag(kTagScaleSpider);
        m_spiderSprite->setScale(0.4f);

        CCEaseElasticOut* elasticScaleEffect = CCEaseElasticOut::create(
            CCScaleTo::create(0.45f, 1.0f),
            0.35f
        );

        elasticScaleEffect->setTag(kTagScaleSpider);
        m_spiderSprite->runAction(elasticScaleEffect);

        if (m_isInPlayLayer) {

            CCSprite* dashSprite = CCSprite::createWithSpriteFrameName("spiderDash_002.png");

            float dashSpriteRotation = !m_isUpsideDown
                ? m_isSideways ? 0.0f : -90.0f
                : m_isSideways ? 180.0f : 90.0f;

            dashSprite->setRotation(dashSpriteRotation);

            PL->m_objectLayer->addChild(dashSprite, 40);

            dashSprite->setBlendFunc({GL_SRC_ALPHA, GL_ONE});

            float fromY = m_isSideways ? from.x : from.y;
            float toY = m_isSideways ? to.x : to.y;
            dashSprite->setScaleX((fabsf(fromY - toY) + 30.0f) / dashSprite->getContentSize().width);

            float effectX = from.x;
            float effectY = from.y + ((to.y - from.y) * 0.5f);
            
            if (m_isSideways) {
                effectY = from.y;
                effectX = from.x + ((to.x - from.x) * 0.5f);
            }

            dashSprite->setPosition(ccp(effectX, effectY));
            dashSprite->setColor(m_swapColors ? m_playerColor1 : m_playerColor2);

            CCArray* frames = CCArray::create();

            for (int i = 1; i < 9; i++) {
                CCString* name = CCString::createWithFormat("spiderDash_%03d.png", i);
                frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(name->getCString()));
            }

            dashSprite->runAction(CCSequence::create(
                CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, 0.04f)),
                CCCallFunc::create(dashSprite, callfunc_selector(CCNode::removeMeAndCleanup)),
                NULL
            ));
        }
    }

    if (!m_isHidden && (!m_isSpider || !m_isPlatformer))
        m_playerGroundParticles->resetSystem();
}

ccColor3B PlayerObject::getSecondColor()
{
    return m_iconSpriteSecondary->getColor();
}

void PlayerObject::enableCustomGlowColor(const cocos2d::ccColor3B& color)
{
    m_hasCustomGlowColor = true;
    m_glowColor = color;
}

void PlayerObject::disableCustomGlowColor()
{
    m_hasCustomGlowColor = false;
}

void PlayerObject::updatePlayerSpriteExtra(std::string frameName)
{
    CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName.c_str());
    if (frame)
    {
        m_iconSpriteWhitener->setDisplayFrame(frame);
        m_iconSpriteWhitener->setVisible(true);
        m_iconSpriteWhitener->setPosition(m_iconSprite->getContentSize() * 0.5f);
    } else
        m_iconSpriteWhitener->setVisible(false);
}

void PlayerObject::updateShipSpriteExtra(std::string frameName) {
    CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName.c_str());
    if (frame)
    {
        m_vehicleSpriteWhitener->setDisplayFrame(frame);
        m_vehicleSpriteWhitener->setVisible(true);
        m_vehicleSpriteWhitener->setPosition(m_iconSprite->getContentSize() * 0.5f);
    } else
        m_vehicleSpriteWhitener->setVisible(false);
}

void PlayerObject::toggleGhostEffect(GhostType type)
{
    if (m_ghostType != type) {
        m_ghostType = type;

        if (m_ghostTrail) {
            m_ghostTrail->stopTrail();
            m_ghostTrail = NULL;
        }
        if (m_ghostType == GhostType::Enabled) {
            ccColor3B iconColor = m_iconSprite->getColor();

			if (iconColor.r == 0 && iconColor.g == 0 && iconColor.b == 0) {
				GhostTrailEffect* effect = GhostTrailEffect::create();
                m_ghostTrail = effect;
                m_ghostTrail->m_playerObject = this;
                m_ghostTrail->m_playerScale = m_vehicleSize;

                m_ghostTrail->m_opacity = 200.0f;
                m_ghostTrail->m_color = ccBLACK;

                m_ghostTrail->runWithTarget(m_iconSprite, 0.05f, 0.4f, 0.0f, 0.6f, false);
			}
			else {
				GhostTrailEffect* effect = GhostTrailEffect::create();
                m_ghostTrail = effect;
                m_ghostTrail->m_playerObject = this;
                m_ghostTrail->doBlendAdditive();
                m_ghostTrail->m_playerScale = m_vehicleSize;

                m_ghostTrail->m_opacity = 200.0;
                m_ghostTrail->m_color = m_playerColor1;

                m_ghostTrail->runWithTarget(m_iconSprite, 0.05f, 0.4f, 0.0f, 0.6f, false);
			}

            m_ghostTrail->m_objectLayer = PL->m_objectLayer;
            PL->m_objectLayer->addChild(m_ghostTrail);
        }
    }
}

/*
	Spawns the expanding circle effect upon touching
	a jump pad.
*/
void PlayerObject::playBumpEffect(int objectType, GameObject *player)
{
	if (GM->m_performanceMode || !m_isInPlayLayer)
		return;


	GameObjectType type = (GameObjectType)objectType;
	ccColor3B effectColor;

	float startRadius = (m_playerScale >= 1.0f && type == GameObjectType::RedJumpPad)
						? 12.0f
						: 10.0f;

	CCCircleWave* bumpEffect = CCCircleWave::create(startRadius, 40.0f, 0.25f, false);

	if      (type == GameObjectType::SpiderPad)   effectColor = ccc3(255, 50, 255); // pink
	else if (type == GameObjectType::PinkJumpPad) effectColor = ccc3(255, 0, 255);  // magenta
	else if (type == GameObjectType::GravityPad)  effectColor = ccc3(0, 255, 255);  // cyan
	else                                          effectColor = ccc3(255, 200, 0);  // yellow

	bumpEffect->m_color = effectColor;
	bumpEffect->setPosition(m_lastEffectObjectPos);

	if (m_lastEffectObject) {
		bumpEffect->followObject(m_lastEffectObject, true);
		bumpEffect->m_delegate = PL;
		PL->addCircle(bumpEffect);
	}

	m_parentLayer->addChild(bumpEffect, 0);
}

/*
	 	
	This function acts as a wrapper around addToYVelocity.
	It existed before update 2.2, while setYVelocity and
	addToYVelocity did not.
	
*/
void PlayerObject::pushPlayer(float yVelocity)
{
    addToYVelocity(yVelocity, 0);
}

void PlayerObject::updatePlayerForce(CCPoint velocity, bool additive)
{
    m_isVelocityUncapped = true;

    double vel = velocity.y;
    
    if (additive)
        vel += m_yVelocity;
    
    m_yVelocity = vel;

    if (m_isPlatformer)
    {
        double xVelocity = velocity.x;
        
        if (additive)
            xVelocity += m_platformerXVelocity;
        
        m_platformerXVelocity = xVelocity;
        m_affectedByForces = true;
    }
}

void PlayerObject::updateStaticForce(float rotation, float staticForce, bool additive)
{
    if (staticForce != 0.0 || additive) {

        CCPoint vector = ccpForAngle(CC_DEGREES_TO_RADIANS(rotation));
        float length = vector.getLength();

        if (length > 0) {
            CCPoint velocity = vector * (staticForce / length);

            if ( m_isSideways )
            {
                float y = velocity.y;
                velocity.y = velocity.x;
                velocity.x = y;
            }

            updatePlayerForce(velocity, additive);
        }
    }
    else {
        m_isVelocityUncapped = false;
        m_yVelocity = 0.0;

        if ( m_isPlatformer ) {
            m_platformerXVelocity = 0.0;
            m_affectedByForces = false;
        }
    }
}

void PlayerObject::fadeOutStreak2(float duration)
{
    if (!m_waveTrail->getActionByTag(kTagFadeOutStreak))
    {
        CCSequence* fadeSequence = CCSequence::create(
            CCFadeOut::create(duration),
            CCCallFunc::create(m_waveTrail, callfunc_selector(HardStreak::stopStroke)),
            NULL
        );

        fadeSequence->setTag(kTagFadeOutStreak);
        m_waveTrail->runAction(fadeSequence);
    }
}

void PlayerObject::deactivateStreak(bool stop)
{
    if (!m_alwaysShowStreak || stop)
        m_regularTrail->stopStroke();

    if (m_fadeOutStreak) {
        m_fadeOutStreak = false;
		float duration = m_isInPlayLayer ? 0.2f : 0.6f;
        this->fadeOutStreak2(duration);
    }
}

void levelWillFlip()
{
    m_trailingParticles->setLife(m_trailingParticleLife * 0.3f);
    deactivateStreak(true);
}

void PlayerObject::stopStreak2()
{
	m_waveTrail->stopActionByTag(kTagFadeOutStreak);
	m_waveTrail->setOpacity(0);
	m_waveTrail->stopStroke();
}

void PlayerObject::activateStreak()
{
    if (!levelFlipping() && !GM->m_editorEnabled && !m_isHidden)
    {
        m_fadeOutStreak = true;
        m_regularTrail->resumeStroke();

        if (m_isDart) {
            m_waveTrail->m_currentPoint = getPosition();
            m_waveTrail->stopAllActions();
            m_waveTrail->setOpacity(255);
            m_waveTrail->resumeStroke();
        }
    }
}

/*
	Returns true if the time since the last gravity
	switch is less than the given time.
*/
bool PlayerObject::isSafeFlip(float flipTime)
{
    return m_lastFlipTime != 0.0 &&
		   m_totalTime - m_lastFlipTime < (double)flipTime;
}

bool PlayerObject::isSafeSpiderFlip(float flipTime)
{
    return m_lastSpiderFlipTime != 0.0 && (m_totalTime - m_lastSpiderFlipTime) < flipTime;
}

/*
	Returns true if the time since the game mode
	change is less than the given time.
*/
bool PlayerObject::isSafeMode(float changeTime)
{
    return m_gameModeChangedTime != 0.0 &&
		   m_totalTime - m_gameModeChangedTime < (double)changeTime;
}

bool PlayerObject::isSafeHeadTest()
{
    return isSafeFlip(0.2f) || isSafeMode(0.2f) || m_stateHitHead > 0;
}

/*
	 	
	Cancels vertical velocity, resets grounded state
	and physically prevents the player from jumping.
	
*/
void PlayerObject::pushDown()
{
    setYVelocity(0.0f, 0);
	m_onGround = false;
	m_canJump = false;
}

/*
    No call sites for this function. It's unused.
*/
void PlayerObject::specialGroundHit()
{
    setYVelocity(double(-5 * flipMod()), 47);

    if (!m_isBall && !isFlying())
        stopRotation(false, 21);

    m_specialGroundHit = true;
}

void PlayerObject::updatePlayerScale()
{
    m_actionManager->stopInternalAction(6);
    setScaleX(playerScale);
    setScaleY(playerScale);
}

void PlayerObject::resetPlayerIcon()
{
    stopPlatformerJumpAnimation();
    m_width = 30.0f;
    m_height = 30.0f;
    m_unkAngle1 = 30.0f; // TODO: rename!!!
    
    runRotateAction(false, 5);

    m_iconSprite->setScale(1.0f);
    m_iconSprite->setPosition(CCPointZero);
    m_vehicleSprite->setVisible(false);
    m_birdVehicle->setVisible(false);

    updatePlayerGlow();

    m_trailingParticles->stopSystem();
    m_shipClickParticles->stopSystem();
    m_vehicleGroundParticles->stopSystem();

    m_trailingParticles->setStartColor(ccc4f(1.0f, 0.39215687f, 0.0f, 1.0f));
    m_trailingParticles->setEndColor(ccc4f(1.0f, 0.0f, 0.0f, 1.0f));

    if (m_disableStreakTint)
        m_regularTrail->setColor(ccWHITE);
    else
        m_regularTrail->setColor(m_playerColor2);

    deactivateStreak(false);
    if (m_shipStreak)
        m_shipStreak->setVisible(false);

    updatePlayerScale();
}

void PlayerObject::placeStreakPoint()
{
    if ( !m_isRespawning
      && m_isDart
      && !m_isLocked
      && m_fadeOutStreak
      && !levelFlipping())
    {
        m_waveTrail->addPoint(getPosition() + ccp(0, 30));
    }

    m_justPlacedStreak = false; // TODO might need a rename
}

void PlayerObject::toggleVisibility(bool visible)
{
    if (m_isHidden == visible) {
        if (!visible)
            stopActionByTag(11); // TODO: find name for macro
		
        m_isHidden = !visible;
        setVisible(visible);

        if (visible) {
            if (isFlying()) {
                resetStreak();
                activateStreak();
                m_trailingParticles->resetSystem();

                if (m_isDart) placeStreakPoint();
                else if (m_isShip && !m_isPlatformer) {
                    if (m_shipStreak)
                        m_shipStreak->setVisible(true);
                }
            }
            else if (m_alwaysShowStreak) {
                resetStreak();
                activateStreak();
            }
        }
        else {
            deactivateStreak(true);

            if (m_shipStreak)
                m_shipStreak->setVisible(false);

            resetAllParticles();
        }
    }
}

void levelFlipFinished()
{
    m_trailingParticles->setLife(m_trailingParticleLife);

    if (!isFlying()) {
        if (m_alwaysShowStreak) {
            resetStreak();
            activateStreak();
        }
    }
    else {
        resetStreak();
        activateStreak();

        if (m_isDart) {
            placeStreakPoint();
        }
    }
}

void PlayerObject::doReversePlayer(bool reverse)
{
    bool directionChanged = m_isGoingLeft != reverse;
    m_isGoingLeft = reverse;

    if (directionChanged)
        m_reverseTimer = 2; // Reversed flag lasts two game ticks

    float sidewaysMod = m_isSideways ? -1.0f : 1.0f;
    float reverseMod = this->reverseMod();

    if (directionChanged && m_isDart)
        createFadeOutDartStreak();

    m_vehicleGroundParticles = m_vehicleGroundParticles;
    m_waveTrail->m_isFlipped = reverse;

    m_vehicleGroundParticles->setScaleX(reverseMod * sidewaysMod);

    updatePlayerGlow();
    updatePlayerArt();

    if (m_fadeOutStreak && m_isDart && directionChanged) {
        m_waveTrail->reset();
        placeStreakPoint();
    }
    
    if (m_isBall)
        runRotateAction(true, 1);
}

/*
    Only for jump rings/pads with the "Reverse" option enabled.
    Not for the reverse trigger or platformer mode.
*/
void PlayerObject::reversePlayer(EffectGameObject* object)
{

    if (!m_isPlatformer) {
        if (object && m_reverseSync) {

            // "object" is the jump ring/pad that reversed us
            CCPoint orbPosition = object->getRealPosition();
            CCPoint playerPos   = this->getPosition();

            CCPoint diff = orbPosition - (playerPos + ccp(m_reverseSyncOffset, m_reverseSyncOffset));

            float x = !m_isSideways ? diff.x : diff.y;

            m_reverseSyncOffset += x + x;
        }
        doReversePlayer(!m_isGoingLeft);
    }
}

void PlayerObject::playerTeleported()
{
    m_onGround = false;
    m_lastGroundedPos = CCPointZero;
    placeStreakPoint();
}

bool PlayerObject::usingWallLimitedMode()
{
    return isFlying() || m_isBall || m_isSpider;
}

void PlayerObject::updateCheckpointMode(bool enable)
{
    m_quickCheckpointMode = enable;
}

void PlayerObject::removePendingCheckpoint()
{
    if (m_pendingCheckpoint)
    {
        GameObject* object = m_pendingCheckpoint->getObject();
        object->removeGlow();
        object->removeMeAndCleanup();
        m_pendingCheckpoint->release();
        m_pendingCheckpoint = NULL;
    }
}

void PlayerObject::updateJumpVariables()
{
    m_holdingJumpReleaseDelayed = m_holdingJump;
    m_canRingJump = m_isJumpUnused;
    m_touchedRing = false;
    m_touchedCustomRing = false;
    m_touchedTeleportRing = false;
    m_maybeTouchedBreakableBlock = false; // TODO: Find better name
}

/*
	In version 1.0, this used to be a function that logged gravity,
	movement speed, and jump velocity using CCLog. RobTop
	used this to tune his physics constants before emptying it in a
	later version.
*/
void PlayerObject::logValues()
{
    // CCLog("Gravity: %f, xVel: %f, Jump: %f", m_gravity, m_speedMultiplier, m_yStart);
}

void PlayerObject::gravityUp()
{
    m_gravity += 0.001f;
    logValues();
}

void PlayerObject::gravityDown()
{
    m_gravity -= 0.001f;
    logValues();
}

void PlayerObject::speedUp()
{
    m_speedMultiplier += 0.005;
    logValues();
}

void PlayerObject::speedDown()
{
    m_speedMultiplier -= 0.005;
    logValues();
}

void PlayerObject::yStartUp()
{
    m_yStart += 0.01f;
    logValues();
}

void PlayerObject::yStartDown()
{
    m_yStart -= 0.01f;
    logValues();
}

void PlayerObject::updateSwingFire()
{
    CCParticleSystemQuad* burstParticles1 = m_swingBurstParticles1;
    CCParticleSystemQuad* burstParticles2 = m_swingBurstParticles2;
    PlayerFireBoostSprite* fireBottom = m_swingFireBottom;
    PlayerFireBoostSprite* fireTop = m_swingFireTop;

    if (m_isSideways != m_isUpsideDown) {
        fireTop = m_swingFireBottom;
        fireBottom = m_swingFireTop;
        burstParticles1 = m_swingBurstParticles2;
        burstParticles2 = m_swingBurstParticles1;
    }

    fireTop->animateFireIn();
    burstParticles2->resumeSystem();
    fireBottom->animateFireOut();
    burstParticles1->stopSystem();
}

void PlayerObject::flipGravity(bool flip, bool noEffects)
{
    if (m_isUpsideDown != flip) {

        placeStreakPoint();
        m_isUpsideDown = flip;

        if (m_gameLayer) {
			GJGameEvent event = flip ? GJGameEvent::GravityInverted : GJGameEvent::GravityRestored;
            gameEventTriggered((int)event, 0);
        }

        m_lastFlipTime = m_totalTime;
        m_collidedBottomMaxY = 0.0;
        m_collidedTopMinY = 0.0;
        m_hasLandedSinceGravityFlip = false;

        if (m_wasOnSlope || m_isOnSlope)
            m_isGoingDownSlope = !m_isGoingDownSlope;
		
        resetCollisionLog(true);

        if (!m_isRespawning) {
            m_yVelocity *= 0.5;

            if (!noEffects) {
				ccColor3B effectColor = flip
					? ccc3(255, 200, 0)
					: ccc3(0, 150, 255);

                spawnPortalCircle(effectColor, 45.0f);
            }
        }
        updatePlayerScale();
        updatePlayerArt();

        if (!m_isBall
          && PL
          && !PL->m_freezeStartCamera
          && !m_isDart
          && !m_isRespawning)
        {
            m_shouldTryPlacingCheckpoint = 1;
            activateStreak();
        }

        m_lastGroundedPos = m_lastEffectObjectPos;
        m_canJump = false;

        if (m_isBall) {
            stopRotation(true, 6);
            runBallRotation2();
        }
        else if (m_isSwing) {
            updateSwingFire();
        }
    }
}

void PlayerObject::hardFlipGravity()
{
    flipGravity(!m_isUpsideDown, true);
    setYVelocity(-2 * flipMod(), 42);
}

void PlayerObject::didHitHead()
{
	if (m_flipBlockTimer > 0)
	{
		hardFlipGravity();
		m_isJumping = true;
		m_onGround = false;

		if (m_noAutoJumpTimer > 0)
		{
			m_canJump = false;
			m_isJumpUnused = false;
			m_holdingJump = false;
		}
	}
}

void PlayerObject::updateInternalActions(float dt)
{
    m_actionManager->updateInternalActions(dt, false);
}

void PlayerObject::updateDashArt()
{
    if (!m_isDashing)
        return;

    m_iconSprite->stopActionByTag(kTagDashRotate);
    m_iconGlow->stopActionByTag(kTagDashRotate);

    m_iconSprite->setRotation(0);
    m_iconGlow->setRotation(0);

    
    float dashRingRotation = (!m_isSideways ? 0.0f : 90.0f) - m_dashAngle;

    if (m_isGoingLeft)
        dashRingRotation += 180.0;

    // setRotation(0 - angle) ensures the starting player angle matches the orb's rotation
    setRotation(dashRingRotation);

    m_dashFireSprite->stopAllActions();

    if (m_isShip){
        m_dashFireSprite->setPosition(ccp(0, 2.0f));
        m_dashFireSprite->setScaleX(1.0f);
		m_dashFireSprite->setScaleY(0.85f);
    }
    else if (m_isBird) {
        m_dashFireSprite->setPosition(ccp(0, 0));
        m_dashFireSprite->setScaleX(0.95f);
		m_dashFireSprite->setScaleY(0.9f);
    }
    else if (m_isRobot) {
        m_dashFireSprite->setPosition(ccp(1.0f, 0));
        m_dashFireSprite->setScaleX(0.9f);
        m_dashFireSprite->setScaleY(0.85f);
        m_robotSprite->runAnimation("fall_loop");
    }
    else if (m_isSpider) {
        m_dashFireSprite->setPosition(ccp(1.0f, 0));
        m_dashFireSprite->setScaleX(0.95f);
        m_dashFireSprite->setScaleY(0.8f);
        m_spiderSprite->runAnimation("fall_loop");
    }
    else {
        m_dashFireSprite->setPosition(ccp(0, 0));
        m_dashFireSprite->setScaleX(0.9f);
        m_dashFireSprite->setScaleY(0.8f);
    }
    
    if (!isFlying() && !m_isRobot && !m_isSpider) {

        // Start spinning the icon sprite when dashing

        m_iconSprite->setScale(0.9f);
        m_iconGlow->setScale(0.9f);

        float dir = (m_isSideways == m_isUpsideDown) ? 1.0f : -1.0f;
        float baseRotateSpeed = 288.0f;

        float deltaAngle = dir * baseRotateSpeed * m_gravityMod;

        if (m_isPlatformer) {

            // 5.770002f is the player's global speed multiplier at 1x speed.
            // See updateTimeMod.
            float kTimeModNormal = 5.770002f;
            
            float maxSpeed = 3.0f;
            float min = 0.3f;
            float max = 2.0f;

            float dashLength = ccp(m_dashX, m_dashY).getLength();
            float normalizedSpeed = std::min(dashLength / (maxSpeed * kTimeModNormal), 1.0f);

            float mod = (normalizedSpeed * (max - min)) + min; // lerp

            deltaAngle *= mod;
        }

        // Final player dash spin: 960 degrees/sec in classic mode under normal conditions
        CCRotateBy* iconRotate = CCRotateBy::create(0.3f, deltaAngle);
        CCRepeatForever* iconDashSpin = CCRepeatForever::create(iconRotate);
        iconDashSpin->setTag(kTagDashRotate);
        m_iconSprite->runAction(iconDashSpin);

        CCRotateBy* glowRotate = CCRotateBy::create(0.3f, deltaAngle);
        CCRepeatForever* glowDashSpin = CCRepeatForever::create(glowRotate);
        glowDashSpin->setTag(kTagDashRotate);
        m_iconGlow->runAction(glowDashSpin);
    }
}

/*
	 	
	This feature is part of the "Redirect Dash" option in the
	Edit Special menu for teleport portals. In platformer mode,
	enabling this setting will cause the angle of the player to
	adapt to the second teleport portal's rotation if dashing into it,
	as well as reversing the player's direction if needed.
	
*/
void PlayerObject::redirectDash(float rotation)
{
	if (!m_isDashing) return;

	CCPoint dashPos = ccp(m_dashX, m_dashY);
    float originalAngle = atan2f(dashPos.y, dashPos.x);
    float direction = convertToClosestDirection(CC_DEGREES_TO_RADIANS(rotation) - originalAngle, M_PI);

    if (direction != 0.0f) {
        float cosDir = cosf(direction);
        float sinDir = sinf(direction);
        dashPos = ccp(cosDir * dashPos.x - sinDir * dashPos.y, sinDir * dashPos.x + cosDir * dashPos.y);
    }

	float dashAngle = atan2f(dashPos.y, dashPos.x);
	int newAngle = -CC_RADIANS_TO_DEGREES(dashAngle);

	newAngle = (newAngle + m_isSideways ? -90.0f : 0.0f) % 360;
	if (newAngle < 0) newAngle += 360;
	if (m_isSideways) CC_SWAP(dashPos.y, dashPos.x, float);

	m_dashAngle = -newAngle;
	m_dashX = dashPos.x;
	m_dashY = dashPos.y;

	if (m_dashX < 0.0) {
		doReversePlayer(!m_isSideways);
	}
	else if (m_dashX > 0.0) {
		doReversePlayer(m_isSideways);
	}

    updateDashArt();
}

void PlayerObject::startDashing(DashRingObject* object)
{
    if (m_isDashing)
        return;

    m_isDashing = true;
    m_lastLandTime = 0;

    stopRotation(false, 3);

    if (m_isPlatformer && isInNormalMode())
        stopPlatformerJumpAnimation();

    if (!m_isDart)
        deactivateStreak(false);

    m_dashFireSprite->setVisible(true);

    float finalDashAngle = m_dashAngle;

    if (!object) {
        m_hasNoEffects = false;
    }
    else {
        m_dashRing = object;
        m_hasNoEffects = object->m_hasNoEffects;
        m_dashStartTime = m_totalTime;

        finalDashAngle = -object->m_startRotationX;
        float ringRot = object->getObjectRotation();

        if (object->isFlipX())
            ringRot += 180.0f;

        if (fabs(object->getRotationX() - object->getRotationY()) > 179.0f)
            ringRot += 180.0f;

        finalDashAngle = fmod(-ringRot, 360.0);
        snapRotation360(finalDashAngle);

        if (!m_isPlatformer)
            limitDashRotation(finalDashAngle);

        CCPoint dashVector = ccpForAngle(CC_DEGREES_TO_RADIANS(finalDashAngle));
        float speedMod = m_isPlatformer ? object->m_dashSpeed * 5.770002f : 1.0f;
        // 5.770002f is the player's global speed multiplier at 1x speed. See updateTimeMod.

        CCPoint dashPos = dashVector * speedMod;

        if (m_isSideways) CC_SWAP(dashPos.y, dashPos.x, float)

        m_dashX = dashPos.x;
        m_dashY = dashPos.y;

        if (!m_isPlatformer) {
            m_dashY = dashPos.y / fabsf(dashPos.x);
            m_dashX = fabs(m_dashY);
        }
        else if (dashPos.x < 0) {
            doReversePlayer(true);
        }
        else if (dashPos.x > 0) {
            doReversePlayer(false);
        }

        m_dashAngle = finalDashAngle;        
    }

    updateDashArt();
    m_dashFireSprite->stopAllActions();

    // Dash sprite startup animation begins here

    float finalScale = m_dashFireSprite->getScaleX() * 1.1f;

    m_dashFireSprite->setScaleX(0.3f);
    m_dashFireSprite->setScaleY(0.2f);

    CCScaleTo* dashScaleEffect1 = CCScaleTo::create(0.1f, finalScale * 0.9f);
    CCEaseInOut* dashScaleEase1 = CCEaseInOut::create(dashScaleEffect1, 2.0f);

    CCScaleTo* dashScaleEffect2 = CCScaleTo::create(0.1f, finalScale);
    CCEaseInOut* dashScaleEase2 = CCEaseInOut::create(dashScaleEffect2, 2.0f);

    CCSequence* dashScaleSequence = CCSequence::create(dashScaleEase1, dashScaleEase2, NULL);
    m_dashFireSprite->runAction(dashScaleSequence);

    m_dashParticles->resumeSystem();

    ccColor3B dashFireColor = m_switchDashFireColor ? m_playerColor1 : m_playerColor2;

    if (object && m_isInPlayLayer && !m_hasNoEffects) {

        // Play the dash boom effect on the orb if effects are enabled

        CCSprite* dashBoomSprite = CCSprite::createWithSpriteFrameName("playerDash2_boom2_001.png");
        PL->m_objectLayer->addChild(dashBoomSprite, 40);

        dashBoomSprite->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
        dashBoomSprite->setRotation(finalDashAngle * -1);
        dashBoomSprite->setScale(1.2f);
        dashBoomSprite->setPosition(object->getRealPosition());
        dashBoomSprite->setColor(ccc3(255, 255, 255));

        CCArray* frames = CCArray::create();
        for (int i = 1; i <= 9; i++) {
            CCString* frameName = CCString::createWithFormat("playerDash2_boom2_%03d.png", i);
            CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName->getCString());
            frames->addObject(frame);
        }

        CCAnimation* dashBoomAnim = CCAnimation::createWithSpriteFrames(frames, 0.05f);
        CCAnimate* dashBoomAnimate = CCAnimate::create(dashBoomAnim);

        CCCallFunc* removeCall = CCCallFunc::create(dashBoomSprite, callfunc_selector(CCNode::removeMeAndCleanup));
        CCSequence* dashBoomSequence = CCSequence::create(dashBoomAnimate, removeCall, NULL);

        dashBoomSprite->runAction(dashBoomSequence);

        CCDelayTime* fadeOutDelay = CCDelayTime::create(0.2f);
        CCFadeOut* fadeOutAction = CCFadeOut::create(0.3f);
        CCSequence* fadeOutSequence = CCSequence::create(fadeOutDelay, fadeOutAction, NULL);

        dashBoomSprite->runAction(fadeOutSequence);

        int greenDashRingId = 1704;
        
        ccColor3B tint = object->m_objectID == greenDashRingId
            ? ccc3(0, 255, 0)
            : ccc3(255, 0, 255);

        CCTintTo* tintAction = CCTintTo::create(0.3f, tint.r, tint.g, tint.b);
        dashBoomSprite->runAction(tintAction);

        flashPlayer(0.2f, 0.1f, ccc3(255, 255, 255), ccc3(255, 255, 255));

        m_dashFireSprite->setColor(ccc3(255, 255, 255));

        CCDelayTime* fireTintDelay = CCDelayTime::create(0.1f);
        CCTintTo* fireTintAction = CCTintTo::create(
            0.2f,
            dashFireColor.r,
            dashFireColor.g,
            dashFireColor.b
        );
        CCSequence* fireTintSequence = CCSequence::create(fireTintDelay, fireTintAction, NULL);
        m_dashFireSprite->runAction(fireTintSequence);
    }

    m_lastGroundedPos = CCPointZero;

    if (m_gameLayer)
        gameEventTriggered((int)GJGameEvent::DashStart, 0);
}

void PlayerObject::rotateGameplay(int moveDirection, int groundDirection, bool editVelocity, float velocityModX, float velocityModY, bool overrideVelocity, bool dontSlide)
{
    bool wasUpsideDown = m_isUpsideDown;
    bool wasSideways   = m_isSideways;
    bool wasGoingLeft  = m_isGoingLeft;

    m_isSideways = moveDirection >= 3 && moveDirection <= 4;
    flipGravity(moveDirection == 4 || moveDirection == 1, true);

    if (m_isPlatformer)
        doReversePlayer(m_isGoingLeft);
    else
        doReversePlayer(groundDirection >= 2 && groundDirection <= 3);

    updatePlayerArt();

    if (m_isSideways != wasSideways) {
        if (m_isGoingLeft == wasGoingLeft && m_isDart) {
            createFadeOutDartStreak();
            if (m_fadeOutStreak) {
                m_waveTrail->reset();
                placeStreakPoint();
            }
        }

        if (m_vehicleGroundParticles->isActive())
            m_vehicleGroundParticles->resetSystem();
        
        resetCollisionLog(true);
        
        CCPoint velocity = ccp(getCurrentXVelocity(), m_yVelocity);

        if (editVelocity) {
            if (!overrideVelocity) {
                velocityModX *= velocity.x;
                velocityModY *= velocity.y;
            }
            velocity.x = velocityModX;
            velocity.y = velocityModY;
        }
        else {
            CC_SWAP(velocity.x, velocity.y, float);
        }

        updatePlayerForce(velocity, false);
        m_isJumping = true;
        playerTeleported();

        if (dontSlide)
            handlePlayerCommand(kPlayerCommandStopSlide);

        if (isInNormalMode() && !m_isRotating)
            runRotateAction(false, 4);

        if (m_isDashing)
            CC_SWAP(m_dashX, m_dashY, float);
    }

    if (m_isDashing && (m_isUpsideDown != wasUpsideDown || m_isSideways != wasSideways || m_isGoingLeft != wasGoingLeft)) {
        if (m_isGoingLeft != wasGoingLeft) {
            if (m_isSideways != wasSideways)
                m_dashAngle += 180.0f;

            if (m_dashAngle <= 0.0f)
                m_dashAngle = -180.0f - m_dashAngle;
            else
                m_dashAngle = 180.0f - m_dashAngle;
        }

        if (m_dashAngle > 180.0f)
            m_dashAngle -= 360.0f;
        else if (m_dashAngle < -180.0f)
            m_dashAngle += 360.0f;

        updateDashArt();
    }
}

void PlayerObject::modeDidChange()
{
    updatePlayerArt();
    updateDashArt();
}

void PlayerObject::playingEndEffect()
{
    if (m_isSpider)
        m_spiderSprite->tweenToAnimation("fall_loop", 0.4);
}

void PlayerObject::propellPlayer(float yVelocity, bool noEffects, int objectType)
{
    m_isJumping = true;
    m_onGround = false;
    m_canJump = false;
    m_isOnSlope = false;
    m_wasOnSlope = false;
    m_shouldTryPlacingCheckpoint = true;

	float scaleMod = (m_playerScale == 1.0f) ? 1.0f : 0.8f;
	
    setYVelocity((yVelocity * 16.0f * flipMod()) * scaleMod, 44);

    if (m_isBall || m_isSpider || m_isSwing)
        m_yVelocity *= 0.6f;
	
    runRotateAction(false, 7);

    if (!noEffects)
        playBumpEffect(objectType, NULL);

    if (m_isRobot)
        m_robotSprite->runAnimation("jump_start");
    else if (m_isSpider)
        m_spiderSprite->runAnimation("fall_loop");

    activateStreak();
    m_lastGroundedPos = getPosition();
}

void PlayerObject::boostPlayer(float yVelocity)
{
    m_isJumping = true;
    m_onGround = false;
    m_canJump = false;
    m_shouldTryPlacingCheckpoint = true;
    m_isVelocityUncapped = true;

    setYVelocity(yVelocity, 0);

    if (!m_isDashing) {
        if (isInNormalMode()) { // Cube
			stopRotation(false, 0);
			float duration = (m_playerScale == 1.0f) ? (40.0f / 60.0f) : (52.0f / 60.0f);

			m_rotationSpeed = flipMod() * -180.0f / duration;
			m_isRotating = true;
        }
        else if (m_isSpider) {
			m_spiderSprite->tweenToAnimation("fall_loop", 0.1f);		
		}
    }
    
	m_lastGroundedPos = getPosition();
}

void PlayerObject::updatePlayerFrame(int frameNumber)
{
    int frame = 0;
    if (frameNumber >= 0) {
        frame = MIN(frameNumber, kMaxPlayerFrame);
        m_maybeSavedPlayerFrame = frame; // TODO: find name
    }

    GM->loadIcon(frame, (int)IconType::Cube, m_iconRequestID);

    const char* primaryName   = CCString::createWithFormat("player_%02d_001.png", frame)->getCString();
    const char* secondaryName = CCString::createWithFormat("player_%02d_2_001.png", frame)->getCString();
    const char* iconGlowName  = CCString::createWithFormat("player_%02d_glow_001.png", frame)->getCString();

    m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(primaryName));
    m_iconSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondaryName));
    m_iconGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconGlowName));

    m_iconSpriteSecondary->setPosition(m_iconSprite->getContentSize() * 0.5f);

    updatePlayerSpriteExtra(CCString::createWithFormat("player_%02d_extra_001.png", frame)->getCString());
}

void PlayerObject::updatePlayerRollFrame(int frameNumber)
{
    int frame = 0;
    if (frameNumber >= 0)
        frame = MIN(frameNumber, kMaxRollFrame);

    GM->loadIcon(frame, (int)IconType::Ball, m_iconRequestID);

    const char* primaryName   = CCString::createWithFormat("player_ball_%02d_001.png", frame)->getCString();
    const char* secondaryName = CCString::createWithFormat("player_ball_%02d_2_001.png", frame)->getCString();
    const char* iconGlowName  = CCString::createWithFormat("player_ball_%02d_glow_001.png", frame)->getCString();

    m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(primaryName));
    m_iconSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondaryName));
    m_iconGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconGlowName));

    m_iconSpriteSecondary->setPosition(m_iconSprite->getContentSize() * 0.5f);

    updatePlayerSpriteExtra(CCString::createWithFormat("player_ball_%02d_extra_001.png", frame)->getCString());
}

void PlayerObject::updatePlayerSwingFrame(int frameNumber)
{
    int frame = MIN(MAX(frameNumber, 1), kMaxSwingFrame);

    GM->loadIcon(frame, (int)IconType::Swing, m_iconRequestID);

    const char* primaryName   = CCString::createWithFormat("swing_%02d_001.png", frame)->getCString();
    const char* secondaryName = CCString::createWithFormat("swing_%02d_2_001.png", frame)->getCString();
    const char* iconGlowName  = CCString::createWithFormat("swing_%02d_glow_001.png", frame)->getCString();

    m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(primaryName));
    m_iconSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondaryName));
    m_iconGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconGlowName));

    m_iconSpriteSecondary->setPosition(m_iconSprite->getContentSize() * 0.5f);

    updatePlayerSpriteExtra(CCString::createWithFormat("swing_%02d_extra_001.png", frame)->getCString());
}

void PlayerObject::updatePlayerDartFrame(int frameNumber)
{
    int frame = MIN(MAX(frameNumber, 1), kMaxDartFrame);

    GM->loadIcon(frame, (int)IconType::Wave, m_iconRequestID);

    const char* primaryName    = CCString::createWithFormat("dart_%02d_001.png", frame)->getCString();
    const char* secondaryName    = CCString::createWithFormat("dart_%02d_2_001.png", frame)->getCString();
    const char* iconGlowName = CCString::createWithFormat("dart_%02d_glow_001.png", frame)->getCString();

    m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(primaryName));
    m_iconSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondaryName));
    m_iconGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconGlowName));

    m_iconSpriteSecondary->setPosition(m_iconSprite->getContentSize() * 0.5f);

    updatePlayerSpriteExtra(CCString::createWithFormat("dart_%02d_extra_001.png", frame)->getCString());
}

void PlayerObject::updatePlayerShipFrame(int frameNumber)
{
    int frame = MIN(MAX(frameNumber, 1), kMaxShipFrame);

    GM->loadIcon(frame, (int)IconType::Ship, m_iconRequestID);

    const char* primaryName   = CCString::createWithFormat("ship_%02d_001.png", frame)->getCString();
    const char* secondaryName = CCString::createWithFormat("ship_%02d_2_001.png", frame)->getCString();
    const char* iconGlowName  = CCString::createWithFormat("ship_%02d_glow_001.png", frame)->getCString();

    m_vehicleSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(primaryName));
    m_vehicleSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondaryName));
    m_vehicleGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconGlowName));

    m_vehicleSpriteSecondary->setPosition(m_vehicleSprite->getContentSize() * 0.5f);

    updatePlayerSpriteExtra(CCString::createWithFormat("ship_%02d_extra_001.png", frame)->getCString());
}

void PlayerObject::updatePlayerJetpackFrame(int frameNumber)
{
    int frame = MIN(MAX(frameNumber, 1), kMaxJetpackFrame);

    GM->loadIcon(frame, (int)IconType::Jetpack, m_iconRequestID);

    const char* primaryName    = CCString::createWithFormat("jetpack_%02d_001.png", frame)->getCString();
    const char* secondaryName    = CCString::createWithFormat("jetpack_%02d_2_001.png", frame)->getCString();
    const char* iconGlowName = CCString::createWithFormat("jetpack_%02d_glow_001.png", frame)->getCString();

    m_vehicleSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(primaryName));
    m_vehicleSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondaryName));
    m_vehicleGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconGlowName));

    m_vehicleSpriteSecondary->setPosition(m_vehicleSprite->getContentSize() * 0.5f);

    updatePlayerSpriteExtra(CCString::createWithFormat("jetpack_%02d_extra_001.png", frame)->getCString());
}

void PlayerObject::updatePlayerBirdFrame(int frameNumber)
{
    int frame = MIN(MAX(frameNumber, 1), kMaxBirdFrame);

    GM->loadIcon(frame, (int)IconType::Ufo, m_iconRequestID);

    const char* primaryName   = CCString::createWithFormat("bird_%02d_001.png", frame)->getCString();
    const char* secondaryName = CCString::createWithFormat("bird_%02d_2_001.png", frame)->getCString();
    const char* tertiaryName  = CCString::createWithFormat("bird_%02d_3_001.png", frame)->getCString();
    const char* iconGlowName  = CCString::createWithFormat("bird_%02d_glow_001.png", frame)->getCString();

    m_vehicleSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(primaryName));
    m_vehicleSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondaryName));
    m_birdVehicle->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(tertiaryName));
    m_vehicleGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconGlowName));

    m_vehicleSpriteSecondary->setPosition(m_vehicleSprite->getContentSize() * 0.5f);

    updatePlayerSpriteExtra(CCString::createWithFormat("bird_%02d_extra_001.png", frame)->getCString());
}

void PlayerObject::playDynamicSpiderRun()
{
    if (m_isDashing) return;

    if (m_playerSpeed <= 0.9f) {
        m_spiderSprite->runAnimation("walk");
    }
    else if (m_playerSpeed <= 1.1f) {
        m_spiderSprite->runAnimation("run");
        
        if (m_spiderSprite->m_animationManager->m_currentAnimation == "walk")
            m_spiderSprite->m_animationManager->offsetCurrentAnimation(0.1f);
    }
    else {
        const char* anim = m_spiderAnimation2Enabled ? "run2" : "run";
        m_spiderSprite->runAnimation(anim);

        if (m_spiderSprite->m_animationManager->m_currentAnimation == "walk")
            m_spiderSprite->m_animationManager->offsetCurrentAnimation(0.1f);
    }
}

// idk what to name this
void PlayerObject::stopDashing()
{
    if (!m_isDashing)
        return;

    m_isDashing = false;
    m_lastLandTime = 0.0;

    if (m_isPlatformer && m_dashRing) {
        updatePlayerForce(ccp(m_dashX, m_dashY) * m_dashRing->m_endBoost, false);
        if (m_dashRing->m_stopSlide)
            handlePlayerCommand(kPlayerCommandStopSlide);
    }

    m_dashRing = NULL;
    m_dashFireSprite->setVisible(false);

    if (m_isInPlayLayer && !m_isRespawning) {
        CCSprite* dashEffect = CCSprite::createWithSpriteFrameName("playerDash2_001.png");
        dashEffect->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
        PL->m_objectLayer->addChild(dashEffect, 40);

        CCSprite* dashEffectOutline = CCSprite::createWithSpriteFrameName("playerDash2_outline_001.png");
        dashEffect->addChild(dashEffectOutline, 1);
        dashEffectOutline->setPosition(dashEffect->getScaledContentSize() * 0.5f);
        dashEffectOutline->setOpacity(150);

        dashEffect->setPosition(getPosition() + m_dashFireSprite->getPosition());
        dashEffect->setScaleX(m_dashFireSprite->getScaleX() * m_playerScale);
        dashEffect->setScaleY(m_dashFireSprite->getScaleY() * m_playerScale);
        dashEffect->setColor(m_dashFireSprite->getColor());
        dashEffect->setRotation(-m_dashAngle);
        
        CCSequence* sequence = CCSequence::create(
            CCScaleTo::create(0.2f, dashEffect->getScaleX() * 0.2f, dashEffect->getScaleY() * 0.2f),
            CCCallFunc::create(dashEffect, callfunc_selector(CCSprite::removeMeAndCleanup)),
            NULL
        );

        dashEffect->runAction(sequence);

        dashEffect->runAction(CCMoveBy::create(0.2f, ccp(-20.0f, 0.0f)));
        dashEffect->runAction(CCFadeTo::create(0.2f, 0));
        dashEffectOutline->runAction(CCFadeTo::create(0.2f, 0));
    }

    m_dashParticles->stopSystem();

    if (!isFlying() && !m_isRobot && !m_isSpider) {
        float iconSpriteRotation = m_iconSprite->getRotation();

        m_iconSprite->setScale(1.0f);
        m_iconSprite->stopAllActions();
        m_iconSprite->setRotation(0.0f);

        m_iconGlow->setScale(1.0f);
        m_iconGlow->stopAllActions();
        m_iconGlow->setRotation(0.0f);

        setRotation(iconSpriteRotation);

        if (m_isPlatformer) {
            float length = CCPoint(m_dashX, m_dashY).getLength();
            float rotationSpeed;
            
            if (length > kMaxDashLength)
                rotationSpeed = 2.0f;
            else
                rotationSpeed = length / kMaxDashLength * 1.5f + 0.5f;
            
            runNormalRotation(true, rotationSpeed);
        }
    }

    if (m_isBall && m_isPlatformer)
        stopRotation(false, 5);
    if (m_isBall)
        runBallRotation(1.0f);

    if (m_onGround) {
        if (m_isRobot)
            m_robotSprite->runAnimation(m_currentRobotAnimation);
        else if (m_isSpider)
            playDynamicSpiderRun();
    }

    if (m_gameLayer)
        gameEventTriggered((int)GJGameEvent::DashStop, 0);
}

void PlayerObject::playerDestroyed(bool noEffects)
{
    if (m_isDart)
        fadeOutStreak2(0.2f);

    stopDashing();

    m_isDead = true;

    stopRotation(1, 5);
    stopParticles();

    m_lastPosition = getPosition();

    if (m_robotFire) {
        m_robotFire->stopAllActions();
        m_robotFire->setVisible(0);
    }
	
    toggleGhostEffect(GhostType::Disabled);
    disableSwingFire();

    if (!m_isInPlayLayer || noEffects || m_isHidden)
        setOpacity(0);
    else
        playDeathEffect();
}

void PlayerObject::hitGround(GameObject* object, bool noParticle)
{
    m_groundObjectMaterial = object ? object->m_objectMaterial : 0;
    m_isOnIce = false;

    double relativeYVelocity = m_yVelocity * flipMod();

    if (m_gameLayer && !m_isDart) {

        // trigger game events based on landing force

        if      (playerIsFalling(-14.0f)) gameEventTriggered((int)GJGameEvent::HardLanding, m_groundObjectMaterial);
        else if (playerIsFalling(-8.0f))  gameEventTriggered((int)GJGameEvent::NormalLanding, m_groundObjectMaterial);
        else if (playerIsFalling(-4.0f))  gameEventTriggered((int)GJGameEvent::SoftLanding, m_groundObjectMaterial);
        else if (playerIsFalling(-1.0f)) {
            GJGameEvent event = m_onGround ? GJGameEvent::TinyLanding : GJGameEvent::FeatherLanding;
            gameEventTriggered(int(event), m_groundObjectMaterial);
        }

        if (m_fallStartY != 0.0f) {
            
            float fallDistance = fabsf(m_fallStartY - getPosition().y);
            if (fallDistance > 0.0f) {

                if      (fallDistance > 450.0f) gameEventTriggered((int)GJGameEvent::FallVHigh, m_groundObjectMaterial);
                else if (fallDistance > 300.0f) gameEventTriggered((int)GJGameEvent::FallHigh, m_groundObjectMaterial);
                else if (fallDistance > 150.0f) gameEventTriggered((int)GJGameEvent::FallMed, m_groundObjectMaterial);
                else if (fallDistance > 7.5f)   gameEventTriggered((int)GJGameEvent::FallLow, m_groundObjectMaterial);
            }
            m_fallStartY = 0.0f;
        }     
          
    }

    setYVelocity(0.0f, 43);
    m_applySlideBoost = false;

    if (!m_onGround && !noParticle && !levelFlipping() && !m_isHidden) {
        CCParticleSystemQuad* landParticles = m_useLandParticles0 ? m_landParticles0 : m_landParticles1;

        m_useLandParticles0 = !m_useLandParticles0;

        if (landParticles->getParticleCount() <= 2) {

            landParticles->setAngle(m_landParticlesAngle * flipMod());

            landParticles->setGravity(ccp(
                m_landParticles0->getGravity().x,
                m_landParticlesInitialGravityY * flipMod())
            );

            CCPoint offset = ccp(0.0f, (-15 * flipMod()) * m_vehicleSize);

            if (m_isSideways) {
                CC_SWAP(offset.x, offset.y, float)
                landParticles->setRotation(90.0f);
            }
            else {
                landParticles->setRotation(0.0f);
            }

            if (object && object->getType() == GameObjectType::Slope) {
                float angle = !m_isSideways ? 0.0f : 90.0f;
                landParticles->setRotation(angle + CC_RADIANS_TO_DEGREES(m_slopeRotation));
            }

            landParticles->setPosition(getPosition() + offset);
            landParticles->resetSystem();
        }
    }

    if (!m_justPlacedStreak) {
        placeStreakPoint();
        m_justPlacedStreak = true;
    }

    if (!m_onGround && !m_isDashing) {
        if      (m_isRobot)  m_robotSprite->runAnimation(m_currentRobotAnimation);
        else if (m_isSpider) playDynamicSpiderRun();
    }

    m_onGround = true;
    m_hasLandedSinceGravityFlip = !noParticle;

    if (relativeYVelocity <= 5.0f) {
        m_isOnGround = true;
        m_lastLandTime = m_totalTime;
    }

    m_isGroundedSinceLastFlip = true;
    m_groundHitTimer = 2;

    if (!m_isBall && (m_isRotating || m_wasOnSlope))
        stopRotation(true, 17);

    if (m_isBall && m_isBallRotating && !m_isOnSlope)
        stopRotation(true, 16);

    if (m_isBall && m_isBallRotating2)
        stopRotation(false, 18);

    if (m_isBall && !m_isRotating)
        runRotateAction(false, 6);

    if (!m_isBall
      && !isFlying()
      && !m_isOnSlope
      && !m_wasOnSlope
      && (int)getRotation() % 90) {
        stopRotation(true, 19);
    }

    m_lastGroundedPos = getPosition();

    if (!isFlying() && m_shouldTryPlacingCheckpoint) {
        deactivateStreak(false);
        m_canPlaceCheckpoint = true;
    }

    m_shouldTryPlacingCheckpoint = false;
}

void PlayerObject::hitGroundNoJump(GameObject *object, bool noParticle)
{
    bool prevCanJump = m_canJump;
    bool prevOnGround = m_onGround;
    double prevLastLandTime = m_lastLandTime;

    hitGround(NULL, noParticle);

    m_lastLandTime = prevLastLandTime;
    m_onGround = prevOnGround;
    m_canJump = prevCanJump;
}

void PlayerObject::toggleRobotMode(bool enable, bool noEffects)
{
    if (m_isRobot == enable)
        return;

    m_isRobot = enable;
    m_gameModeChangedTime = m_totalTime;

    if (enable) {
        m_mainLayer->addChild(m_robotBatchNode, 2);

        switchedToMode(GameObjectType::RobotPortal);

        m_robotBoostCharge = 1.5f;

        stopRotation(false, 12);
        setRotation(0.0f);

        int robotFrameNum = std::clamp(GM->m_playerRobot.value(), 1, 68);
        std::string robotFrameName = CCString::createWithFormat("robot_%02d_01_001.png", robotFrameNum)->getCString();

        m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(robotFrameName.c_str()));

        if (m_isPlatformer && m_platformerXVelocity == 0.0f)
            m_robotSprite->runAnimation("idle01");
        else
            m_robotSprite->runAnimation(m_currentRobotAnimation);

        m_iconSprite->setVisible(false);

        if (!noEffects)
            spawnPortalCircle(ccc3(255, 50, 50), 50.0f);

        updatePlayerScale();
    } else {
        m_mainLayer->removeChild(m_robotBatchNode, false);
        m_iconSprite->setVisible(true);
        m_robotSprite->m_animationManager->stopAnimations();

        int playerFrame = (m_playerScale != 1.0f && m_defaultMiniIcon)
                            ? 0
                            : m_maybeSavedPlayerFrame;
        
        updatePlayerFrame(playerFrame);
    }

    updatePlayerGlow();
    stopRotation(true, 13);

    if (enable)
        modeDidChange();
}

void PlayerObject::switchedToMode(GameObjectType type) {
    if (type != GameObjectType::ShipPortal)
        toggleFlyMode(false, false);
    if (type != GameObjectType::UfoPortal)
        toggleBirdMode(false, false);
    if (type != GameObjectType::BallPortal)
        toggleRollMode(false, false);
    if (type != GameObjectType::WavePortal)
        toggleDartMode(false, false);
    if (type != GameObjectType::RobotPortal)
        toggleRobotMode(false, false);
    if (type != GameObjectType::SpiderPortal)
        toggleSpiderMode(false, false);
    if (type != GameObjectType::SwingPortal)
        toggleSwingMode(false, false);
}

void PlayerObject::toggleSpiderMode(bool enable, bool noEffects)
{
    if (m_isSpider == enable)
        return;

    m_isSpider = enable;
    m_gameModeChangedTime = m_totalTime;

    if (enable)
    {
        m_mainLayer->addChild(m_spiderBatchNode, 2);
        switchedToMode(GameObjectType::SpiderPortal);
        
        m_unkAngle1 = 27.0f; // TODO find name
        m_width = 27.0f;
        m_height = 27.0f;
        m_robotBoostCharge = 1.5f;

        stopRotation(false, 14);
        setRotation(0);

        int spiderFrame = std::clamp(GM->m_playerSpider.value(), 1, 69);
        std::string frameName = CCString::createWithFormat("spider_%02d_01_001.png", spiderFrame)->getCString();

        CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName.c_str());
        m_iconSprite->setDisplayFrame(frame);

        if (m_isPlatformer && m_platformerXVelocity == 0.0)
            m_spiderSprite->runAnimation("idle01");
        else
            playDynamicSpiderRun();

        m_iconSprite->setVisible(false);

        if (!noEffects)
            spawnPortalCircle(ccc3(255, 50, 50), 50.0f);

        updatePlayerScale();
    } else {
        m_mainLayer->removeChild(m_spiderBatchNode, 0);
        m_iconSprite->setVisible(true);
        m_spiderSprite->m_animationManager->stopAnimations();

        int playerFrame = (m_playerScale != 1.0f && m_defaultMiniIcon)
                            ? 0
                            : m_maybeSavedPlayerFrame;
        
        updatePlayerFrame(playerFrame);
    }

    if (enable)
        modeDidChange();
}

void PlayerObject::toggleFlyMode(bool enable, bool noEffects)
{
    if (m_isShip == enable)
        return;

    m_isShip = enable;
    m_gameModeChangedTime = m_totalTime;
    
    if (enable)
        switchedToMode(GameObjectType::ShipPortal);
    
    stopRotation(false, 7);
    m_yVelocity *= 0.5;
    setRotation(0.0);
    m_onGround = false;
    m_canJump = false;
    m_shouldTryPlacingCheckpoint = false;
    removePendingCheckpoint();

    if (m_isShip)
    {
        stopPlatformerJumpAnimation();

        float vehicleSpriteY;
        if (m_isPlatformer)
        {
            updatePlayerJetpackFrame(GameManager::sharedState()->m_playerJetpack.value());
            m_iconSprite->setScale(0.6f);
            m_iconSprite->setPosition(ccp(6.0f, 4.0f));
            vehicleSpriteY = 0.0f;
        } else {
            updatePlayerShipFrame(GameManager::sharedState()->m_playerShip.value());
            m_iconSprite->setScale(0.55f);
            m_iconSprite->setPosition(ccp(0.0f, 5.0f));
            vehicleSpriteY = -5.0f;
        }

        m_vehicleSprite->setPosition(ccp(0.0f, vehicleSpriteY));
        m_vehicleSprite->setVisible(true);
        updatePlayerGlow();

        if (!m_isHidden)
        {
            m_trailingParticles->resetSystem();
            m_shipClickParticles->resetSystem();
        }
        m_shipClickParticles->stopSystem();
        m_hasShipParticles = false;
        
        deactivateParticle();

        if (!noEffects)
            spawnPortalCircle(ccc3(255, 0, 255), 50.0f);

        activateStreak();
        updatePlayerScale();
        
        if (m_shipStreak && !m_isPlatformer && !m_isHidden)
            m_shipStreak->setVisible(true);
    } else {
        resetPlayerIcon();
    }

    if (enable)
        modeDidChange();
}

void PlayerObject::toggleBirdMode(bool enable, bool noEffects)
{
    if (m_isBird == enable)
        return;

    m_isBird = enable;
    m_gameModeChangedTime = m_totalTime;
    if (enable)
        switchedToMode(GameObjectType::UfoPortal);

    stopRotation(false, 8);
    m_yVelocity *= 0.5;
    setRotation(0);
    m_onGround = false;
    m_canJump = false;
    m_shouldTryPlacingCheckpoint = false;
    removePendingCheckpoint();

    if (m_isBird)
    {
        updatePlayerBirdFrame(GameManager::sharedState()->m_playerBird.value());
        stopPlatformerJumpAnimation();
        
        m_iconSprite->setScale(0.55f);
        m_iconSprite->setPosition(ccp(0.0f, 5.0f));

        m_vehicleSprite->setVisible(true);
        m_vehicleSprite->setPosition(ccp(0.0f, -7.0f));

        updatePlayerGlow();
        
        ccColor4F color = ccc4FFromccc3B(m_playerColor2);
        m_trailingParticles->setStartColor(color);
        m_trailingParticles->setEndColor(color);

        if (!m_isHidden)
            m_trailingParticles->resetSystem();
        deactivateParticle();

        if (!noEffects)
            spawnPortalCircle(ccc3(255, 200, 0), 50.0f);

        activateStreak();
        updatePlayerScale();
        m_birdVehicle->setVisible(true);
    } else {
        resetPlayerIcon();
    }

    if (enable)
        modeDidChange();
}

void PlayerObject::toggleSwingMode(bool enable, bool noEffects)
{
    if (m_isSwing == enable)
        return;

    m_isSwing = enable;
    m_gameModeChangedTime = m_totalTime;

    if (enable)
        switchedToMode(GameObjectType::SwingPortal);

    stopRotation(false, 9);
    setRotation(0);

    m_yVelocity *= 0.5f;

    m_onGround = false;
    m_canJump = false;

    m_shouldTryPlacingCheckpoint = false;

    removePendingCheckpoint();

    if (m_isSwing)
    {
        updatePlayerSwingFrame(GM->m_playerSwing.value());

        if (!noEffects)
            spawnPortalCircle(ccc3(255, 200, 0), 50.0f);

        if (!m_isHidden)
        {
            m_trailingParticles->resetSystem();
            m_shipClickParticles->resetSystem();
        }

        m_shipClickParticles->stopSystem();
        m_hasShipParticles = false;

        deactivateParticle();
        activateStreak();

        m_swingFireMiddle->setVisible(true);
        m_swingFireMiddle->loopFireAnimation();
        m_swingFireBottom->setScale(0.01f);
        m_swingFireTop->setScale(0.01f);
        m_swingFireBottom->setVisible(true);
        m_swingFireTop->setVisible(true);

        m_swingBurstParticles1->resetSystem();
        m_swingBurstParticles2->resetSystem();
        m_swingBurstParticles1->stopSystem();
        m_swingBurstParticles2->stopSystem();

        updateSwingFire();
    } else {
        resetPlayerIcon();
        updatePlayerFrame(m_maybeSavedPlayerFrame);
        setRotation(m_isUpsideDown ? 180.0f : 0.0f);
        disableSwingFire();
    }

    if (enable)
        modeDidChange();
}

void PlayerObject::toggleDartMode(bool enable, bool noEffects) {

    if (m_isDart == enable)
        return;

    m_isDart = enable;
    m_gameModeChangedTime = m_totalTime;

    if (enable)
        switchedToMode(GameObjectType::WavePortal);

    stopRotation(false, 10);

    m_yVelocity *= 0.5;
    setRotation(0.0f);
    m_onGround = false;
    m_canJump = false;
    m_shouldTryPlacingCheckpoint = false;
    removePendingCheckpoint();

    if (m_isDart)
    {
        m_width = 10.0f;
        m_height = 10.0f;
        m_unkAngle1 = 20.0f;
        
        updatePlayerDartFrame(GameManager::sharedState()->m_playerDart.value());

        if (!noEffects)
            spawnPortalCircle(ccc3(255, 200, 0), 50.0f);

        activateStreak();
        updatePlayerScale();
        deactivateParticle();

        if (m_maybeIsVehicleGlowing)
            m_regularTrail->setColor(ccBLACK);
        else
            m_regularTrail->setColor(ccWHITE);

        m_waveTrail->reset();
        placeStreakPoint();

        if (
            m_isInPlayLayer &&
            !m_maybeReducedEffects &&
            !GameManager::get()->m_playLayer->m_skipArtReload &&
            !noEffects
        ) {
            CCCircleWave* circleWave = CCCircleWave::create(10.0f, 60.0f, 0.4f, false);
            circleWave->m_color = m_playerColor1;
            circleWave->setPosition(m_lastPortalPos);
            circleWave->m_circleMode = CircleMode::Outline;
            circleWave->m_lineWidth = 4;
            m_parentLayer->addChild(circleWave, 0);
        }
    } else {
        if (m_playerScale != 1.0f && m_defaultMiniIcon)
            updatePlayerFrame(0);
        else
            updatePlayerFrame(m_maybeSavedPlayerFrame); // TODO: find real name
        resetPlayerIcon();
    }

    m_regularTrail->setStroke(m_streakStrokeWidth * m_playerScale * (m_isDart ? 0.8f : 1.0f));
    if (enable)
        modeDidChange();
}

void PlayerObject::toggleRollMode(bool enable, bool noEffects) {
    if (m_isBall == enable)
        return;

    m_isBall = enable;
    m_gameModeChangedTime = m_totalTime;

    if (enable)
    {
        switchedToMode(GameObjectType::BallPortal);
        if (m_isBall)
        {
            if (m_vehicleSize != 1.0 && m_defaultMiniIcon)
                updatePlayerRollFrame(0);
            else
                updatePlayerRollFrame(GM->m_playerBall.value());

            if (!noEffects)
                spawnPortalCircle(ccc3(255, 50, 50), 50.0f);

            stopRotation(true, 11);
        }
    }
    else {
        if (m_vehicleSize != 1.0 && m_defaultMiniIcon)
            updatePlayerFrame(0);
        else
            updatePlayerFrame(m_maybeSavedPlayerFrame);

        setRotation(m_isUpsideDown ? 180.0f : 0.0f);
        stopRotation(true, 11);
    }

    if (enable)
        modeDidChange();
}

void PlayerObject::updateRobotAnimationSpeed()
{
    float baseSpeed = 1.0f;

    if      (m_playerSpeed == 0.9f) baseSpeed = 1.0f;
	else if (m_playerSpeed == 0.7f) baseSpeed = 0.9f;
	else if (m_playerSpeed == 1.1f) baseSpeed = 1.15f;
	else if (m_playerSpeed == 1.3f) baseSpeed = 1.3f;
	else if (m_playerSpeed == 1.6f) baseSpeed = 1.5f;

	float robotScaleMod = (m_playerScale < 1.0f) ? 0.85f : 1.0f;
	float spiderScaleMod = (m_playerSpeed < 1.1f) ? robotScaleMod : robotScaleMod * 1.1f;

    m_robotSprite->m_animationManager->updateAnimationSpeed(baseSpeed / robotScaleMod);
    m_spiderSprite->m_animationManager->updateAnimationSpeed(baseSpeed / spiderScaleMod);

    if (m_isSpider) {
		std::string currentAnim = m_spiderSprite->m_animationManager->m_currentAnimation;
		if (currentAnim == "walk" || currentAnim == "run")
			playDynamicSpiderRun();
	}

	std::string newAnim;

    if (m_robotAnimation1Enabled && m_playerSpeed == 0.7f)
        newAnim = "run3";
    else if (m_robotAnimation2Enabled && (m_playerSpeed == 1.3f || m_playerSpeed == 1.6f))
        newAnim = "run2";
    else
        newAnim = "run";

	m_currentRobotAnimation = newAnim;

    if (m_isRobot) {
        if (m_currentRobotAnimation != m_robotSprite->m_animationManager->m_currentAnimation) {
            m_robotSprite->runAnimation(m_currentRobotAnimation);
        }
    }
}

void PlayerObject::togglePlayerScale(bool enable, bool noEffects)
{
    if (m_playerScale == 1.0f) { // Turning mini
        if (!enable)
            return;

        m_playerScale = 0.6f;

        if (m_defaultMiniIcon) {
            if (m_isBall) {
                updatePlayerRollFrame(0);
            }
            else if (!m_isRobot && !m_isDart) {
                updatePlayerFrame(0);            
            }
        }
    }
    else { // Turning normal size

        if (enable)
            return;

        if (m_isPlatformer)
            m_scaleChangeTimer = 2;

        m_playerScale = 1.0f;
        
        if (m_defaultMiniIcon) {
            if (m_isBall) {
                updatePlayerRollFrame(GM->m_playerBall.value());
            }
            else if (!m_isRobot && !m_isDart) {
                updatePlayerFrame(m_maybeSavedPlayerFrame);   // TODO: rename!          
            }
        }        
    }

    m_spriteWidthScale = m_playerScale;
    m_spriteHeightScale = m_playerScale;

    m_landParticles0->loadScaledDefaults(m_playerScale);
    m_landParticles1->loadScaledDefaults(m_playerScale);
    m_playerGroundParticles->loadScaledDefaults(m_playerScale);
    m_vehicleGroundParticles->loadScaledDefaults(m_playerScale);
    m_trailingParticles->loadScaledDefaults(m_playerScale);
    m_shipClickParticles->loadScaledDefaults(m_playerScale);
    m_ufoClickParticles->loadScaledDefaults(m_playerScale);
    m_robotBurstParticles->loadScaledDefaults(m_playerScale);
    m_dashParticles->loadScaledDefaults(m_playerScale);
    m_swingBurstParticles1->loadScaledDefaults(m_playerScale);
    m_swingBurstParticles2->loadScaledDefaults(m_playerScale);

    float mod = m_isDart ? 0.8f : 1.0f;

    m_regularTrail->setStroke((m_streakStrokeWidth * m_playerScale) * mod);

    if (m_isInPlayLayer || m_isDart)
        m_waveTrail->m_waveSize = m_playerScale;

    if (m_ghostTrail)
        m_ghostTrail->m_playerScale = m_playerScale;

    if (m_shipStreak)
        updateStreakSettings(m_shipStreak, (int)m_shipStreakType, this);

    m_actionManager->stopInternalAction(kTagPlayerScaleEffect);

                      // TODO: this might need a new name ↓
    if (!m_isInPlayLayer || m_isRespawning || PL->m_skipArtReload) {

        // Apply scale instantly if you're in the editor or respawning.
        setScaleX(m_playerScale);
        setScaleY(m_playerScale);
    }
    else {

        CCScaleTo* scaleEffect = CCScaleTo::create(0.5f, m_playerScale, m_playerScale);
        CCEaseElasticOut* elasticScaleEffect = CCEaseElasticOut::create(scaleEffect);

        elasticScaleEffect->setTag(kTagPlayerScaleEffect);
        m_actionManager->runInternalAction(elasticScaleEffect, this);

        ccColor3B color = m_playerScale == 1.0f
            ? ccc3(0, 255, 150)
            : ccc3(255, 0, 150);

        if (!noEffects) {
            PL->lightningFlash(m_lastEffectObjectPos, color);
            spawnPortalCircle(color, 45.0f);
            spawnScaleCircle();
        }
    }

    if (m_isBall && m_isRotating)
        runRotateAction(false, 8);
    
    placeStreakPoint();
    updateRobotAnimationSpeed();
}

// speed changes happen here
void PlayerObject::updateTimeMod(float speed, bool noEffects)
{
    if (!m_isRespawning && m_isInPlayLayer && !noEffects && m_playerSpeed != speed) {
        GM->playSpeedParticle(speed);
    }

	// Values here look messy because they were almost certainly the result
	// of tuning by hand and pasting the result from the console, not chosen manually.
	// There is a high likelyhood that these are macros in RobTop's source (e.g. kTimeModSlow)
    m_playerSpeed = speed;
    if (speed == 0.9f) {
        m_yStart = 11.180032f;
        m_gravity = 0.958199f;
		m_speedMultiplier = 5.770002f;
    }
	else if (speed == 0.7f) {
		m_yStart = 10.620032;
		m_gravity = 0.940199;
		m_speedMultiplier = 5.980002;
	}
	else if (speed == 1.1f) {
		m_yStart = 11.420032;
		m_gravity = 0.957199;
		m_speedMultiplier = 5.870002;
	}
	else if (speed == 1.3f || speed == 1.6f) {
		m_yStart = 11.230032;
		m_gravity = 0.961199;
		m_speedMultiplier = 6.000002;
	}

    updateRobotAnimationSpeed();

    if (m_isBall) {
        runRotateAction(false, 0);
    }

    if (m_shipStreak) updateStreakSettings(m_shipStreak, m_shipStreakType, this);
}

void PlayerObject::copyAttributes(PlayerObject* player) {
    m_isRespawning = true;
    m_totalTime = player->m_totalTime;
    m_position = player->m_position;
    setPosition(player->getPosition());
    m_shipRotation = player->m_shipRotation;

    flipGravity(player->m_isUpsideDown, true);
    doReversePlayer(player->m_isGoingLeft);

    toggleFlyMode(player->m_isShip, false);
    toggleBirdMode(player->m_isBird, false);
    toggleRollMode(player->m_isBall, false);
    toggleDartMode(player->m_isDart, false);
    toggleRobotMode(player->m_isRobot, false);
    toggleSpiderMode(player->m_isSpider, false);
    toggleSwingMode(player->m_isSwing, false);
    updateTimeMod(player->m_playerSpeed, false);
    togglePlayerScale(player->m_vehicleSize != 1.0f, false);

    setYVelocity(player->getYVelocity(), 48);
    m_isRespawning = false;
    m_holdingJump = player->m_holdingJump;
    m_isJumpUnused = player->m_isJumpUnused;
}

void PlayerObject::spawnFromPlayer(PlayerObject* player, bool flip)
{
    setVisible(true);
    setOpacity(255);
    copyAttributes(player);
    if (flip)
    {
        flipGravity(!player->m_isUpsideDown, true);
        setYVelocity(-player->getYVelocity(), 49);
    } else {
        flipGravity(player->m_isUpsideDown, true);
        setYVelocity(player->getYVelocity(), 49);
    }

    m_canJump = false;
    m_onGround = false;
    toggleVisibility(!player->m_isHidden);
    if (m_isDart)
        placeStreakPoint();
}

void PlayerObject::animationFinished(const char *key)
	{
		std::string keyString = std::string(key);

		if (keyString == "jump_start") {
			m_robotSprite->runAnimation("jump_loop");
		}
		else if (keyString == "fall_start") {
			m_robotSprite->runAnimation("fall_loop");
			m_spiderSprite->runAnimation("fall_loop");
		}
		else if (keyString == "idle02") {
			if (m_isRobot)
				m_robotSprite->runAnimation("idle01");
			else if (m_isSpider)
				m_spiderSprite->runAnimation("idle01");
		}
			
	}

void PlayerObject::updateStateVariables() {
    m_noAutoJumpTimer--;
    m_allowDartSlideTimer--;
    m_flipBlockTimer--;
    m_allowHeadHitTimer--;
    m_groundHitTimer--;
    m_boostXTimer--;
    m_boostYTimer--;
    m_maybeStateForce2--; // TODO: RENAME
    m_scaleChangeTimer--;
    m_forceTimer--;
    m_forceVector = CCPointZero;
    m_activeForceIDs.clear();
}

void PlayerObject::resetStateVariables() {
    m_noAutoJumpTimer = 0;
    m_allowDartSlideTimer = 0;
    m_flipBlockTimer = 0;
    m_allowHeadHitTimer = 0;
    m_groundHitTimer = 0;
    m_boostXTimer = 0;
    m_boostYTimer = 0;
    m_maybeStateForce2 = 0; // TODO: RENAME
    m_scaleChangeTimer = 0;
    m_forceTimer = 0;
    m_forceVector = CCPointZero;
    m_activeForceIDs.clear();
}

void PlayerObject::resetTouchedRings(bool removeAll)
{
    if (removeAll)
        m_touchingRings->removeAllObjects();
    else {
        unsigned int i = 0;

        while (i < m_touchingRings->count()) {
            RingObject* ring = (RingObject*)m_touchingRings->objectAtIndex(i);

            if (m_touchedRings.count(ring->m_uniqueID))
                i++;
            else
                m_touchingRings->removeObjectAtIndex(i, true);
        }
    }
    m_touchedRings.clear();
}

void PlayerObject::createRobot(int frame)
{
    bool robotAlreadyExists = m_robotSprite != NULL;

    ccColor3B color, secondColor;
    std::string currentAnimation;
    bool isGlowSpriteVisible;

    if (robotAlreadyExists)
    {
        color = m_robotSprite->m_color;
        secondColor = m_robotSprite->m_secondColor;
        isGlowSpriteVisible = m_robotSprite->m_glowSprite->isVisible();
        currentAnimation = m_spiderSprite->m_animationManager->m_currentAnimation;
        m_robotBatchNode->removeMeAndCleanup();
        m_robotBatchNode->release();
        m_robotSprite = NULL;
    }

    m_robotSprite = GJRobotSprite::create(frame);
    m_robotSprite->m_delegate = this;
    m_robotBatchNode = CCSpriteBatchNode::createWithTexture(m_robotSprite->getTexture());
    m_robotBatchNode->addChild(m_robotSprite);
    m_robotBatchNode->retain();

    if (robotAlreadyExists)
    {
        if (m_isRobot)
            m_mainLayer->addChild(m_robotBatchNode, 2);

        m_robotSprite->m_color = color;
        m_robotSprite->m_secondColor = secondColor;
        m_robotSprite->updateColors();
        m_robotSprite->updateGlowColor(m_playerColor2, false);
        m_robotSprite->runAnimation(currentAnimation);

        if (isGlowSpriteVisible)
            m_robotSprite->showGlow();
    }
}

void PlayerObject::updatePlayerRobotFrame(int frame)
{
    createRobot(MIN(MAX(frame, 1), kMaxRobotFrame));
}

void PlayerObject::createSpider(int frame)
{
    bool spiderAlreadyExists = m_spiderSprite != NULL;

    ccColor3B color;
    ccColor3B secondColor;
    
    std::string currentAnimation;
    bool isGlowSpriteVisible;

    if (spiderAlreadyExists)
    {
        color = m_spiderSprite->m_color;
        secondColor = m_spiderSprite->m_secondColor;
        isGlowSpriteVisible = m_spiderSprite->m_glowSprite->isVisible();
        currentAnimation = m_spiderSprite->m_animationManager->m_currentAnimation;
        
        m_spiderBatchNode->removeMeAndCleanup();
        m_spiderBatchNode->release();
        
        m_spiderSprite = NULL;
    }

    m_spiderSprite = GJSpiderSprite::create(frame);
    m_spiderSprite->m_delegate = this;
    m_spiderBatchNode = CCSpriteBatchNode::createWithTexture(m_spiderSprite->getTexture());
    m_spiderBatchNode->addChild(m_spiderSprite);
    m_spiderBatchNode->retain();

    if (spiderAlreadyExists)
    {
        if (m_isSpider)
            m_mainLayer->addChild(m_spiderBatchNode, 2);
        
        m_spiderSprite->m_color = color;
        m_spiderSprite->m_secondColor = secondColor;
        m_spiderSprite->updateColors();
        m_spiderSprite->updateGlowColor(m_playerColor2, false);
        m_spiderSprite->runAnimation(currentAnimation);
        
        if (isGlowSpriteVisible)
            m_spiderSprite->showGlow();
    }
}

void PlayerObject::updatePlayerSpiderFrame(int frame)
{
    createSpider(std::clamp(frame, 1, 69));
}

void PlayerObject::preCollision() 
{
    m_wasOnGround = m_onGround;
    m_ringJumpingThisTick = false;
    m_wasOnSlope = m_isOnSlope;
    m_isOnSlope = false;

    m_collidedTopMinY = 0.0;
    m_collidedBottomMaxY = 0.0;
    m_collidedLeftMaxX = 0.0;
    m_collidedRightMinX = 0.0;

    if (m_onGround && !m_slopeForceLeft && !m_slopeForceRight && m_slopeSlideTimer > 0) {
        m_slopeSlideTimer = 0;
        m_slopeForceEndTime = m_totalTime;
    }

    if (m_shouldDisconnectSlope)
        m_preSlopeObject = NULL;
    else
        m_shouldDisconnectSlope = true;

    m_preSlopeObjects.clear();

    if (m_preSlopeObject)
        m_preSlopeObjects[m_preSlopeObject->m_uniqueID] = m_preSlopeObject;

    if (m_currentSlope)
        m_preSlopeObjects[m_currentSlope->m_uniqueID] = m_currentSlope;
}

/*
	 
	This function acts as the pre-validator for slope collisions before 
	the actual slope logic runs inside collidedWithSlopeInternal.
	It is called once at the start of collidedWithSlopeInternal and acts as a gate.

	Notably, this function:
	- calls slopeFloorTop and slopeWallLeft to determine the orientation
	  of the flat edges of the slope
	- detects collisions against the flat edges of the slope object
	- reroutes collision to collidedWithObject if there was a collision
	- otherwise returns false and collision continues through collidedWithSlopeInternal
	
*/
bool PlayerObject::preSlopeCollision(float dt, GameObject *object)
{
    if (object->m_uniqueID == m_collidingWithSlopeId) {
        return false;
    }

    CCRect slopeRect = object->getObjectRect();
    CCRect playerRect = getObjectRect();

	bool collided = false;
    float xPadding = 0;
    float yPadding = 0;

    if (m_isPlatformer && (m_isOnSlope || m_wasOnSlope)) {
        yPadding = 5.0f;
    }

	CCPoint slopePosDelta = object->getRealPosition() - object->getLastPosition();

	if (m_isSideways) {
		slopePosDelta.x = slopePosDelta.y;
	}

	bool reversed = m_isGoingLeft;
	float xDelta = m_playerSpeed * m_speedMultiplier * dt;

	// Check 1. slope's wall is on the left.
	if (object->slopeWallLeft()) {
		if (!reversed || m_isPlatformer || xDelta > slopePosDelta.x) {
			if (getPosition().x < slopeRect.origin.x) {
				xPadding = (reversed && !m_isPlatformer) ? 1.0f : 0.0f;

				float rectHeight = slopeRect.size.height - (yPadding * 2.0f);
                CCRect wallRect = CCRectMake(slopeRect.origin.x, slopeRect.origin.y + yPadding, 1.0f, rectHeight);

				if (playerRect.intersects(wallRect)) {
					collidedWithObjectInternal(dt, object, wallRect, false);
					collided = true;
				}				
			}
		}
	}

	// Check 2. slope's wall is on the right.
	else {
		if (reversed || m_isPlatformer || xDelta < slopePosDelta.x) {

			if (slopeRect.getMaxX() < getPosition()) {
				xPadding = (!reversed && !m_isPlatformer) ? 1.0f : 0.0f;

				float rectHeight = slopeRect.size.height - (yPadding * 2.0f);
				CCRect wallRect = CCRectMake(slopeRect.getMaxX() - 1.0f, slopeRect.origin.y + yPadding, 1.0f, rectHeight);
				
				if (playerRect.intersects(wallRect)) {
					collidedWithObjectInternal(dt, object, wallRect, false);
					collided = true;
				}	
			}
		}
	}

	// Check 3. slope's flat part is on the top
	if (object->slopeFloorTop()) {

		float rectWidth = slopeRect.size.width - (xPadding * 2.0f);
		CCRect topRect = CCRectMake(slopeRect.origin.x + xPadding, slopeRect.getMaxY() - 1.0f, rectWidth, 1.0f);

		if (getPosition().y >= topRect.getMaxY()) {
			if (playerRect.intersectsRect(topRect)) {
				collidedWithObjectInternal(dt, object, topRect, false);
				collided = true;
			}
		}
	}

	// Check 4. slope's flat part is on the bottom
	else {

		float rectWidth = slopeRect.size.width - (xPadding * 2.0f);
		CCRect bottomRect = CCRectMake(slopeRect.origin.x + xPadding, slopeRect.origin.y, rectWidth, 1.0f);
		
		if (getPosition().y <= bottomRect.getMaxY()) {
			if (playerRect.intersectsRect(bottomRect)) {
				collidedWithObjectInternal(dt, object, bottomRect, false);
				collided = true;
			}
		}
	}

	// If we are not touching the walls of the slope,
	// add it to the list of slopes that we are near
	// and update the current one.
	if (!collided) {
		m_shouldDisconnectSlope = false;

		if (!m_isOnSlope) {
			preSlopeObjects[object->m_uniqueID] = object;
			GameObject* currentPotentialSlope = m_currentPotentialSlope;

			bool shouldUpdateSlope = true;
			
			if (currentPotentialSlope != NULL) {
				bool potentialIsTop = !currentPotentialSlope->m_slopeUphill || currentPotentialSlope->slopeFloorTop();
				bool currentIsTop = !object->m_slopeUphill || object->slopeFloorTop();

				if (potentialIsTop && currentIsTop) {
					if (object->getPositionY() < currentPotentialSlope->getPositionY()) {
						shouldUpdateSlope = false;
					}
				} else if (!potentialIsTop) {
					if (object->getPositionY() >= currentPotentialSlope->getPositionY()) {
						shouldUpdateSlope = false;
					}
				}
			}

			if (shouldUpdateSlope) {
				m_preSlopeObject = object;
			}			
		}
	}

	if (!slopeRect.intersectsRect(playerRect)) return true;

	return collided;
}

/*
	This function is the responsible for the entirety of 
	Geometry Dash's slope physics. It runs every frame that
	the player is considered close enough to a slope, handling
	everything from stickiness on downward slopes to the
	rotation speed of the Ball game mode based on incline.
	
*/
void PlayerObject::collidedWithSlopeInternal(float dt, GameObject *object, bool forced)
{

	// Exit early if we hit the walls of the slope
	// to prevent the player from teleporting unexpectedly
    if (!forced && preSlopeCollision(dt, object)) {
        return;
    }

    CCRect playerRect = getObjectRect();
	CCRect slopeRect = object->getObjectRect();

    bool isUphill = object->m_slopeUphill;
    bool slidingDown = !isUphill;

	// Platformer uses the velocity for movement direction since m_isGoingLeft
	// is input based in Platformer and doesn't account for external forces
	bool isMovingLeft = (!m_isPlatformer && m_isGoingLeft) || (m_isPlatformer && m_platformerXVelocity < 0.0);

    if (isMovingLeft) slidingDown = !slidingDown;

    bool isFloorTop = object->slopeFloorTop();
    bool backwardsRamp = false;
    bool movingBackwards = false;

	CCPoint slopePosDelta = object->getRealPosition() - object->getLastPosition();
	float slopeDeltaX = m_isSideways ? slopePosDelta.y : slopePosDelta.x;
	float slopeDeltaY = m_isSideways ? slopePosDelta.x : slopePosDelta.y;

	double playerDeltaX = m_playerSpeed * m_speedMultiplier * dt;
	bool slopeFasterThanPlayer = slopeDeltaX > playerDeltaX;

    if (slopeFasterThanPlayer) {
		backwardsRamp = (!m_isUpsideDown && slidingDown) || (m_isUpsideDown && !slidingDown);
        movingBackwards = true;
		slidingDown = !slidingDown;
    }

	if (m_isUpsideDown != m_isSideways) slidingDown = !slidingDown;

	// "Give slide up priority over slide down"
	// - RobTop Games
    if (
		m_wasOnSlope &&
		m_slopeVelocity * flipMod() > 0.0f &&
		slidingDown &&
		m_isLastSlopeTop == isFloorTop &&
		m_isLastSlopeTop == m_isUpsideDown
	) {
		return;
    }

	float newSlopeYVelocity = slopeRect.size.height / slopeRect.size.width / (m_playerSpeed * m_speedMultiplier);
	
	if (
		m_wasOnSlope &&
		m_slopeVelocity * flipMod() > 0.0f &&
		m_lastSlopeYVelocity > newSlopeYVelocity
	) {
		return;
	}

	// Compute slide stickiness from slidingDown;
	// evaluates to 1.0 if true. Used to stick to 
	// downward slopes.
    float slideStickiness = slidingDown;
    if (m_wasOnSlope) slideStickiness = slidingDown * 4;
	
	float slopeYDiff = m_isSideways
		? object->getRealPosition().x - object->getLastPosition().x
		: object->getRealPosition().y - object->getLastPosition().y;
	
	bool isMovingDown = (!m_isUpsideDown && slopeYDiff > 0.0f) || (m_isUpsideDown && slopeYDiff < 0.0f);
	
	// Extend the stickiness factor if the slope is actively moving down
	// to keep the player on the slope
	if (forced || isMovingDown) {
		slopeYDiff = fabs(slopeYDiff);
		slopeYDiff = MIN(slopeYDiff, (m_isPlatformer ? kStickDistancePlatformer : kStickDistance) * dt);
		slideStickiness += slopeYDiff;
	}

    float playerRadius = playerRect.size.height * 0.5f;
	
    float cosTargetAngle = cosf(m_slopeRotation);
    float playerH = playerRadius / cosTargetAngle;
	float playerFeet = 0.0f;

    if (!m_isUpsideDown)
        playerFeet = (getPosition().y - playerH) - slideStickiness;
    else
        playerFeet = (getPosition().y + playerH) + slideStickiness;

    if (!m_wasOnSlope) {
        CCRect rect = CCRectMake(
									slopeRect.origin.x,
									slopeRect.origin.y + 1.0f,
									slopeRect.size.width,
									slopeRect.size.height - 2.0f
									);

        if (!playerRect.intersectsRect(rect)) {
            return;
        }
    }
    else if (!m_isUpsideDown && (slopeRect.origin.y + slopeRect.size.height < playerFeet))
		return;
    else if (m_isUpsideDown && (slopeRect.origin.y > playerFeet))
		return;


    CCPoint playerPos = getPosition();

    float slopeMinY = slopeRect.getMinY();
    float slopeMaxY = slopeRect.getMaxY();

	float toleranceValue = 20;
	float slopeAngle = object->getSlopeAngle();
    float playerSlopeOffset = (playerRect.size.height / cosf(slopeAngle)) * 0.5f;

    float slopeTolerance = 0.0f;
	bool slopeIntersection = m_wasOnSlope &&
							 m_collidingWithSlopeId != object->m_uniqueID &&
							 m_isLastSlopeTop != isFloorTop;

	if (slopeIntersection) slopeTolerance = m_isPlatformer ? 0.0f : toleranceValue * m_playerScale;

    float slopeYPos = object->slopeYPos(playerPos.x);
    bool wasMin = false;
	bool wasMax = false;
	
	// Add the player's Y offset to the slope Y and clamp
	// to get the final position
    if (!isFloorTop) {
        float maxYPos = (playerRadius + slopeMaxY) - slopeTolerance;

        slopeYPos = (slopeYPos + playerSlopeOffset) - slopeTolerance;
		if (slopeYPos >= maxYPos) {
            slopeYPos = maxYPos;
			wasMax = true;
        }

		if (slopeYPos <= slopeMinY) {
            slopeYPos = slopeMinY;
			wasMin = true;
        }
    }
    else {
        float minYPos = (slopeMinY - playerRadius) + slopeTolerance;

        slopeYPos = (slopeYPos - playerSlopeOffset) + slopeTolerance;
        if (slopeYPos <= minYPos) {
			slopeYPos = minYPos;
			wasMax = true;
		}

        if (slopeYPos >= slopeMaxY) {
            slopeYPos = slopeMaxY;
			wasMin = true;
        }
    }

	bool collide = false;
    bool didHitTop = false;
	bool dontHitGround = false;
    bool knockDown = false;
	bool pushUp = false;

	// Case 1: landing on a slope with correct gravity
	if (m_isUpsideDown == isFloorTop) {	
		bool special = !slopeIntersection && slidingDown && !m_isOnSlope && (!m_isJumping || isFlying()) && (!m_isShip || !m_holdingJump);

		if (forced && ! slidingDown) special = true;
		if (!slidingDown && isMovingDown) special = true;

		bool touchingNormally = m_isUpsideDown ? (playerPos.y > slopeYPos) : (playerPos.y < slopeYPos);

		if (!m_isUpsideDown)
			collide = touchingNormally || (special && playerPos.y < slopeYPos + slideStickiness && (!m_isBird || m_yVelocity <= 0.0f));
		else
			collide = touchingNormally || (special && playerPos.y > slopeYPos - slideStickiness && (!m_isBird || m_yVelocity >= 0.0f));

		pushUp = m_holdingJump && isFlying() && (!slidingDown || m_isPlatformer);
		dontHitGround = pushUp && (!m_isPlatformer || !slopeIntersection);

		isMovingDown = false;
	}
	// Case 2: player hit the underside of a slope
    else {
        didHitTop = true;

		if (slidingDown) slideStickiness = 0.0f;
		else if (isFlying() && m_holdingJump) slideStickiness = m_wasOnSlope ? 2.0f : 1.0f;

		bool special = !slopeIntersection && (!isFlying() || !slidingDown || m_isPlatformer) && !m_isOnSlope;
		bool touchingNormally = m_isUpsideDown ? (playerPos.y < slopeYPos) : (playerPos.y > slopeYPos);
	
        if (!m_isUpsideDown)
			collide = touchingNormally || (special && playerPos.y > slopeYPos - slideStickiness);
        else
			collide = touchingNormally || (special && playerPos.y < slopeYPos + slideStickiness);

        dontHitGround = !m_holdingJump && !m_isPlatformer && (isFlying() || m_isBall) && slidingDown && m_wasOnSlope;
        if (isFlying() && !m_holdingJump && slidingDown) knockDown = true;
		
        // Player should crash if he hits head on a slope
        if (collide) {
            if (!isFlying() && !m_isBall && !m_isPlatformer && m_stateHitHead < 1) {
				// Cube, Spider, and Robot handled here

				bool safe = isSafeMode(0.1f) || isSafeFlip(0.1f);
				bool dontManipulate = false;

				if (!safe) {
					float headHitTolerance = 2.0f;
					if (!m_isUpsideDown)
						collide = playerPos.y - headHitTolerance > slopeYPos;
					else
						collide = playerPos.y + headHitTolerance < slopeYPos;

					safe = !collide;
					dontManipulate = true;
				}

				if (!safe) {
					m_canJump = false;
					m_onGround = false;
					if (!m_ignoreDamageEditor) {
						if (m_ignoreDamagePlayLayer) {
							m_tookDamage = true;
							return;
						}
						else {
							PL->destroyPlayer(this, NULL);
							return;
						}
					}
				}
				else {
					if (!dontManipulate) {
						setPosition(ccp(getPosition().x, slopeYPos));
						setYVelocity(!m_isUpsideDown ? MIN(m_yVelocity, -2.0) : MAX(m_yVelocity, 2.0), 0);
					}
					m_canJump = false;
					m_onGround = false;
					return;
				}
            }
            else {
                isMovingDown = knockDown;
            }

			knockDown = isMovingDown;
			bool dontCrash =
				(!object->m_slopeIsHazard && ((!slopeIntersection && (!m_isDart || m_allowDartSlideTimer > 0)) ||
				(m_isPlatformer || m_stateHitHead > 0))) ||
				m_ignoreDamageEditor;

			if (!dontCrash) {
				if (m_ignoreDamagePlayLayer) { // Also true in the editor
					m_tookDamage = true;
					return;
				}

				PL->destroyPlayer(this, NULL);
				return;
			}
        }
    }

	float slopeYPosAdjusted = slopeYPos;
    if (m_isSideways) {
		int slopeUniqueID = object->m_uniqueID;

		if (it = m_rotatedObjectDeltas.find(slopeUniqueID) != m_rotatedObjectDeltas.end()) {

			GJPointDouble& entry = m_rotatedObjectDeltas[slopeUniqueID];
        	slopeYPosAdjusted -= entry.m_y;
		}
	}

	bool moving = !m_isPlatformer || (fabs(m_platformerXVelocity) >= 0.1f);
	if (m_wasOnSlope && moving) {

		bool isInvalidPos = (m_lastSlopeYPos == slopeYPos) || 
							(m_isSideways && m_lastSlopeYPosRotated == slopeYPosAdjusted);

		bool isClamped = (wasMax && m_slopeWasClampedMax) || (wasMin && m_slopeWasClampedMin);
		bool isValidSlopeMove = (slopeDeltaY != 0.0f) && isClamped && !m_isDashing &&
                         (!m_isPlatformer || fabs(m_platformerXVelocity) > 0.1f);


		if (isInvalidPos || isValidSlopeMove) {
			collide = false;
		}
	}
			
	// Test collision with a widened player hitbox in Platformer,
	// exit if we aren't near the slope at all
    if (m_isPlatformer && collide) {
        CCRect extendedPlayerRect = CCRectMake(
								playerRect.origin.x - 2.0f,
								playerRect.origin.y - 10.0f,
								playerRect.size.width + 4.0f,
								playerRect.size.height + 20.0f
								);

        if (!slopeRect.intersectsRect(extendedPlayerRect)) {
            collide = false;
        }
    }

	// Exit if Dart mode and moving away from the slope
    if (slidingDown && m_isDart && m_holdingJump && isFloorTop == m_isUpsideDown) {
        return;
    }

    if (!collide) {
        return;
    }

    m_currentSlope = object;
    m_slopeAngleRadians = object->getSlopeAngle();
    m_preSlopeObject = m_currentSlope;
	m_preSlopeObjects[object->m_uniqueID] = object;
    m_slopeYOffset = playerSlopeOffset - playerRadius;
    m_isCurrentSlopeTop = isFloorTop;
    m_lastSlopeYPos = slopeYPos;
    m_lastSlopeYPosRotated = slopeYPosAdjusted;
    m_collidingWithSlopeId = object->m_uniqueID;
    m_isGoingDownSlope = slidingDown;
    m_slopeWasClampedMax = wasMax;
    m_slopeWasClampedMin = wasMin;
	double previousTargetSlopeAngle = m_slopeRotation;

	int yDirMod = slidingDown ? flipMod() : -flipMod();
	int dirMod  = movingBackwards ? -yDirMod : yDirMod;
	int xDirMod = isMovingLeft ? -dirMod : dirMod;
	int sidewaysMod = m_isSideways ? -xDirMod : xDirMod;

	// Why did RobTop not just do sidewaysMod * slopeAngle...
    m_slopeRotation = (sidewaysMod * CC_DEGREES_TO_RADIANS(CC_RADIANS_TO_DEGREES(slopeAngle)));

    this->setPosition(ccp(this->getPosition().x, slopeYPos));

    m_isOnSlope = true;

    if (!m_wasOnSlope) {
        m_slopeStartTime = m_totalTime;
        m_yVelocityBeforeSlope = m_yVelocity;
    }

    m_hitSlopeTop = didHitTop;

	bool landedCorrectSide = !didHitTop;
    if (!dontHitGround) {
        if (landedCorrectSide) {
            float yVel = m_yVelocity;
            hitGround(object, false);

            if (
				(!m_isUpsideDown && yVel > 5.0f) ||
				(m_isUpsideDown && yVel < -5.0f)
			) {
                setYVelocity(yVel, 0);
            }

			bool platformerShouldSlide = fabs(CC_RADIANS_TO_DEGREES(m_slopeAngleRadians)) > 40.0f;
			
            if (m_isPlatformer && platformerShouldSlide && yVel < -5.0f && m_platformerXVelocity > 0.0f) {
                m_platformerXVelocity *= 0.5f;
            }

            updateCollide(PlayerCollisionDirection::Bottom, object);

			
            m_lastSlope = object;

            m_slopeAngle = object->getSlopeAngle();
			bool uphill = m_lastSlope->m_slopeUphill;

            m_isSlopeUphillRelative = uphill;

            if (m_isSideways)
                m_isSlopeUphillRelative = !uphill;

            if (m_isSlopeUphillRelative && m_slopeAngle >= 1.0f)
                m_slopeSlideTimer = 3;

			CCPoint slopeLastPos = object->getLastPosition();
			CCPoint slopeCurrPos = object->getRealPosition();
			bool slopeMoved = (slopeCurrPos.x != slopeLastPos.x) || (slopeCurrPos.y != slopeLastPos.y);

            if (slopeMoved) {
				bool posUnchanged = false;
				bool posDecreased = false;
				float slopeDelta = 0.0f;

                if (!m_isUpsideDown) {
                    posUnchanged = slopeCurrPos.y == slopeLastPos.y;
                    posDecreased = slopeCurrPos.y < slopeLastPos.y;
					slopeDelta = slopeCurrPos.y - slopeLastPos.y;
                }
                else {
                    posUnchanged = slopeLastPos.x == slopeCurrPos.x;
                    posDecreased = slopeLastPos.x < slopeCurrPos.x;
					slopeDelta = slopeCurrPos.x - slopeLastPos.x;
                }

				bool positionIncreased = !posDecreased && !posUnchanged;

                if (positionIncreased) m_groundYVelocity = slopeDelta / dt;
            }
        }
        else {
            double clampedYVel = !m_isUpsideDown ? MIN(m_yVelocity, 0.0) : MAX(m_yVelocity, 0.0);
            setYVelocity(clampedYVel, 0);

            m_canJump = false;
            m_onGround = false;
            updateCollide(PlayerCollisionDirection::Top, object);
        }
    }

    if (knockDown) {
        if (!m_isUpsideDown)
            if (m_yVelocity > -2.0f) setYVelocity(-2.0, 0);
        else
            if (m_yVelocity < 2.0f) setYVelocity(2.0, 0);
    }

    if (pushUp) {
        if (!m_isUpsideDown)
            if (m_yVelocity < 2.0f) setYVelocity(2.0, 0);
        else
            if (m_yVelocity > -2.0f) setYVelocity(-2.0, 0);
    }

    m_lastSlopeYVelocity = newSlopeYVelocity;

    float velocityMagnitude = 1.1f;
	velocityMagnitude = MIN(velocityMagnitude, 0.8f / slopeAngle);
    velocityMagnitude *= newSlopeYVelocity * 1.4f;
    if (slidingDown && !backwardsRamp) velocityMagnitude *= -1;

    m_slopeVelocity = velocityMagnitude * flipMod();

    if (m_isPlatformer && didHitTop && m_isBird) {
        m_holdingJump = false;
    }

	// Cube, Robot, and Spider simply face the slope's angle
    if ((!isFlying() && !m_isBall)) {
        updateSlopeRotation(dt);
    }
    else {
		// Ship, Bird, Dart, Swing, and Ball have
		// decreased velocity when exiting the slope
		m_slopeVelocity *= 0.75f;

		if (m_isBall) {
			// Ball mode rotates faster on steeper slopes
			double currentTargetSlopeAngle = m_slopeRotation;
			if (previousTargetSlopeAngle != currentTargetSlopeAngle) {

				float rotationMultiplier = 1.0f / cosf(currentTargetSlopeAngle);
				float max = 2.0f;

				if (rotationMultiplier > max) {
					rotationMultiplier = (rotationMultiplier - 1.0f) * 0.7f + 1.0f;
				}

				stopRotation(false, 0);
				runBallRotation(rotationMultiplier);
			}	
		}
		else updateSlopeRotation(dt);
    }
}

void PlayerObject::unrotateGameplayObject(GameObject* object)
{
    if (m_storedRotatedObjectOffsets.count(object->m_uniqueID) == 0)
        return;

    GJPointDouble& offset = m_storedRotatedObjectOffsets[object->m_uniqueID];

    object->addToTempOffset(-offset.m_x, -offset.m_y);
    object->setLastPosition(object->getLastPosition() + ccp(-offset.m_x, -offset.m_y));

    object->m_startRotationX += 90.0f;
    object->m_startRotationY += 90.0f;
    object->setRRotation(0.0f);

    if (object->getType() == GameObjectType::Slope)
        object->determineSlopeDirection();

    m_storedRotatedObjectOffsets.erase(object->m_uniqueID);
}

void PlayerObject::unrotatePreSlopeObjects()
{
    for (auto& object : m_preSlopeObjects) {
        unrotateGameplayObject(object.second);
    }
}

void PlayerObject::rotateGameplayObject(GameObject* object)
{
    if (m_storedRotatedObjectOffsets.count(object->m_uniqueID) != 0)
        return;

    CCPoint objPos = object->getRealPosition();
    CCPoint plrPos = getPosition();

    float offsetX = (objPos.x - plrPos.x) * cosf(CC_DEGREES_TO_RADIANS(90.0f)) - (objPos.y - plrPos.y) + plrPos.x - objPos.x;
    float offsetY = (objPos.x - plrPos.x) + (objPos.y - plrPos.y) * cosf(CC_DEGREES_TO_RADIANS(90.0f)) + plrPos.y - objPos.y;

    object->addToTempOffset(offsetX, offsetY);
    object->setLastPosition(object->getLastPosition() + ccp(offsetX, offsetY));

    object->m_startRotationX -= 90.0f;
    object->m_startRotationY -= 90.0f;
    object->setRRotation(0);

    object->setObjectRectDirty(true);

    if (object->getType() == GameObjectType::Slope)
        object->determineSlopeDirection();

    m_storedRotatedObjectOffsets[object->m_uniqueID] = GJPointDouble(offsetX, offsetY);
}

void PlayerObject::rotatePreSlopeObjects()
{
    for (const auto& [key, object] : m_potentialSlopeMap)
        rotateGameplayObject(object);
}

bool PlayerObject::handleRotatedCollisionInternal(float dt, GameObject* object, CCRect rect, bool skipCheck, bool skipPre, bool slope)
{
    CCPoint oldPos = getPosition();
    rotateGameplayObject(object);
    rotatePreSlopeObjects();

    bool ret = false;
    if (slope)
        collidedWithSlopeInternal(dt, object, skipPre);
    else
        ret = collidedWithObjectInternal(dt, object, rect, skipCheck);

    CCPoint newPos = getPosition();
    setPosition(ccp(
        oldPos.x + (newPos.y - oldPos.y),
        oldPos.y - (newPos.x - oldPos.x)
    ));

    unrotateGameplayObject(object);
    unrotatePreSlopeObjects();
    return ret;
}

bool PlayerObject::handleRotatedObjectCollision(float dt, GameObject* object, CCRect rect, bool skipCheck)
{
    return handleRotatedCollisionInternal(dt, object, rect, skipCheck, false, false);
}

    return collidedWithObject(dt, object, CCRectZero, false);
}

bool PlayerObject::collidedWithObject(float dt, GameObject *object, cocos2d::CCRect *rect, bool skipCheck)
{
    if (m_isSideways)
        return handleRotatedCollisionInternal(dt, object, rect, skipCheck, false, false);
    else
        return collidedWithObjectInternal(dt, object, rect, skipCheck);
}

bool PlayerObject::collidedWithObject(float dt, GameObject* object)
{
    return collidedWithObject(dt, object, CCRectZero, false);
}

void PlayerObject::handleRotatedSlopeCollision(float dt, GameObject* object, bool skipPre)
{
    handleRotatedCollisionInternal(dt, object, CCRectZero, false, skipPre, true);
}

void PlayerObject::collidedWithSlope(float dt, GameObject *object, bool skipPre)
{
    if (m_isSideways)
        handleRotatedSlopeCollision(dt, object, skipPre);
    else
        collidedWithSlopeInternal(dt, object, skipPre);
}

/*
    Landing spot calculation for the spider game mode
    and spider orbs/pads.
*/
void PlayerObject::spiderTestJumpInternal(bool isRetry)
{
    if (m_isDead || m_isLocked || m_isRespawning)
        return;

    float hazardRectWidth = m_playerScale * 8.0f;
    bool notAffectedByDualGrounds = m_isSideways || m_gameLayer->m_gameState.m_isFreeMode || isInBasicMode();

    CCRect playerRect = getObjectRect();
    CCRect solidCheckRect = playerRect;

    float minTeleport = 0.0f;
    float maxTeleport = 0.0f;
    float limit = 100.0f * 30.0f;

    // Teleport limit is 100 blocks in the direction of travel
    // when not affected by ground or ceiling, clamped to
    // the ground Y (90) or world start (0).
    if (m_isSideways) {
        maxTeleport = getPosition().x + limit;
        minTeleport = MAX(0.0f, getPosition().x - limit);
    }
    else if (notAffectedByDualGrounds) {
        minTeleport = MAX(90.0f, getPosition().y - limit);
        maxTeleport = getPosition().y + limit;
    }
    else {
        minTeleport = m_gameLayer->getMinPortalY();
        maxTeleport = m_gameLayer->getMaxPortalY();
    }

    float tolerance = 2.0f;

    // The solidCheckRect is used for the hit test.
    // In normal orientation, the rect stretches from 2 points
    // below the player's head to the max teleport Y,
    // and spans half the player's width + 1.   

    if (!m_isUpsideDown) {
        if (!m_isSideways) {
            float topEdge = solidCheckRect.origin.y + solidCheckRect.size.height - tolerance;
            solidCheckRect.origin.y = topEdge;
            solidCheckRect.size.height = maxTeleport - topEdge;
        }
        else {
            float rightEdge = solidCheckRect.origin.x + solidCheckRect.size.width - tolerance;
            solidCheckRect.origin.x = rightEdge;
            solidCheckRect.size.width = maxTeleport - rightEdge;
        }
    }
    else {
        if (!m_isSideways) {
            float bottomEdge = solidCheckRect.origin.y;
            solidCheckRect.origin.y = minTeleport;
            solidCheckRect.size.height = (bottomEdge - minTeleport) + tolerance;
        } else {
            float leftEdge = solidCheckRect.origin.x;
            solidCheckRect.origin.x = minTeleport;
            solidCheckRect.size.width = (leftEdge - minTeleport) + tolerance;
        }
    }

    // The hazardRect is used to test if a hazard blocks the nearest
    // landing spot. It is the same as the one for solid objects
    // but shifted down to the player's feet, leaving a gap at the top
    // about of about the height of the player hitbox.
    // The width is 8 points for normal size and 4.8 points when mini.
    CCRect hazardRect = solidCheckRect;

    if (!m_isSideways) {
        hazardRect.size.width = playerRect.size.width;
        hazardRect.origin.x = playerRect.origin.x;
    }
    else {
        hazardRect.size.height = playerRect.size.height;
        hazardRect.origin.y = playerRect.origin.y;
    }

    // extraCheckRect is the wider version of solidCheckRect (player width + 4, left-aligned).
    // It's used instead of the normal solid rect if no solids were found but hazards were.

    // The normal solid rect covers only the half of the player in the travel
    // direction (going right: the right half, plus 1 past the edge), so a solid
    // on the trailing half is missed. If a hazard is closer than the
    // landing found with that rect, the function reruns with this wider rect
    // to see whether a solid is actually nearer than the hazard.
    // If the hazard is still closer on the retry, the spider lands on it.

    CCRect extraCheckRect = hazardRect;
    double extraTolerance = 4.0f;

    if (!m_isSideways)
        extraCheckRect.size.width += extraTolerance;        
    else
        extraCheckRect.size.height += extraTolerance;

    if (!m_isSideways) {
        hazardRect.size.width = hazardRectWidth;
        hazardRect.origin.x += (solidCheckRect.size.width - hazardRectWidth) * 0.5f;
    }
    else {
        hazardRect.size.height = hazardRectWidth;
        hazardRect.origin.y += (solidCheckRect.size.height - hazardRectWidth) * 0.5f;
    }

    // more reassigning because robtop is weird and likes messy code (joke)
    if (m_isPlatformer) {
        if (!m_isSideways) {
            solidCheckRect.size.width -= 2.0f;
            solidCheckRect.origin.x += 1.0f;
        }
        else {
            solidCheckRect.size.height -= 2.0f;
            solidCheckRect.origin.y += 1.0f;
        }
    }
    else {
        if (!m_isSideways) {
            solidCheckRect.size.width = (playerRect.size.width * 0.5f) + 1.0f;
            solidCheckRect.origin.x = !m_isGoingLeft
                ? playerRect.origin.x + (playerRect.size.width * 0.5f)
                : playerRect.origin.x - (playerRect.size.width * 0.5f) - 1.0f;
        }
        else {
            solidCheckRect.size.height = (playerRect.size.height * 0.5f) + 1.0f;
            solidCheckRect.origin.y = !m_isGoingLeft
                ? playerRect.origin.y + (playerRect.size.height * 0.5f)
                : playerRect.origin.y - (playerRect.size.height * 0.5f) - 1.0f;
        }
    }

    CCArray* staticObjects = m_gameLayer->staticObjectsInRect(solidCheckRect, true);
    CCArray* damagingObjects = m_gameLayer->damagingObjectsInRect(hazardRect, true);

    int (*compareFunc)(const void*, const void*);

    if (m_isSideways)
        compareFunc = !m_isUpsideDown ? boxCompMinX : boxCompMaxX;
    else
        compareFunc = !m_isUpsideDown ? boxCompMin : boxCompMax;

    bool onlyFoundDamagingObjects = staticObjects->count() == 0 && damagingObjects->count() != 0;

    // Skip retry if we only found damaging objects in the way
    if (onlyFoundDamagingObjects || isRetry) {
        isRetry = true;
        staticObjects = m_gameLayer->staticObjectsInRect(extraCheckRect, true);
    }

    // Sort them in order of nearest first so the
    // spider lands on the closest block
    if (staticObjects->count())
        qsort(staticObjects->data->arr, staticObjects->data->num, sizeof(GameObject*), compareFunc);

    if (damagingObjects->count())
        qsort(damagingObjects->data->arr, damagingObjects->data->num, sizeof(GameObject*), compareFunc);

    float prevLandY = 0.0f;
    float landY = 0.0f;
    
    if (onlyFoundDamagingObjects) {
        // Travel only contains hazards; go to it.
        GameObject* nearest = (GameObject*)damagingObjects->objectAtIndex(0);
        CCPoint nearestPos = nearest->getRealPosition();
        landY = !m_isSideways ? nearestPos.y : nearestPos.x;
    }
    else {
        CCPoint playerPos = getPosition();

        int i = 0;
        for (i = 0; i < staticObjects->count(); i++) {

            GameObject* obj = (GameObject*)staticObjects->objectAtIndex(i);
            bool checkingSlope = false;
            
            if (!m_isUpsideDown) {
                CCRect rect = obj->getObjectRect();
                
                if (!m_isSideways)
                    landY = rect.getMinY() - (playerRect.size.height * 0.5f);
                else
                    landY = rect.getMinX() - (playerRect.size.width * 0.5f);
            }
            else {
                CCRect rect = obj->getObjectRect();

                if (!m_isSideways)
                    landY = rect.getMaxY() + (playerRect.size.height * 0.5f);
                else
                    landY = rect.getMaxX() + (playerRect.size.width * 0.5f);
            }

            if (obj->getType() == GameObjectType::Slope) {
                CCPoint pos = obj->getRealPosition();

                if (this->m_isSideways)
                    rotateGameplayObject(obj);

                // Landing on the angled surface of a slope
                if (m_isUpsideDown != obj->slopeFloorTop()) {
                    checkingSlope = true;

                    float slopeY = obj->slopeYPos(playerPos.x);
                    CCPoint slopePos = obj->getRealPosition();

                    if (!m_isSideways)
                        landY = (pos.y + slopeY - slopePos.y) + ((playerRect.size.height * 0.5f) * -flipMod());
                    else
                        landY = (pos.x + slopeY - slopePos.y) + ((playerRect.size.width * 0.5f)  * -flipMod());
                }

                if (m_isSideways)
                    unrotateGameplayObject(obj);
            }

            float yPos = !m_isSideways ? playerPos.y : playerPos.x;

            if ((!m_isUpsideDown && landY < (yPos - 10.0f)) ||
                (m_isUpsideDown  && landY > (yPos + 10.0f))
            ) continue;

            if (m_isPlatformer && !checkingSlope) break;

            // In classic mode, the check runs only for objects 
            // ahead of the player in the travel direction.
            if (!m_isPlatformer) {

                if (!m_isGoingLeft) {
                    CCRect objRect = obj->getObjectRect();

                    float minX = !m_isSideways ? objRect.getMinX() : objRect.getMinY();
                    float x    = !m_isSideways ? playerPos.x : playerPos.y;

                    if (minX <= x) break;
                }
                if (m_isGoingLeft) {
                    CCRect objRect = obj->getObjectRect();

                    float maxX = !m_isSideways ? objRect.getMaxX() : objRect.getMaxY();
                    float x    = !m_isSideways ? playerPos.x : playerPos.y;

                    if (maxX >= x) break;
                }

            }

            // Second loop, test for a hit to find landing spot

            bool hit = false;

            for (int j = 0; j < staticObjects->count(); j++) {
                GameObject* innerObj = (GameObject*)staticObjects->objectAtIndex(j);

                // Skip self
                if (j == i) continue;

                if (!m_isSideways)
                    playerRect.origin.y = landY - (playerRect.size.height * 0.5f);
                else
                    playerRect.origin.x = landY - (playerRect.size.width * 0.5f);

                CCRect objRect = innerObj->getObjectRect();
                
                // Shrink the block's
                if (!checkingSlope) { 
                    if (!m_isSideways) {
                        objRect.size.height -= 4.0f;
                        objRect.origin.y += 2.0f;
                    }
                    else {
                        objRect.size.width -= 4.0f;
                        objRect.origin.x += 2.0f;
                    }
                }

                if (objRect.intersectsRect(playerRect)) {
                    if (checkingSlope) {
                        if (prevLandY != 0.0f) {
                            landY = !m_isUpsideDown ? MIN(landY, prevLandY) : MAX(landY, prevLandY);
                        }
                    }
                    else {
                        landY = prevLandY;
                    }

                    hit = true;
                    prevLandY = landY;
                    break;
                }
            }
            if (!hit) break;
        }

        // If we had to check every object, mark landY as not found
        if (i >= staticObjects->count()) landY = 0.0f;
    }

    // Set landY to the max/min teleport if no block was found
    if (!m_isPlatformer || prevLandY == 0.0f) {
        if (landY == 0.0f) {
            float h = !m_isSideways ? (playerRect.size.height) : (playerRect.size.width);
            landY = m_isUpsideDown ? (minTeleport + h * 0.5f) : (maxTeleport - h * 0.5f);
        }
    }
    else {
        bool prevIsCloser = m_isUpsideDown ? (prevLandY > landY) : (prevLandY < landY);
        if (prevIsCloser || landY == 0.0f) landY = prevLandY;
    }

    // Found both solids and hazards in the travel rect.
    // Check for prevention of the spider teleporting past a 
    // spike to a solid surface.
    if (!onlyFoundDamagingObjects && damagingObjects->count() != 0) {
        GameObject* nearestHazard = (GameObject*)damagingObjects->objectAtIndex(0);
        CCPoint nearestHazardPos = nearestHazard->getRealPosition();

        float nearestHazardY = !m_isSideways ? nearestHazardPos.y : nearestHazardPos.x;

        // If the nearest hazard is closer than landing spot,
        // force landY to become that to prevent teleportation
        // past the spike.
        if ((!m_isUpsideDown && nearestHazardY < landY) ||
            (m_isUpsideDown && nearestHazardY > landY))
        {
            if (!isRetry) {
                spiderTestJumpInternal(true);
                return;
            }

            landY = nearestHazardY;            
        }
    }

    CCPoint landPos = getPosition();
    CCPoint oldPos = landPos;

    if (!m_isSideways)
        landPos.y = landY;
    else
        landPos.x = landY;

    setPosition(landPos);

    flipGravity(!m_isUpsideDown, true);
    setYVelocity(-flipMod(), 36); // velocity becomes +1/-1

    m_isGroundedSinceLastFlip = false; // TODO: find better rename (particle related I think)
    m_holdingJump = false;

    resetCollisionLog(true);

    if (!m_isSideways)
        m_position.y = landPos.y;
    else
        m_position.x = landPos.x;

    m_lastSpiderFlipTime = m_totalTime;

    playSpiderDashEffect(oldPos, landPos);

    if (notAffectedByDualGrounds && m_gameLayer != NULL) {
        m_gameLayer->checkCameraLimitAfterTeleport(this, 60.0f);
    }
}

void PlayerObject::spiderTestJump(bool dynamic)
{
	spiderTestJumpInternal(dynamic);

	if (m_gameLayer)
		gameEventTriggered((int)GJGameEvent::SpiderTeleport, 0);

	if (isInBasicMode()){

		int rotation = 0; // why int robtop, why int

		if (!m_isUpsideDown)
			rotation = m_isSideways ? 270.0f : 0.0f;
		else
			rotation = m_isSideways ? 90.0f : 180.0f;

		setRotation(rotation);
	}
}

/*
	The central vertical physics updater that handles
	every game mode. Called at the beginning of the physics
	update branch in PlayerObject::update.
*/
void PlayerObject::updateJump(float dt)
{
	bool holdingLeft = m_holdingLeft;
	bool holdingRight = m_holdingRight;

    if (m_holdingLeft && m_holdingRight) {

        if (m_leftPressedFirst)
            holdingRight = false;
        else
            holdingLeft = false;
    }

    if (m_isPlatformer && m_isOnSlope) {
        float slopeAngleDeg = fabsf(CC_RADIANS_TO_DEGREES(m_slopeAngleRadians));
        if (slopeAngleDeg >= 80.0f || slopeAngleDeg >= 40.0f && m_currentSlope->m_isIceBlock)
            m_canJump = false;
    }

    m_antiCheatValue = m_canJump ? 213 : 0;

	bool couldJump = m_canJump;
	bool isHoldingJump = m_holdingJump;

    if (m_isRobot && !m_isJumpUnused)
        isHoldingJump = false;

	float gravity = (m_isBall || isFlying() || m_isSpider)
					? 0.958199f  // ship, UFO, wave, swing, ball, spider
					: m_gravity; // cube, robot

	float modifiedGravity = (m_gravityMod != 1.0f)
					? gravity * m_gravityMod
					: gravity;

	float scaleMod = (m_playerScale == 1.0f) ? 1.0f : 0.8f;

	// flying game mode physics (ship, UFO, wave, swing)
    if (isFlying()) {

        if (m_playerScale != 1.0f)
            scaleMod = 0.85f;

        float maxYVel =  8.0f / scaleMod;
        float minYVel = -6.4f / scaleMod;

		bool shouldRecapVelocity = false;
		if (!m_isUpsideDown) {
			if ((m_yVelocity >= 0.0f && m_yVelocity < maxYVel) || (m_yVelocity <= 0.0f && m_yVelocity > minYVel))
				shouldRecapVelocity = true;			
		}
		else {
			if ((m_yVelocity <= 0.0f && m_yVelocity > -maxYVel) || (m_yVelocity >= 0.0f && m_yVelocity < -minYVel))
				shouldRecapVelocity = true;
		}

		// reapply terminal velocity cap if it
		// has been uncapped by certain orbs or pads (ex.: red orb/pad, black orb)
		if (shouldRecapVelocity)
			m_isVelocityUncapped = false;

		if (m_isShip) {

			float shipMod = 1.0f;

			if (m_holdingJump && !m_isVelocityUncapped)
				shipMod = -1.0f;
			else {

				if (m_isVelocityUncapped)
				{
					if (m_isUpsideDown)
						shipMod = (m_yVelocity > 0.0f) ? -1.0f : 0.8f;
					else
						shipMod = (m_yVelocity < 0.0f) ? -1.0f : 0.8f;
				}
				else shipMod = 0.8f;

				if (!m_holdingJump && !playerIsFallingBugged())
					shipMod = 1.2f;
			}
			if (m_isPlatformer) modifiedGravity *= 0.8f;
			if (shipMod >= 0.0f) gravity = modifiedGravity;

			float boostMod = (m_holdingJump && playerIsFallingBugged())
								? 0.5f
								: 0.4f;

			addToYVelocity( -((gravity * dt * flipMod() * shipMod * boostMod) / scaleMod), 64);

			if (m_holdingJump) m_onGround = false;

			if (m_gameLayer && m_wasHoldingJump != m_holdingJump) {
				if (m_holdingJump)
					gameEventTriggered((int)GJGameEvent::ShipBoostStart, 0);
				else
					gameEventTriggered((int)GJGameEvent::ShipBoostEnd, 0);				
			}
		}
		else if (m_isBird) {

			if (m_isJumpUnused && m_holdingJump) {
				m_isJumpUnused = false;

				float birdScaleMod = (m_playerScale == 1.0f) ? 7.0f : 8.0f;
				double birdJumpVel = (birdScaleMod * flipMod() * scaleMod);

				if (
					( m_isUpsideDown && birdJumpVel < m_yVelocity) ||
					(!m_isUpsideDown && birdJumpVel > m_yVelocity)
				) {
					setYVelocity(birdJumpVel, 7);

					if (m_wasOnSlope || m_isOnSlope) {

						if ( m_slopeVelocity > 0.0 ) {

							double max = m_yVelocity * 1.4f;

							addToYVelocity(m_slopeVelocity * 0.5f, 8);
							setYVelocity(MIN(m_yVelocity, max), 9);
						}
					}
				}

				playBurstEffect();

				if (m_gameLayer)
					gameEventTriggered((int)GJGameEvent::UFOJump, 0);				
			}

			float birdMod = playerIsFallingBugged() ? 0.8f : 1.2f;
			addToYVelocity( -((modifiedGravity * dt * flipMod() * birdMod * 0.5f) / scaleMod), 66);

			if (m_holdingJump) m_onGround = false;
		}
		else if (m_isDart) {

			float dirMod = m_holdingJump ? 1.0f : -1.0f;
			setYVelocity(flipMod() * 8.0f * dirMod, 11);

			double xVelocity = m_playerSpeed * m_speedMultiplier;
			float dirMod2 = m_holdingJump ? 1.0f : -1.0f; // why?

			setYVelocity(xVelocity * flipMod() * dirMod2, 12);

			if (m_gameLayer && m_wasHoldingJump != m_holdingJump) {
				if (m_holdingJump)
					gameEventTriggered((int)GJGameEvent::WavePush, 0);
				else
					gameEventTriggered((int)GJGameEvent::WaveRelease, 0);
			}
		}
		else if (m_isSwing) {

			if (m_isJumpUnused && m_holdingJump)
			{
				m_isJumpUnused = false;
				float preFlipYVelocity = m_yVelocity;

				flipGravity(!m_isUpsideDown, true);
				setYVelocity(preFlipYVelocity * 0.8f, 10);

				if (m_gameLayer) gameEventTriggered((int)GJGameEvent::SwingSwitch, 0);
			}

			float swingScaleMod = (m_playerScale == 1.0f) ? 0.4 : 0.6;
			addToYVelocity(-(swingScaleMod * (modifiedGravity * dt * flipMod())), 67);

			if (m_holdingJump) m_onGround = false;
			scaleMod = 1.0f;
		}

		float modeScale = m_isSwing ? 1.0f : 0.8f;

		// terminal velocity clamping for ship, UFO, and swing
        if (!m_isVelocityUncapped && !m_isDart) {
			if (!m_isUpsideDown) {
				setYVelocity(MAX(m_yVelocity, (double)modeScale * -8.0f / scaleMod), 13);
				setYVelocity(MIN(m_yVelocity, (double)8.0f / scaleMod), 14);
			}
			else {
				setYVelocity(MAX(m_yVelocity, (double)-8.0f / scaleMod), 15);
				setYVelocity(MIN(m_yVelocity, (double)modeScale * 8.0f / scaleMod), 16);
			}
		}
		
		if (playerIsFallingBugged())
			m_isJumping = false;
    }
	else { 
		// ground mode physics block (cube, ball, robot, spider)

		float groundModeGravityScale = 1.0f;
		if (m_isBall || m_isSpider || m_isSwing) // m_isSwing ? bruh
			groundModeGravityScale = 0.6f;
		else if (m_isRobot)
			groundModeGravityScale = 0.9f;


		bool isSlopeForcedMovement;
		bool canJumpDuringSlopeForce;

		if ((m_slopeForceLeft && !holdingLeft) || (m_slopeForceRight && !holdingRight)) {
			if (m_isSlidingRight != m_slopeForceLeft && !m_isSlopeUphillRelative)
				m_slopeSlideTimer = m_isSlopeUphillRelative;

			isSlopeForcedMovement = true;
			canJumpDuringSlopeForce = m_slopeSlideTimer <= 1;
		} else {
			isSlopeForcedMovement = false;
			canJumpDuringSlopeForce = true;
		}

		if (isHoldingJump && m_canJump)
		{
			if (m_isSpider && !m_isDashing) {
				spiderTestJump(false);
			}
			else if (!m_isDashing && (!m_isPlatformer || canJumpDuringSlopeForce)) {

				m_isJumping = true;
				m_onGround = false;
				m_canJump = false;
				m_isJumpUnused = false;
				m_robotBoostInvalidated = false; // this too
				m_robotBoostCharge = 0.0;

				if (!m_slopeForceLeft && !m_slopeForceRight && m_slopeSlideTimer > 0)
				{
					m_slopeSlideTimer = 0;
					m_slopeForceEndTime = m_totalTime;
				}

				float jumpVelocity = m_yStart;

				if (m_isRobot)
					jumpVelocity *= 0.5f;

				bool triggeredAntiCheat = false;
				if (m_antiCheatValue != 213)
				{
					triggeredAntiCheat = true;
					jumpVelocity = 9999.0f;
					m_isVelocityUncapped = true;
				}

				if (m_isPlatformer && isSlopeForcedMovement) {

					if (m_forceLowFriction)
                    {
						double xVelocity = m_playerSpeed * m_speedMultiplier;
						if (fabs(m_platformerXVelocity) > xVelocity) {
							jumpVelocity += fabs(m_platformerXVelocity) / xVelocity;
						}
					}
					else if (m_slopeSlideTimer > 0) {
						jumpVelocity *= (1.0f - (m_slopeSlideTimer * 0.3f));
					}

					m_slopeSlideTimer++;
				}

				setYVelocity(((jumpVelocity * flipMod()) * scaleMod), 2);
				if (m_wasOnSlope || m_isOnSlope) {

					if (m_slopeVelocity * flipMod() > 0.0f) {

						if (!m_isPlatformer || fabs(m_platformerXVelocity) > 4.0f) {

							double threshold = m_yVelocity * 1.4f;
							float modifiedSlopeYVel = getModifiedSlopeYVel();

							if (m_isBall) modifiedSlopeYVel = m_slopeVelocity;
							
							addToYVelocity(modifiedSlopeYVel * 0.25f, 60);

							if (!m_isUpsideDown)
								setYVelocity(MIN(m_yVelocity, threshold), 3);
							else
								setYVelocity(MAX(m_yVelocity, threshold), 4);
						}
					}
				}
				m_shouldTryPlacingCheckpoint = true;

                // TODO: FIX THIS!!!!!

				// WARNING: this timestamp method is not likely to be 100% equivalent. Please
				// look into _ftime64 for exactness if truly needed.
				auto now = std::chrono::system_clock::now().time_since_epoch();
				double seconds = std::chrono::duration<double>(now).count();
				m_lastJumpTime = std::floor(seconds * 1000.0) / 1000.0;

				incrementJumps();

				if (m_isBall) {

					flipGravity(!m_isUpsideDown, true);
					m_yVelocity *= 0.6f;
					m_isGroundedSinceLastFlip = false;
					m_holdingJump = false;
				}
				else if (!m_isRobot && !m_isSpider)
					runRotateAction(true, 11);

				if (m_isRobot)
					m_robotSprite->tweenToAnimation("jump_loop", 0.1f);

				if (m_gameLayer) {
					bool isCube = isInNormalMode();

					if (isCube)           gameEventTriggered((int)GJGameEvent::NormalJump, 0);
					else if (m_isRobot)   gameEventTriggered((int)GJGameEvent::RobotBoostStart, 0);
					else if (m_isBall)    gameEventTriggered((int)GJGameEvent::BallSwitch, 0);					
				}

				#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)

				if (!triggeredAntiCheat && !couldJump) {
					GM->setGameVariable(kGVCheckIfServerOnline, true);				
				}

				#endif

				if (m_isPlatformer) animatePlatformerJump(1.0f);
			}
		}
		else {
			if (m_isJumping) {

				if (m_isRobot && m_holdingJump && !m_robotBoostInvalidated) {
					if (m_robotBoostCharge < 1.5f) {
						m_robotBoostCharge += dt * 0.1f;
						addToYVelocity(modifiedGravity * dt * flipMod() * groundModeGravityScale, 61);
					}
				}

				addToYVelocity(-(groundModeGravityScale * modifiedGravity * dt * flipMod()), 62);

				if (m_isRobot && m_robotBoostInvalidated && !m_wasRobotBoostInvalidated && m_gameLayer)
					gameEventTriggered((int)GJGameEvent::RobotBoostStop, m_wasRobotBoostInvalidated);

				if (playerIsFallingBugged() || m_isPlatformer && !playerIsMovingUp() )
				{
					m_isJumping = false;
					m_onGround = false;
					m_maybeIsFalling = true;
					m_fallStartY = getPosition().y;

					if (m_isRobot) {

						m_robotSprite->tweenToAnimation("fall_loop", 0.1f);
						if (!m_robotBoostInvalidated && m_gameLayer)
						gameEventTriggered((int)GJGameEvent::RobotBoostStop, m_robotBoostInvalidated);
					}
					else if (m_isSpider) {

						m_spiderSprite->tweenToAnimation("fall_loop", 0.1f);
					}
					
				}
			}
			else {
				if (m_canJump)
					m_fallStartY = getPosition().y;

				if (playerIsFallingBugged() && (!m_isPlatformer || m_totalTime - m_lastLandTime >= 0.050000004f || !canJumpDuringSlopeForce)) {
					m_canJump = false;
				}

				addToYVelocity(-(groundModeGravityScale * modifiedGravity * dt * flipMod()), 63);

				// terminal velocity clamping for cube, ball, robot, and spider
				if (!m_isUpsideDown)
					setYVelocity(MAX(m_yVelocity, -15.0), 5);
				else
					setYVelocity(MIN(m_yVelocity, 15.0), 6);

				if (playerIsFalling(-0.25f)
				&& !m_isBall
				&& !m_isSpider
				&& !m_isRobot
				&& !m_isRotating
				&& !m_isOnSlope
				&& !m_isCollidingWithSlope
				&& (!m_isPlatformer || !m_onGround) )
				{
					runRotateAction(true, 12);
				}

				if (playerIsFallingBugged()) {

					if (m_isUpsideDown ? m_yVelocity > 4.0f : m_yVelocity < -4.0f) {
                        
						if (m_isRobot && m_onGround && !m_specialGroundHit) {
							m_robotSprite->tweenToAnimation("fall_loop", 0.1f);
						}
						else if (m_isSpider && m_onGround && !m_specialGroundHit)
							m_spiderSprite->tweenToAnimation("fall_loop", 0.1f);
						m_onGround = false;
					} 
				}
			}							
		}
	}

	m_wasHoldingJump = m_holdingJump;
    m_wasRobotBoostInvalidated = m_robotBoostInvalidated;
}

void PlayerObject::bumpPlayer(float bumpMod, int objectType, bool noEffects, GameObject* object)
{

    GameObjectType type = (GameObjectType)objectType;
    
    if (m_isPlatformer || !m_fixRobotJump)
        m_robotBoostInvalidated = true; // This line prevents the robot from
                                        // boosting abnormally high when holding to jump
                                        // at the edge of a jump pad.

    if (type == GameObjectType::SpiderPad) {
        if (object) {
            if (
                (!m_isSideways && object->isFacingDown() != m_isUpsideDown) ||
                (m_isSideways && object->isFacingLeft() != m_isUpsideDown)
            ) {
                flipGravity(!m_isUpsideDown, true);
            }
        }

        spiderTestJump(false);
        playBumpEffect((int)GameObjectType::SpiderPad, object);
        return;
    }

    propellPlayer(bumpMod, noEffects, objectType);

    if (m_isPlatformer && !m_isRotating) {
        float scale = (type == GameObjectType::RedJumpPad)
                    ? 1.2f
                    : 1.0f;

        animatePlatformerJump(scale);
    }

    if (type == GameObjectType::RedJumpPad) {
        m_isVelocityUncapped = true;
        m_lastGroundedPos = CCPointZero;
    }
    else
        m_isVelocityUncapped = false;
}

void PlayerObject::touchedObject(GameObject* object)
{
    int id = object->m_objectID;

    if (id == kObjectAllowHeadHitModifier) {
        m_allowHeadHitTimer = 2;
    }
    else if (id == kObjectFlipModifier) {
        m_flipBlockTimer = 2; 
    }
    else if (id == kObjectForceCircle || id == kObjectForceBlock) {
        m_forceTimer = 2;

        ForceBlockGameObject* forceBlock = (ForceBlockGameObject*)object;

        int forceID = forceBlock->m_forceID;

        if (forceID > 0) {
            if (m_activeForceIDs[forceID])
                return;

            m_activeForceIDs[forceID] = true;
        }

        m_forceVector += forceBlock->calculateForceToTarget(this);

        float length = m_forceVector.getLength();

        if (length > 9999.0f) {
            m_forceVector *= 9999.0 / length;
        }
    }
    else if (id == kObjectNoAutoJumpModifier) {
        m_noAutoJumpTimer = 2;
    }
    else if (id == kObjectDashStopModifier) {
        if (m_isDashing) {
            stopDashing();
            m_holdingJump = false;
        }
    }
    else if (kObjectAllowDartSlideModifier) {
        m_allowDartSlideTimer = 2;
    }
}

bool PlayerObject::switchedDirTo(PlayerButton button)
{
    if (!m_inputsLocked) {
        m_holdingButtons[static_cast<int>(PlayerButton::Right)] = button == PlayerButton::Right;
        m_holdingButtons[static_cast<int>(PlayerButton::Left)]  = button == PlayerButton::Left;
    }

    if (!m_controlsDisabled) {
        if (button == PlayerButton::Right) {
            m_holdingRight = true;
            m_leftPressedFirst = false;

            if (m_applySlideBoost && m_isSlidingRight) {
                m_applySlideBoost = false;
                m_slideBoostValue = 0.0f;
            }

            if (m_platformerXVelocity >= 0.0f)
                return true;
        }
        else { // left
            m_holdingLeft = true;
            m_leftPressedFirst = true;

            if (m_applySlideBoost && !m_isSlidingRight) {
                m_applySlideBoost = false;
                m_slideBoostValue = 0.0f;
            }

            if (m_platformerXVelocity <= 0.0f)
                return true;
        }

        m_forceLowFriction = false;
        return true;
    }

    return false;
}

bool PlayerObject::releaseButton(PlayerButton button)
{
    if ((int)button == 5) // TODO: add 5 to enum
    {
        releaseButton(PlayerButton::Left);
        releaseButton(PlayerButton::Right);
        return !m_controlsDisabled;
    }

    if (!m_inputsLocked)
        m_holdingButtons[(int)button] = false;

    if (m_controlsDisabled)
        return false;

    if (m_holdingJump)
        placeStreakPoint();

    switch (button)
    {
        case PlayerButton::Jump:
            m_touchedPad = true;
            m_holdingJump = false;
            m_isJumpUnused = false;
            if (m_isDashing)
                stopDashing();
            break;
        case PlayerButton::Left:
            m_holdingLeft = false;
            if (m_platformerXVelocity < 0.0f)
                m_forceLowFriction = false;
            break;
        case PlayerButton::Right:
            m_holdingRight = false;
            if (m_platformerXVelocity > 0.0f)
                m_forceLowFriction = false;
            break;
    }
    return true;
}

void PlayerObject::releaseAllButtons()
{
    releaseButton(PlayerButton::Jump);
    releaseButton(PlayerButton::Left);
    releaseButton(PlayerButton::Right);
    releaseButton((PlayerButton)5); // Unknown/unused, might have also been an enum value
}

void PlayerObject::lockPlayer()
{
	if (m_isDart)
		placeStreakPoint();

	m_isLocked = true;

	stopRotation(true, 100);
	releaseButton(PlayerButton::Jump);
	deactivateParticle();

	m_onGround = false;

	if (m_isDart)
		fadeOutStreak2(0.4f);
}

void PlayerObject::disablePlayerControls()
{
    m_controlsDisabled = false;
    m_inputsLocked = true;

    releaseButton(PlayerButton::Jump);
    releaseButton(PlayerButton::Left);
    releaseButton(PlayerButton::Right);
    releaseButton((PlayerButton)5);

	m_controlsDisabled = true;
    m_inputsLocked = false;
}

std::string getFrameForStreak(ShipStreak streak, float totalTime)
{
    float frameTime = getFrameTimeForStreak(streak);
    int frameCount = getFramesForStreak(streak);
    int frame = (int)floorf(totalTime / frameTime) % frameCount + 1;

    // RobTop used fmt::BasicWriter/MemoryWriter in the source.
    // Using the newer fmt::format for compatibility with the Geode SDK.
    // Same behavior.
    return fmt::format("shipfire{:02}_{:03}.png", (int)streak, frame);
    // TODO: maybe revisit this?
}

void PlayerObject::setupStreak()
{
    m_playerStreak = MIN(MAX(GM->m_playerStreak.value(), 1), kMaxPlayerStreak);
    m_hasGlow = GM->m_playerGlow;

    CCString* streakName = CCString::createWithFormat("streak_%02d_001.png", m_playerStreak);

    m_streakStrokeWidth = 10.0f;

    float fade = 0.3f;

    switch (m_playerStreak) {
        case 2:
        case 7:
            m_streakStrokeWidth = 14.0f;
            m_disableStreakTint = true;
            fade = 0.3f;
            break;
        case 3:
            m_streakStrokeWidth = 8.5f;
            fade = 0.3f;
            break;
        case 4:
            fade = 0.4f;
            break;
        case 5:
            m_streakStrokeWidth = 5.0f;
            m_alwaysShowStreak = true;
            fade = 0.6f;
            break;
        case 6:
            m_alwaysShowStreak = true;
            m_streakStrokeWidth = 3.0f;
            fade = 1.0f;
            break;
    }

    m_regularTrail = CCMotionStreak::create(fade, 5.0f, m_streakStrokeWidth, ccWHITE, streakName->getCString());
    
    if ((ShipStreak)m_playerStreak == ShipStreak::ShipFire6)
        m_regularTrail->enableRepeatMode(0.1f);

    m_regularTrail->m_fMaxSeg = 50.0f;
    m_parentLayer->addChild(m_regularTrail, -2);

    ShipStreak type = (ShipStreak)GM->m_playerShipFire.value();

    if (type > ShipStreak::ShipFire6)
        type = ShipStreak::ShipFire1;

    m_shipStreakType = (ShipStreak)type;

    if (m_shipStreakType > ShipStreak::ShipFire1) {
        float fadeTime = 0.0f;
        float strokeWidth = 0.0f;

        getSettingsForStreak((int)m_shipStreakType, 1.6f, 1.0f, fadeTime, strokeWidth);

        std::string frame = getFrameForStreak(m_shipStreakType, 0.0f);

        CCTexture2D* streakTexture = CCTextureCache::sharedTextureCache()->addImage(frame.c_str(), false);
        m_shipStreak = CCMotionStreak::create(fadeTime, 1.0f, strokeWidth, ccWHITE, streakTexture);
        m_parentLayer->addChild(m_shipStreak, -3);

        m_shipStreak->m_bDontOpacityFade = true;
        m_shipStreak->m_fMaxSeg = 50.0f;

        ccBlendFunc blend = ccBlendFunc(GL_SRC_ALPHA, GL_ONE);
        m_shipStreak->setBlendFunc(blend);
    }

    ccBlendFunc blend = ccBlendFunc(GL_SRC_ALPHA, GL_ONE);

    m_regularTrail->setBlendFunc(blend);
    
    HardStreak* waveTrail = HardStreak::create();
    m_waveTrail = waveTrail;

    m_parentLayer->addChild(waveTrail, -3);

    if (GM->m_playerColor.value() != 15 || m_switchWaveTrailColor)
        m_waveTrail->setBlendFunc(blend);
    else
        m_waveTrail->m_isSolid = true;

    deactivateStreak(true);
}

PlayerObject* PlayerObject::create(int player, int ship, GJBaseGameLayer* gameLayer, CCLayer* layer, bool playLayer)
{
    PlayerObject* ret = new PlayerObject();
    if (ret->init(player, ship, gameLayer, layer, playLayer)) {
        ret->autorelease();
		return ret;
    }
	delete ret;
	return NULL;
}

/*
    The main physics and VFX update loop for the player.
*/
void PlayerObject::update(float dt)
{
    if (m_flashTime >= 0) {
        double timeSinceFlash = m_totalTime - m_flashTime - m_flashDelay;

        if (timeSinceFlash < m_flashDuration) {
            if (timeSinceFlash > 0) {
                ccColor3B mainFlashProgress = GameToolbox::multipliedColorValue(
                    m_flashMainColor,
                    m_originalMainColor,
                    timeSinceFlash / m_flashDuration);

                setColor(mainFlashProgress);

                ccColor3B secondFlashProgress = GameToolbox::multipliedColorValue(
                    m_flashSecondColor, 
                    m_originalSecondColor,
                    timeSinceFlash / m_flashDuration);

                setSecondColor(secondFlashProgress);                
            }
        }
        else {
            m_flashTime = -1.0;
            setColor(m_originalMainColor);
            setSecondColor(m_originalSecondColor);
        }
    }

    // clamp vertical velocity to ±1000 units
    m_yVelocity = MIN(MAX(m_yVelocity, -1000.0), 1000.0);

    if (m_isPlatformer)
        m_platformerXVelocity = MIN(MAX(m_platformerXVelocity, -1000.0), 1000.0);

    if (!m_isDead) {

        ccpDistance(getLastPosition(), getPosition());
        m_lastPosition = getPosition();

        m_positionDeltaY = 0.0f;

        if (!m_isLocked) {

            float scaledDt = dt * 0.9f;
            updateJump(dt * 0.9f);

            // Force timer lasts for two game ticks
            if (m_forceTimer > 0) {
                float forceBlockMultiplier = 1.0f;

                if (m_isShip)
                    forceBlockMultiplier = 0.47f;
                else if (m_isBird)
                    forceBlockMultiplier = 0.58f;
                else if (m_isSwing)
                    forceBlockMultiplier = 0.4f;
                else if (m_isBall || m_isSpider)
                    forceBlockMultiplier = 0.6f;
                else if (m_isRobot)
                    forceBlockMultiplier = 0.9f;
                
                if (m_playerScale != 1.0f) {
                    if (m_isShip)
                        forceBlockMultiplier = 0.47f * 1.25f;
                    else if (m_isBird)
                        forceBlockMultiplier = 0.58f * 1.25f;
                    else if (m_isSwing)
                        forceBlockMultiplier = 8.0f / 13.0f;
                }

                double forceVel = ((scaledDt * m_forceVector.y) * forceBlockMultiplier);
                addToYVelocity(forceVel, 69);

                if (forceVel != 0.0)
                    m_isVelocityUncapped = true;

                bool wasForcedUpward = (!m_isUpsideDown && forceVel > 0) || (m_isUpsideDown && forceVel < 0);

                if (wasForcedUpward)
                    m_robotBoostCharge += forceVel / 12.94f * 1.5;

                if (m_isPlatformer) {
                    float forceX = m_forceVector.x;
                    m_platformerXVelocity += (forceX * scaledDt);

                    if (forceX != 0.0)
                        m_affectedByForces = true;

                    if (isInNormalMode() && !m_isRotating && fabsf(m_forceVector.x) > 0.1f)
                    {
                        runNormalRotation(true, 1.0);
                    }
                }            
            }

            if (m_isDashing)
                setYVelocity(0.0, 1);

            if (m_isPlatformer)
                updateMove(dt * 0.9f);

            double dx = getCurrentXVelocity() * dt;

            double deltaX = dx;
            double deltaY = m_yVelocity * scaledDt;

            if (m_isDart && !m_isDashing) {
                double holdDir = m_holdingJump ? 1.0 : -1.0;
                deltaY = fabs(dx) * flipMod() * holdDir;

                if (m_playerScale != 1.0f)
                    deltaY += deltaY;
            }
            else if (m_isDashing) {
                if (m_isPlatformer) {
                    deltaX = m_dashX * scaledDt;
                    deltaY = m_dashY * scaledDt;

                    m_platformerXVelocity = m_dashX;
                    m_yVelocity = m_dashY;
                }
                else
                    deltaY = dx * m_dashY;
            }

            m_positionDeltaY = deltaY;

            if (m_isGoingLeft && !m_isPlatformer)
                deltaX = -deltaX;

            float finalDeltaX = deltaX + m_reverseSyncStep;

            if (m_isSideways) CC_SWAP(deltaY, finalDeltaX, double)
            
            // Set the final player position this tick
            setPosition(getPosition() + ccp(finalDeltaX, deltaY));

            m_reverseSyncStep = 0.0;
            if (m_reverseSyncOffset != 0.0) {

                double step = dx * 0.02f;
                double absReverseOffset = fabs(m_reverseSyncOffset);

                if (absReverseOffset < step)
                    step = absReverseOffset;

                if (m_reverseSyncOffset <= 0.0)
                    step = -step;

                m_reverseSyncStep = step;
                m_reverseSyncOffset -= step;
            }
        }

        if (isFlying()) { // Ship, UFO, Wave, Swing
            if (m_isShip) {
                if (!m_holdingJump || levelFlipping() || m_isHidden) {
                    if (m_hasShipParticles)
                        m_shipClickParticles->stopSystem();
                    m_hasShipParticles = false;
                }
                else {
                    if (!m_hasShipParticles)
                        m_shipClickParticles->resumeSystem();
                    m_hasShipParticles = true;
                }
            }

            bool velocityInThreshold = (!m_isUpsideDown && m_yVelocity > -1.0) ||
                                       (m_isUpsideDown  && m_yVelocity <  1.0);

            bool canShowDragEffect = (
                !m_isLocked
                && !m_isHidden
                && (!m_isPlatformer || m_holdingLeft || m_holdingRight || m_slopeForceLeft || m_slopeForceRight));

            if (!m_isDart && m_onGround && velocityInThreshold && canShowDragEffect)
                m_vehicleGroundParticles->resumeSystem();
            else
                m_vehicleGroundParticles->stopSystem();
        }
        else { // Cube, Ball, Robot, Spider

            int kTagHideParticles = 3; // probably a macro in RobTop's source

            if (!m_onGround || levelFlipping() || m_isLocked || m_isHidden || m_isPlatformer && fabs(m_platformerXVelocity) <= 2.5) {
                if (m_hasGroundParticles && !getActionByTag(kTagHideParticles)) {
                    CCDelayTime* delayAction = CCDelayTime::create(0.06f);
                    CCCallFunc* deactivateCall = CCCallFunc::create(this, callfunc_selector(PlayerObject::deactivateParticle));

                    // hide ground particles after 0.06 seconds
                    CCSequence* hideParticlesAction = CCSequence::create(delayAction, deactivateCall, NULL);
                    hideParticlesAction->setTag(kTagHideParticles);

                    runAction(hideParticlesAction);
                }
            } 
            else {
                if (!m_hasGroundParticles)
                    m_playerGroundParticles->resumeSystem();

                m_hasGroundParticles = true;
                stopActionByTag(kTagHideParticles);
            }
        }

        m_waveTrail->m_pulseSize = ((m_audioScale - 0.1f) * 2.1f) + 0.4f;

        if (m_isInPlayLayer) {
            if (m_isGoingLeft) {
                CCSize winSize = CCDirector::sharedDirector()->getWinSize();
                float lastCamX = PL->m_gameState.m_lastCameraPosition.x;

                m_waveTrail->clearAboveXPos(lastCamX + (winSize.width / PL->m_gameState.m_cameraZoom));
            }
            else
                m_waveTrail->clearBehindXPos(PL->m_gameState.m_lastCameraPosition.x);
        }

        if (m_robotFire) {

            int kTagRobotFireOut = 9;

            if (m_isRobot
                && m_holdingJump
                && !m_robotBoostInvalidated
                && m_isJumping
                && m_robotBoostCharge > 0.27f // Min Robot charge for fire animation (probably an expanded macro)
                && m_robotBoostCharge < 1.5)  // Max Robot charge
            {
                // show robot fire boost if we are mid-jump
                if (!m_robotFire->isVisible()) {
                    m_robotFire->stopAllActions();
                    m_robotFire->setScale(0.1f);
                    m_robotFire->setVisible(true);

                    CCScaleTo* scaleAnim1 = CCScaleTo::create(0.05f, 1.44f);
                    CCScaleTo* scaleAnim2 = CCScaleTo::create(0.05f, 0.72f);
                    CCScaleTo* scaleAnim3 = CCScaleTo::create(0.05f, 1.8f);
                    CCScaleTo* scaleAnim4 = CCScaleTo::create(0.05f, 0.9f);
                    CCScaleTo* scaleAnim5 = CCScaleTo::create(0.05f, 1.8f);

                    CCSequence* fireAnimation = CCSequence::create(
                                        scaleAnim1,
                                        scaleAnim2,
                                        scaleAnim3,
                                        scaleAnim4,
                                        scaleAnim5,
                                        NULL);

                    m_robotFire->runAction(fireAnimation);
                    m_robotBurstParticles->resumeSystem();
                }
            }
            else if (m_robotFire->isVisible() && !getActionByTag(kTagRobotFireOut)) {
                m_robotFire->stopAllActions();

                CCScaleTo* exitAnim = CCScaleTo::create(0.15f, 0.05f);
                CCHide* hideAction = CCHide::create();

                CCSequence* exitAndHide = CCSequence::create(exitAnim, hideAction, NULL);

                exitAndHide->setTag(kTagRobotFireOut);
                m_robotFire->runAction(exitAndHide);
                m_robotBurstParticles->stopSystem();
            }
        }

        if (m_isRobot
            && m_holdingJump
            && !m_robotBoostInvalidated
            && m_isJumping
            && m_robotBoostCharge > 0.1f // Min Robot charge for burst particles (probably an expanded macro)
            && m_robotBoostCharge < 1.5  // Max Robot charge
            && !m_isHidden)
        {
            if (!m_robotBurstParticles->isActive())
                m_robotBurstParticles->resumeSystem();
        }
        else if (m_robotBurstParticles->isActive())
            m_robotBurstParticles->stopSystem();

        m_specialGroundHit = false; // Never set to true, dead weight.

        if (m_ghostTrail) {
            float yOffset;
            float headY;
            CCPoint ghostTrailPos = CCPointZero;

            if (m_isRobot) {
                yOffset = 7.0f;
                headY = m_robotSprite->m_headSprite->getPosition().y;
                ghostTrailPos = ccp(0.0, yOffset + (headY * 0.4));
            }
            else if (m_isSpider) {
                yOffset = 2.0f;
                headY = m_spiderSprite->m_headSprite->getPosition().y;
                ghostTrailPos = ccp(0.0, yOffset + (headY * 0.4));
            }

            m_ghostTrail->m_position = ghostTrailPos;                    
        }

        if (m_isDashing)
            updateDashAnimation();

        if (m_isSwing) {
            float firstAngle = m_isGoingLeft ? 90.0f : 0.0f;
            m_swingBurstParticles1->setAngle((45.0f - getRotation()) - 180.0f + firstAngle);

            float secondAngle = m_isGoingLeft ? -90.0f : 0.0f;
            m_swingBurstParticles2->setAngle(((-getRotation() - 45.0f) - 180.0f) + secondAngle);
        }

        updateJumpVariables();
        updateStateVariables();

        if (m_shipStreak) {
            std::string streakFrameName = getFrameForStreak(m_shipStreakType, m_totalTime);
            CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage(streakFrameName.c_str(), false);
            m_shipStreak->setTexture(texture);
        }

        if (m_isPlatformer && m_isDashing && m_dashRing) {
            float maxDuration = m_dashRing->m_maxDuration;
            if (maxDuration > 0.0 && m_totalTime - m_dashStartTime > maxDuration) {
                stopDashing();
                m_holdingJump = false;
            }
        }
    }
}

void PlayerObject::addToTouchedRings(RingObject* object)
{
    if (!m_touchingRings->containsObject(object))
        m_touchingRings->addObject(object);
	
	m_touchedRings.insert(object->m_uniqueID);
}

/*
	 	
	Ahh, good ol' ringJump...

	This function runs every frame that the player
	is overlapping a jump ring. It handles every game mode,
	all ring mechanics, triggering game events, state updates,
	circle effects, and incrementing the player's jump count,
	all inside one massive function.
	
*/
void PlayerObject::ringJump(RingObject *object, bool skipCheck)
{
    if (m_isDead || !object)
        return;

	if (activatedRingIDs.find(object->m_uniqueID) != activatedRingIDs.end())
		return;

    bool ringHasNoEffects = object->m_hasNoEffects;
    GameObjectType ringObjectType = object->getType();
	bool m_isJumpingRing = (ringObjectType != GameObjectType::CustomRing) && (ringObjectType != GameObjectType::TeleportOrb);

    if (!m_canRingJump || m_isDashing)
        return;

	// A ringJump exclusive flag that mirrors m_holdingJump (m_jumpBuffered) with
	// a one frame delay only on release... weird.
    if (!m_holdingJumpReleaseDelayed) {
        return;
    }

    if ((m_touchedRing || !m_isJumpingRing) && (m_touchedCustomRing || ringObjectType != GameObjectType::CustomRing)) {
        if (m_touchedTeleportRing)
            return;

        if (ringObjectType != GameObjectType::TeleportOrb)
            return;
    }

    if (object->m_isReverse) reversePlayer(object);

    m_ringJumpingThisTick = true;

    int ringUniqueID = object->m_uniqueID;
    activatedRingIDs.insert(ringUniqueID);

    if (m_gameLayer != NULL) {
        gameEventTriggered((int)GJGameEvent::OrbActivated, 0);
        GJGameEvent ringEvent = m_gameLayer->objectTypeToGameEvent((int)ringObjectType);
		gameEventTriggered((int)ringEvent, 0);
    }

    if (ringObjectType == GameObjectType::CustomRing)
        m_touchedCustomRing = true;
    else if (ringObjectType == GameObjectType::TeleportOrb)
        m_touchedGravityPortal = true;
    else
        m_touchedRing = true;

    m_touchingRings->removeObject(object, true);

    if (m_isJumpingRing) {
		m_canDisableAutoJump = true;
    }

    if (ringObjectType == GameObjectType::CustomRing) {
		m_gameLayer->activateCustomRing(object);
        if (m_2p2ChangesDisabled)
            m_isJumpUnused = false;
    }
    else if (ringObjectType == GameObjectType::TeleportOrb) {
        m_gameLayer->teleportPlayer((TeleportPortalObject*)object, this);
        m_isJumpUnused = false;
    }
    else if (ringObjectType == GameObjectType::SpiderOrb) {
        if (!m_isSideways) {
            if (object->isFacingDown() != m_isUpsideDown) {
                flipGravity(!m_isUpsideDown, true);
            }
        }
        else {
            if (object->isFacingLeft() != m_isUpsideDown) {
				flipGravity(!m_isUpsideDown, true);
			}
        }
        spiderTestJump(false);
    }
    else if (ringObjectType == GameObjectType::DashRing) {
        if (m_gameLayer != NULL)
			gameEventTriggered((int)GJGameEvent::DashOrb, 0);

		startDashing((DashRingObject*)object);
    }
	else if (ringObjectType == GameObjectType::GravityDashRing) {
		if (!m_isInPlayLayer) {

			if (!EL)
				flipGravity(!m_isUpsideDown, true);
			else
				EL->flipGravity(this, !m_isUpsideDown, true);
		}
		else {
			PL->flipGravity(this, !m_isUpsideDown, true);
			PL->playGravityEffect(m_isUpsideDown);
		}

		if (m_gameLayer != NULL)
			m_gameLayer->gameEventTriggered(GJGameEvent::GravityDashOrb, 0, m_uniqueID);

		startDashing((DashRingObject*)object);
	}
	else if (ringObjectType == GameObjectType::DropRing) {
		m_isJumpUnused = false;
		float yVel = flipMod() * -15.0f;

		if (!isFlying()) {
			if (!m_isRobot && m_isSpider) yVel *= 1.1f;
		}
		else {
			yVel = flipMod() * -14.0f;
			if (m_isBird) yVel *= 0.8f;
		}

		setYVelocity(yVel, 0);

		if (m_isBall) runBallRotation2();
		else runRotateAction(false, 0);

		activateStreak();
		m_hasEverHitRing = true;
		m_isVelocityUncapped = true;

		if ((m_isBall) || (m_isSwing)) {
			m_holdingJump = false;
		}
	}
	else {
		// Yellow, pink, red, green, and blue rings are handled here.

		m_isJumpUnused = false;
		m_isJumping = true;
		m_onGround = false;
		m_canJump = false;

		float scaleMod = (m_playerScale == 1.0f) ? 1.0f : 0.8f;
		float finalYVelocity = m_yStart;

		if (ringObjectType == GameObjectType::GravityRing) {
			finalYVelocity *= 0.8f;
		}
		else if (ringObjectType == GameObjectType::GreenRing) {
			if (m_isShip) finalYVelocity *= 0.7f;
		}
		else if (ringObjectType == GameObjectType::PinkJumpRing) {	
			if (m_isShip) finalYVelocity *= 0.37f;
			else if (m_isBird) finalYVelocity *= 0.42f;
			else if (m_isBall) finalYVelocity *= 0.77f;
			else finalYVelocity *= 0.72f;
		}
		else if (ringObjectType == GameObjectType::RedJumpRing) {
			if (m_isShip) finalYVelocity *= (m_playerScale == 1.0f) ? 1.0f : 1.4f;
			else if (m_isBird) finalYVelocity *= (m_playerScale == 1.0f) ? 1.02f : 1.36f;
			else if (m_isBall) finalYVelocity *= 1.34f;
			else if (m_isRobot) finalYVelocity *= 1.28f;
			else if (m_isSpider) finalYVelocity *= 1.34f;
			else finalYVelocity *= 1.38f;
		}
		else if (m_isRobot) {
			finalYVelocity *= 0.9f;
		}

		if (ringObjectType == GameObjectType::GreenRing) {
			if (!m_isInPlayLayer) {

				if (!EL)
					flipGravity(!m_isUpsideDown, true);
				else
					EL->flipGravity(this, !m_isUpsideDown, true);
			}
			else {
				PL->flipGravity(this, !m_isUpsideDown, true);
				if (!ringHasNoEffects) PL->playGravityEffect(m_isUpsideDown);
			}
		}

		setYVelocity(flipMod() * finalYVelocity * scaleMod, 0);

		if (m_isBall) runBallRotation2();
		else runRotateAction(false, 0);

		if (m_isPlatformer && !m_isRotating) {
			animatePlatformerJump(1.0f);
		}

		// I'm not sure about "last grounded pos"...
		m_lastGroundedPos = getPosition();
		activateStreak();
		m_hasEverHitRing = true;

		if (m_isBall || m_isSpider) {
			m_yVelocity *= 0.7f;
			m_holdingJump = false;
		}
		else if (m_isSwing) {
			m_yVelocity *= 0.6f;
			m_holdingJump = false;
		}

		if (ringObjectType == GameObjectType::GravityRing) {
			if (!m_isInPlayLayer) {

				if (!EL)
					flipGravity(!m_isUpsideDown, true);
				else
					EL->flipGravity(this, !m_isUpsideDown, true);
			}
			else {
				PL->flipGravity(this, !m_isUpsideDown, true);
				if (!ringHasNoEffects) PL->playGravityEffect(m_isUpsideDown);
			}
		}

		if (m_isRobot) {
			m_robotSprite->runAnimation("jump_start");
		}
		else if (m_isSpider) {
			m_spiderSprite->stopTween();
			m_spiderSprite->m_animationManager->stopAnimations();
			m_spiderSprite->tweenToAnimation("jump", 0.06f);
		}

		if (ringObjectType == GameObjectType::RedJumpRing) {
			m_isVelocityUncapped = true;
		}
	}

    if (!m_isRespawning) {
        if (
			!GM->m_performanceMode &&
			!object->hasBeenActivated() &&
			m_isInPlayLayer &&
			!ringHasNoEffects &&
			object->m_objectID != kObjectPlayerTouchToggleBlock
		) {
			ccColor3B effectColor;
			
            switch(ringObjectType) {
				case GameObjectType::PinkJumpRing:
				case GameObjectType::GravityDashRing: effectColor = ccc3(255, 0, 255); break;      // magenta
				case GameObjectType::GravityRing: effectColor = ccc3(0, 255, 255); break;          // cyan
				case GameObjectType::GreenRing:
				case GameObjectType::DashRing: effectColor = ccc3(0, 255, 0); break;               // green
				case GameObjectType::DropRing: {                                                   // light background color
					int lightBgIndex = 1007;
					ccColor3B lightBgColor = PL->m_effectManager->activeColorForIndex(lightBgIndex);
					effectColor = lightBgColor;
					break;					
				}                                                    
				case GameObjectType::RedJumpRing: effectColor = ccc3(255, 100, 0); break;          // orange
				case GameObjectType::CustomRing:                                                   // color inherited from object
					if (object->m_colorSprite != NULL)
						effectColor = object->m_colorSprite->getColor();
					else 
						effectColor = object->getColor();
					break;
				case GameObjectType::SpiderOrb: effectColor = ccc3(255, 50, 255); break;           // pink
				default: effectColor = ccc3(255, 200, 0); break;
            }

			float startRadius = ringObjectType == GameObjectType::RedJumpRing ? 42.0f : 35.0f;
			float endRadius = 5.0f, duration = 0.35f;
			bool fadeIn = true, easeOut = true;

            CCCircleWave* circleEffect = CCCircleWave::create(startRadius, endRadius, duration, fadeIn, easeOut);
            circleEffect->m_color = effectColor;
			circleEffect->setPosition(object->getPosition());
			circleEffect->followObject(object, true);
			circleEffect->m_delegate = PL;

			PL->addCircle(circleEffect);
			m_parentLayer->addChild(circleEffect, 0);
        }
    }

    if (!m_editorEnabled)
        object->playTriggerEffect();

    object->activatedByPlayer(this);
    object->powerOffObject();
    incrementJumps();
}

void PlayerObject::playCompleteEffect(bool noEffects, bool instant)
{
    if (m_isDart)
        fadeOutStreak2(0.2f);
    
    stopDashing();
    deactivateParticle();
    m_trailingParticles->stopSystem();
    m_shipClickParticles->stopSystem();
    m_vehicleGroundParticles->stopSystem();
    m_robotBurstParticles->stopSystem();

    if (m_robotFire) {
        m_robotFire->stopAllActions();
        m_robotFire->setVisible(false);
    }

    toggleGhostEffect(GhostType::Disabled);
    disableSwingFire();

    CCLayer* parentLayer = getParent() ? (CCLayer*)getParent() : m_parentLayer;

    if (instant)
        setOpacity(0);
    else {
        CCFadeTo* fade = CCFadeTo::create(0.1f, 0);
        fade->setTag(kTagActionCompletionPlayerFadeOut);
        runAction(fade);
    }

    if (noEffects)
        return;

    CCParticleSystemQuad* explodeEffect = CCParticleSystemQuad::create("explodeEffectVortex.plist", false);

    explodeEffect->setPositionType(tCCPositionType::kCCPositionTypeGrouped);
    explodeEffect->setAutoRemoveOnFinish(true);
    m_parentLayer->addChild(explodeEffect, 99);
    explodeEffect->setPosition(getPosition());

    explodeEffect->setStartColor(ccc4FFromccc3B(m_playerColor1));
    explodeEffect->setEndColor(ccc4f(0.0f, 0.0f, 1.0f, 1.0f));
    explodeEffect->setBlendAdditive(true);

    explodeEffect->setStartColorVar(ccc4f(0.0f, 0.0f, 0.0f, 1.0f));
    explodeEffect->setEndColorVar(ccc4f(0.0f, 0.0f, 0.0f, 1.0f));

    // not sure what the idea was here
    explodeEffect->setSpeed(explodeEffect->getSpeed());
    explodeEffect->setLife(explodeEffect->getLife() * 3.0f);
    explodeEffect->setPosVar(explodeEffect->getPosVar() * 1.2f);
    explodeEffect->setStartSize(explodeEffect->getStartSize() * 0.8f);
    explodeEffect->setEndSize(explodeEffect->getEndSize() * 0.4f);

    explodeEffect->resetSystem();

    CCCircleWave* ripple1 = CCCircleWave::create(20.0f, 80.0f, 0.72f, false);
    ripple1->m_color = m_playerColor1;
    ripple1->setPosition(getPosition());
    parentLayer->addChild(ripple1, 99);

                                             // TODO: fix this
    CCCircleWave* ripple2 = CCCircleWave::create(30.0f, 50.0f, 0.84000003f, false);
    ripple2->m_color = m_playerColor2;
    ripple2->setPosition(getPosition());
    ripple2->m_opacityMod = 0.8f;
    m_parentLayer->addChild(ripple2, 1000);
                                             // TODO: fix this too
    CCCircleWave* ripple3 = CCCircleWave::create(30.0f, 20.0f, 0.96000004f, false);
    ripple3->m_color = m_playerColor1;
    ripple3->setPosition(getPosition());
    ripple3->m_opacityMod = 0.8f;
    m_parentLayer->addChild(ripple3, 1000);
}
