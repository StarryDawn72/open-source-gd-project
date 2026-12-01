#include "GJBaseGameLayer.h"

#include "GameManager.h"
#include "GameObject.h"
#include "PlayerObject.h"
#include "FMODAudioEngine.h"
#include <vector>
#include <unordered_set>

using namespace cocos2d;
using namespace std;

#define kMaxCameraBounds 10000000.0f
#define kMiddlegroundBaseScale 1.2f
#define kMiddlegroundBaseSpeed 0.3f

void GJBaseGameLayer::playerTookDamage(PlayerObject* player) {}

void GJBaseGameLayer::addToSpeedObjects(EffectGameObject* object) {}

void GJBaseGameLayer::updateDisabledObjectsLastPos(CCArray* objects) {}

void GJBaseGameLayer::didRotateGameplay() {}

void GJBaseGameLayer::checkForEnd() {}

void GJBaseGameLayer::testTime() {}

void GJBaseGameLayer::updateVerifyDamage() {}

void GJBaseGameLayer::updateAttemptTime(float attemptTime) {}

void GJBaseGameLayer::activateEndTrigger(int targetID, bool reverse, bool lockPlayerY) {}

void GJBaseGameLayer::activatePlatformerEndTrigger(EndTriggerGameObject* object, const std::vector<int>& remapKeys) {}

void GJBaseGameLayer::toggleGlitter(bool visible) {}

void GJBaseGameLayer::destroyPlayer(PlayerObject* player, GameObject* object) {}

void GJBaseGameLayer::playGravityEffect(bool flip) {}

void GJBaseGameLayer::updateTimeLabel(int seconds, int centiseconds, bool decimals) {}

void GJBaseGameLayer::checkSnapshot() {}

void GJBaseGameLayer::toggleProgressbar() {}

void GJBaseGameLayer::toggleInfoLabel() {}

void GJBaseGameLayer::removeAllCheckpoints() {}

void GJBaseGameLayer::toggleMusicInPractice() {}

void GJBaseGameLayer::processCheckpoints() {}

void GJBaseGameLayer::resetLevel() {}

void GJBaseGameLayer::postUpdate(float dt) {}

void GJBaseGameLayer::updateVisibility(float dt) {}

void GJBaseGameLayer::manualUpdateObjectColors(GameObject* object) {}

bool GJBaseGameLayer::checkSpawnAbuse()
{
    return m_spawnAbuse;
}

void GJBaseGameLayer::toggleGroundVisibility(bool visible) {}

void GJBaseGameLayer::toggleMGVisibility(bool visible) {}

void GJBaseGameLayer::toggleHideAttempts(bool hide) {}

void GJBaseGameLayer::flipArt(bool flip) {}

void GJBaseGameLayer::objectsCollided(int blockAID, int blockBID)
{
    m_effectManager->objectsCollided(blockAID, blockBID);
}

void GJBaseGameLayer::removeBackground()
{
    if (m_background) {
        m_background->removeFromParent();
        m_background = NULL;
    }
}

void GJBaseGameLayer::removeMiddleground()
{
    if (m_middleground) {
        m_middleground->removeFromParent();
        m_middleground = NULL;
    }
}

void GJBaseGameLayer::asyncBGLoaded(int background)
{
    createBackground(background);
    updateLevelColors();
}

void GJBaseGameLayer::asyncGLoaded(int ground)
{
    createGroundLayer(ground, 0);
    updateLevelColors();
}

void GJBaseGameLayer::asyncMGLoaded(int middleground)
{
    createMiddleground(middleground);
    updateLevelColors();
}

/*
    Draws player and object hitboxes in an inefficient way.
*/
void GJBaseGameLayer::updateDebugDraw()
{
    m_debugDrawNode->clear();
    
    CCSize winSize = CCDirector::sharedDirector()->getWinSize();

    float zoom = m_objectLayer->getScaleX();
    float absZoom = fabsf(zoom);
    float strokeWidth = 0.25f / absZoom;
    
    CCPoint cameraPos = m_objectLayer->getPosition();

    float x = (zoom < 0) ? cameraPos.x - winSize.width : -cameraPos.x;

    CCRect drawArea = CCRectMake(
        x / absZoom,
        -cameraPos.y / absZoom,
        winSize.width / absZoom, 
        winSize.height / absZoom
    );

    float cameraAngle = m_gameState.m_cameraAngle;
    if (cameraAngle != 0) {

        float cosA = fabsf(cosf(CC_DEGREES_TO_RADIANS(cameraAngle)));
        float sinA = fabsf(sinf(CC_DEGREES_TO_RADIANS(cameraAngle)));
        float padX = (drawArea.size.height * sinA) + (drawArea.size.width * cosA) - drawArea.size.width;
        float padY = (drawArea.size.height * cosA) + (drawArea.size.width * sinA) - drawArea.size.height;

        drawArea.origin.x -= padX / 2;
        drawArea.origin.y -= padY / 2;
        drawArea.size.width += padX;
        drawArea.size.height += padY;
    }

    m_debugDrawNode->enableDrawArea(drawArea);

    int totalSections = m_sections.empty() ? -1 : (int)m_sections.size();

    if (shouldDrawDebugHitboxes()) {
        for (int x = m_leftSectionIndex; x <= m_rightSectionIndex && x < totalSections; x++) {
            std::vector<std::vector<GameObject*>*>* xSection = m_sections[x];

            int ySections = xSection == NULL ? -1 : (int)m_sections[x]->size();
            for (int y = m_bottomSectionIndex; y <= m_topSectionIndex && y < ySections; y++) {

                std::vector<GameObject*>* sec = (*m_sections[x])[y];
                if (!sec) continue;

                int objectCount = (*m_sectionSizes[x])[y];
                for (int i = 0; i < objectCount; i++) {

                    GameObject* obj = (*sec)[i];
                    GameObjectType type = obj->m_objectType;

                    if (!obj->m_isActivated && !m_isEditor) continue;
                    if (type == GameObjectType::Decoration) continue;
                    if (m_playbackMode != PlaybackMode::Not && obj->m_isGroupDisabled) continue;

                    if (obj->m_objectRadius > 0) {
                        if (type == GameObjectType::Hazard) {
                            CCPoint pos = obj->getPosition();
                            unsigned int segments = MAX(obj->getObjectRadius(), 8);
                            m_debugDrawNode->drawCircle(
                                pos,
                                obj->getObjectRadius(),
                                ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                                strokeWidth,
                                ccc4f(1.f, 0.f, 0.f, 1.f), // opaque red
                                segments);
                        }
                        continue;
                    }

                    if (obj->getType() == GameObjectType::Slope) {
                        CCRect r = obj->getObjectRect();
                        obj->determineSlopeDirection();

                        CCPoint* verts = new CCPoint[3];

                        verts[0] = ccp(r.origin.x, r.origin.y);
                        verts[1] = ccp(r.origin.x, r.origin.y + r.size.height);
                        verts[2] = ccp(r.origin.x + r.size.width, r.origin.y);
                        CCPoint corner = ccp(r.origin.x + r.size.width, r.origin.y + r.size.height);

                        switch (obj->m_slopeDirection) {
                            case 0: case 7: verts[1] = corner; break;
                            case 1: case 5: verts[0] = corner; break;
                            case 3: case 6: verts[2] = corner; break;
                            default: break;
                        }

                        m_debugDrawNode->drawPolygon(
                            verts,
                            3,
                            ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                            strokeWidth,
                            obj->m_isGripSlope
                                ? ccc4f(1.f, 0.25f, 1.f, 1.f) // opaque magenta
                                : ccc4f(1.f, 0.f, 1.f, 1.f) // opaque blue
                            ,
                            BorderAlignment::Outside);

                        delete[] verts;
                        continue;
                    }

                    ccColor4F color = ccc4f(0.f, 0.25f, 1.f, 1.f); // blue
                    
                    if (obj->getType() == GameObjectType::Hazard || obj->getType() == GameObjectType::AnimatedHazard) {
                        color = ccc4f(1.f, 0.f, 0.f, 1.f); // red
                    }
                    else if (obj->getType() != GameObjectType::Solid) {
                        if (!obj->m_greenDebugDraw) continue;
                        color = ccc4f(0.f, 1.f, 0.f, 1.f); // green
                    }
                    else if (obj->m_isPassable) {
                        color = ccc4f(0.f, 1.f, 1.f, 1.f); // cyan
                    }

                    if (obj != m_anticheatSpike) {
                        bool wasObjectRectDirty = obj->m_isObjectRectDirty;
                        bool wasBoxOffsetCalculated = obj->m_boxOffsetCalculated;

                        CCRect rect = obj->getObjectRect();

                        if ((int)obj->getRotation() % 90 != 0 && (m_isEditor || obj->m_shouldUseOuterOb)) {
                            obj->calculateOrientedBox();

                            m_debugDrawNode->drawPolygon(
                                obj->getOrientedBox()->m_corners.data(),
                                4,
                                ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                                strokeWidth,
                                color,
                                BorderAlignment::Outside);
                        }
                        else {

                            m_debugDrawNode->drawRect(
                                rect.origin,
                                ccp(rect.origin.x + rect.size.width, rect.origin.y + rect.size.height),
                                ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                                strokeWidth,
                                color,
                                BorderAlignment::Outside);
                        }

                        obj->m_isObjectRectDirty = wasObjectRectDirty;
                        obj->m_boxOffsetCalculated = wasBoxOffsetCalculated;
                    }
                }
            }
        }

        if (!m_isEditor && (!m_disablePlayerHitbox || m_hitboxesOnDeath && m_playerDied) && (!m_playerDied || !shouldDrawHitboxTrail())) {
            m_player1->updateOrientedBox();
            if (m_player1->m_isBall) {
                m_debugDrawNode->drawRect(
                    m_player1->getObjectRect(),
                    ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                    strokeWidth,
                    ccc4f(1.f, 1.f, 0.f, 1.f), // yellow
                    BorderAlignment::Outside);
            }
            else {
                m_debugDrawNode->drawPolygon(m_player1->getOrientedBox()->m_corners.data(),
                    4,
                    ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                    strokeWidth,
                    ccc4f(1.f, 1.f, 0.f, 1.f), // yellow
                    BorderAlignment::Outside);
            }

            if (m_gameState.m_isDualMode) {
                m_player2->updateOrientedBox();
                
                if (m_player2->m_isBall) {
                    m_debugDrawNode->drawRect(
                        m_player2->getObjectRect(),
                        ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                        strokeWidth,
                        ccc4f(1.f, 1.f, 0.f, 1.f), // yellow
                        BorderAlignment::Outside);
                }
                else {
                    m_debugDrawNode->drawPolygon(
                        m_player2->getOrientedBox()->m_corners.data(),
                        4,
                        ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                        strokeWidth,
                        ccc4f(1.f, 1.f, 0.f, 1.f), // yellow
                        BorderAlignment::Outside);
                }
            }

            if (m_hitboxesOnDeath && m_playerDied) {
                CCRect r1 = m_player1->getObjectRect();

                m_debugDrawNode->drawRect(
                    r1.origin,
                    ccp(r1.origin.x + r1.size.width, r1.origin.y + r1.size.height),
                    ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                    strokeWidth,
                    ccc4f(1.f, 1.f, 0.f, 0.5f), // semi-transparent yellow
                    BorderAlignment::Outside);

                if (m_gameState.m_isDualMode) {
                    CCRect r2 = m_player2->getObjectRect();

                    m_debugDrawNode->drawRect(
                        r2.origin,
                        ccp(r2.origin.x + r2.size.width, r2.origin.y + r2.size.height), 
                        ccc4f(0.f, 0.f, 0.f, 0.f), // transparent fill
                        strokeWidth,
                        ccc4f(1.f, 1.f, 0.f, 0.5f), // semi-transparent yellow
                        BorderAlignment::Outside);
                }
            }
        }
    }

    if (!shouldDrawHitboxTrail()) {
        
        if (!m_hitboxTrailDrawn)
            return;

        m_debugDrawNode2->clear();
        m_hitboxTrailDrawn = false;
        m_hitboxTrailDirty = true;

        return;
    }

    if (m_hitboxTrailDirty || !m_hitboxTrailDrawArea.equals(drawArea) || m_lastHitboxTrailHighlight != m_hitboxTrailHighlight || m_lastHitboxTrailDied != m_playerDied) {

        m_debugDrawNode2->clear();
        m_debugDrawNode2->enableDrawArea(drawArea);
        drawHitboxTrail(m_player1HitboxTrail, m_player1HitboxTrailLimit, drawArea, strokeWidth);
        drawHitboxTrail(m_player2HitboxTrail, m_player2HitboxTrailLimit, drawArea, strokeWidth);
        m_hitboxTrailDirty = false;
        m_hitboxTrailDrawn = true;

        m_hitboxTrailDrawArea = drawArea;
        m_lastHitboxTrailHighlight = m_hitboxTrailHighlight;
        m_lastHitboxTrailDied = m_playerDied;
    }
}

bool GJBaseGameLayer::playerCircleCollision(PlayerObject* player, GameObject* object)
{
    if (m_levelSettings->m_fixRadiusCollision)
        return playerIntersectsCircle(player, object);
    else
        return objectIntersectsCircle(player, object);
}

/*
    Unused.
*/
void GJBaseGameLayer::animateInGroundNew(bool unk1, float unk2, bool unk3) {}

void GJBaseGameLayer::stopAllGroundActions()
{
    m_groundLayer->deactivateGround();
    m_groundLayer2->deactivateGround();
}

PlayerObject* GJBaseGameLayer::getOtherPlayer(PlayerObject* player)
{
    return (player->m_uniqueID == m_player1->m_uniqueID) ? m_player2 : m_player1;
}

void GJBaseGameLayer::activateObjectControlTrigger(ObjectControlGameObject* object) {}

bool GJBaseGameLayer::canTouchObject(GameObject* object)
{
    int currentChannel = m_gameState.m_currentChannel;

    if (currentChannel != 0 && object->m_classType == GameObjectClassType::Effect)
    {
        EffectGameObject* obj = (EffectGameObject*)object;
        int channel = obj->m_channelValue;
        
        return channel == 0 || channel == currentChannel;
    }
    else
        return true;
}

/*
    Per-gamemode jump power tuning for pads.
*/
float GJBaseGameLayer::getBumpMod(PlayerObject* player, int type)
{
    GameObjectType objectType = (GameObjectType)type;

    if (objectType == GameObjectType::PinkJumpPad) {
        if (player->m_isShip)
            return 0.35f;
        else if (player->m_isBird)
            return 0.4f;
        else if (player->m_isBall)
            return 0.7f;
        else if (player->m_isSpider)
            return 0.7f;
        else
            return 0.65f; // Cube, Wave, Robot, Swing
    }
    else if (objectType == GameObjectType::RedJumpPad) {
        if (player->m_isShip)
            return player->m_playerScale >= 1.0f
                ? 0.63f  // Normal
                : 0.95f; // Mini
        else if (player->m_isBird)
            return player->m_playerScale >= 1.0f
                ? 0.6f   // Normal
                : 0.98f; // Mini
        else
            return 1.25f; // Cube, Ball, Wave, Robot, Spider, Swing
    }
    else
        return 1.0f;
}

bool GJBaseGameLayer::checkCollision(int blockAID, int blockBID) {
    return m_effectManager->checkCollision(blockAID, blockBID);
}

void GJBaseGameLayer::controlDynamicMoveCommand(EffectGameObject* object, int controlID, GJActionCommand command)
{
    controlDynamicCommand(object, controlID, &m_gameState.m_dynamicMoveActions, command);
}

void GJBaseGameLayer::triggerGravityChange(EffectGameObject* object, int playerID)
{
    // "m_followCPP" is actually the shared object property 201. It's semantically
    // different from trigger to trigger, though on gravity triggers it's the
    // "player touch" option.
    if (object->m_followCPP) {
        if (playerID == 1)
            m_player1->m_gravityMod = object->m_gravityValue;
        else if (playerID == 2)
            m_player2->m_gravityMod = object->m_gravityValue;
    }
    if (!object->m_targetPlayer2)
        m_player1->m_gravityMod = object->m_gravityValue;

    if (!object->m_targetPlayer1)
        m_player2->m_gravityMod = object->m_gravityValue;
}

bool GJBaseGameLayer::isGroupParentOf(GameObject* object, int groupID)
{
    if (!object) return false;
    CCArray* groups = m_parentGroupsDict->objectForKey(groupID);
    return groups && groups->containsObject(object);
}

CCArray* GJBaseGameLayer::getStickyGroup(int group)
{
    return (CCArray*)m_linkedGroupDict->objectForKey(group);
}

CCArray* GJBaseGameLayer::getTargetGroup(int index, int uniqueID)
{
    CCDictionary* group = (CCDictionary*)m_targetGroupsArray->objectAtIndex(index + 1);
    return (CCArray*)group->objectForKey(uniqueID);
}

CCArray* GJBaseGameLayer::getTargetGroupOrigin(int index, int uniqueID)
{
    CCDictionary* group = (CCDictionary*)m_targetGroupsArray->objectAtIndex(index + 2);
    return (CCArray*)group->objectForKey(uniqueID);
}

void GJBaseGameLayer::reorderObjectSection(GameObject* object)
{
    removeObjectFromSection(object);
    addToSection(object);
}

double GJBaseGameLayer::performMathRounding(double value, int type)
{
    switch (type) {
        case 1:
            return round(value);
        case 2:
            return floor(value);
        case 3:
            return ceil(value);
        default:
            return value;
    }
}

void GJBaseGameLayer::togglePlayerVisibility(bool visible, bool player1)
{
    PlayerObject* p;

    if (player1) {
        p = this->m_player1;
    }
    else {
        if (!m_gameState.m_isDualMode) return;
        p = m_player2;
    }
    
    p->toggleVisibility(visible);
}

void GJBaseGameLayer::togglePlayerVisibility(bool visible)
{
    togglePlayerVisibility(visible, true);
    togglePlayerVisibility(visible, false);
}

void GJBaseGameLayer::restoreDefaultGameplayOffsetX()
{
    updateGameplayOffsetX(75, false);
}

void GJBaseGameLayer::restoreDefaultGameplayOffsetY()
{
    updateGameplayOffsetY(75, false);
}

void GJBaseGameLayer::preResumeGame()
{
    m_resumeTimer = 2;
}

void GJBaseGameLayer::resetAudio()
{
    FMODAudioEngine::sharedEngine()->clearAllAudio();
    FMODAudioEngine::sharedEngine()->m_system->update();
}

int GJBaseGameLayer::getPlayTimerMilli()
{
    return (int)(m_timePlayed * 1000.0f);
}

int GJBaseGameLayer::getPlayTimerFullSeconds()
{
    return (int)m_timePlayed;
}

void GJBaseGameLayer::addPoints(int points)
{
    m_gameState.m_hasObtainedPoints = true;
    m_gameState.m_points += points;
}

bool GJBaseGameLayer::isPlayer2Button(int button)
{
    return button > 5;
}

void GJBaseGameLayer::processReplayCheckpoint(int id) {}

void GJBaseGameLayer::shakeCamera(float duration, float strength, float interval)
{
    if (duration > 0 && strength > 0 && !m_skipCameraShake) {
        m_gameState.m_lastShakeTime = 0.0;
        m_gameState.m_cameraShakeOffset = CCPointZero;
        m_gameState.m_cameraShakeDuration = duration;
        m_gameState.m_cameraShakeInterval = interval;
        m_staticCameraShake = false;
        m_gameState.m_cameraShakeStrength = MIN(strength, 100.f);
    }
}

void GJBaseGameLayer::stopCameraShake()
{
    m_cameraShakeDuration = 0.0f;
}

void limitCamera(CCPoint& pos, CCPoint max, CCPoint min)
{
    if (max.x > 0) pos.x = MIN(pos.x, max.x);
    if (max.y > 0) pos.y = MIN(pos.y, max.y);

    pos.x = MAX(pos.x, min.x);
    pos.y = MAX(pos.y, min.y);
}

/*
    Shake offset applied to the camera position every frame
    at the end of GJBaseGameLayer::updateCamera.
*/
void GJBaseGameLayer::applyShake(CCPoint& point)
{
    if (m_gameState.m_lastShakeTime < 0 || m_gameState.m_cameraShakeInterval <= 0 || m_gameState.m_totalTime - m_gameState.m_lastShakeTime > m_gameState.m_cameraShakeInterval) {
        m_gameState.m_lastShakeTime = m_gameState.m_totalTime;

        float x = 0;
        float y = 0;

        if (m_staticCameraShake) {
            // each axis is exactly +1 or -1
            x = CCRANDOM_0_1() > 0.5f ? 1.f : -1.f;
            y = CCRANDOM_0_1() > 0.5f ? 1.f : -1.f;
        }
        else {
            // each axis is a random number in the [-1, 1] range
            x = CCRANDOM_MINUS1_1();
            y = CCRANDOM_MINUS1_1();
        }
        
        float strength = m_gameState.m_cameraShakeStrength;
        m_gameState.m_cameraShakeOffset.x = x * strength;
        m_gameState.m_cameraShakeOffset.y = y * strength;
    }
    
    point.x += m_gameState.m_cameraShakeOffset.x;
    point.y += m_gameState.m_cameraShakeOffset.y;
}

CCArray* GJBaseGameLayer::getActiveOrderSpawnObjects()
{

    CCArray* objects = (CCArray*)m_spawnObjects->objectForKey(m_gameState.m_currentChannel);

    if (!objects)
        return CCArray::create();
    else
        return objects;
}

/*
    Runs on activation of a toggle orb (custom ring).
*/
void GJBaseGameLayer::activateCustomRing(RingObject* object) // RingObject??
{
    std::vector<int> remapKeys{};

    if (object->m_isSpawnOnly)
        spawnGroup(
            object->m_targetGroupID,
            false,
            0.0,
            remapKeys,
            object->m_uniqueID,
            object->m_controlID
        );
    else
        toggleGroupTriggered(
            object->m_targetGroupID,
            object->m_activateGroup,
            remapKeys,
            object->m_uniqueID,
            object->m_controlID
        );
}

void GJBaseGameLayer::addToObjectsToShow(GameObject* object)
{
    if (m_activeObjectsIndex > m_activeObjectsCount) {
        m_activeObjects[m_activeObjectsCount] = object;
    }
    else {
        m_activeObjects.push_back(object);
        m_activeObjectsIndex++;
    }
    m_activeObjectsCount++;
}

void GJBaseGameLayer::gravBumpPlayer(PlayerObject* player, EffectGameObject* object)
{
    bool targetDirection = !player->m_isSideways
        ? object->isFacingDown()
        : object->isFacingLeft();

    // Don't trigger gravity pad when gravity directions match
    if (player->m_isUpsideDown == targetDirection && canBeActivatedByPlayer(player, object)) {
        if (object->m_isReverse)
            player->reversePlayer(object);

        if (!object->m_hasNoEffects)
            this->playGravityEffect(!targetDirection);

        player->m_lastPortalPos = object->getPosition() + ccp(0.0f, -10.0f);
        object->activatedByPlayer(player);
        player->m_lastEffectObject = object;
        player->propellPlayer(0.8f, object->m_hasNoEffects, 10);

        flipGravity(player, !targetDirection, true);
        player->m_canDisableAutoJump = true;
        gameEventTriggered(GJGameEvent::GravityPad, 0, 0);
    }
}

void GJBaseGameLayer::activatedAudioTrigger(SFXTriggerGameObject* object)
{
    activatedAudioTrigger(object, m_gameState.m_levelTime);
}

/*
    The per-frame object visibility culling for both levels and the editor.
*/
void GJBaseGameLayer::preUpdateVisibility(float dt)
{
    CCSize winSize = CCDirector::sharedDirector()->getWinSize();

    std::unordered_set<int> linkVisibleIndices;

    CCPoint camPos = m_gameState.m_cameraLastPosition;
    float zoom = m_gameState.m_cameraZoom;

    if (m_isEditor && !m_started) {
        zoom = m_objectLayer->getScale();
        camPos = -m_objectLayer->getPosition() * (1.f / zoom);

        if (m_gameState.m_cameraShakeEnabled) {
            camPos -= m_gameState.m_cameraShakeOffset;
        }
    }

    float scaledScreenWidth = winSize.width / zoom;
    float scaledScreenHeight = winSize.height / zoom;

    m_cameraWidth = scaledScreenWidth;
    m_cameraHeight = scaledScreenHeight;
    m_halfCameraWidth = scaledScreenWidth / 2;
    m_cameraUnzoomedX = m_gameState.m_cameraLastPosition.x + winSize.width / 2;
    m_activeObjectsCount = 0;

    CCRect viewRect = CCRectMake(camPos.x, camPos.y, scaledScreenWidth, scaledScreenHeight);

    // calculate difference when camera is rotated
    if (m_gameState.m_cameraAngle == 0.f) {
        m_cameraWidthOffset = 0.f;
        m_cameraHeightOffset = 0.f;
        m_cameraUnzoomedHeightOffset = 0.f;
        m_targetCameraHeightOffset = 0.f;
    }
    else {
        if (m_calculateTargetHeightOffset) {

            m_cameraObb2->calculateWithCenter(
                ccp(winSize.width / 2, winSize.height / 2),
                viewRect.size.width,
                viewRect.size.height,
                CC_DEGREES_TO_RADIANS(m_gameState.m_targetCameraAngle)
            );

            m_targetCameraHeightOffset = m_cameraObb2->getBoundingRect().size.height - viewRect.size.height;
            m_calculateTargetHeightOffset = false;
        }
        
        m_cameraObb2->calculateWithCenter(
            ccp(winSize.width / 2, winSize.height / 2),
            viewRect.size.width,
            viewRect.size.height,
            CC_DEGREES_TO_RADIANS(m_gameState.m_cameraAngle)
        );

        CCRect camBounds = m_cameraObb2->getBoundingRect();

        m_cameraUnzoomedHeightOffset = camBounds.size.height - viewRect.size.height;
        m_cameraWidthOffset = (camBounds.size.width - viewRect.size.width) * zoom;
        m_cameraHeightOffset = (camBounds.size.height - viewRect.size.height) * zoom;
    }

    bool rotated = m_gameState.m_cameraAngle != 0.f;
    if (m_groundLayer->m_cameraRotated != rotated) {

        m_groundLayer->m_cameraRotated = rotated;
        m_groundLayer2->m_cameraRotated = rotated;
        m_groundLayer->scaleGround(m_groundLayer->getScaleX());
        m_groundLayer2->scaleGround(m_groundLayer2->getScaleX());
    }

    // scale view rect and update ground shadows if camera is tilted
    if (m_gameState.m_cameraAngle != 0.f && m_cameraWidthOffset != 0.f) {
        updateGroundShadows();
        float scaledCameraWidthOffset = m_cameraWidthOffset / zoom;
        float scaledCameraHeightOffset = m_cameraHeightOffset / zoom;

        viewRect.origin.x -= scaledCameraWidthOffset / 2;
        viewRect.origin.y -= scaledCameraHeightOffset / 2;
        viewRect.size.width += scaledCameraWidthOffset;
        viewRect.size.height += scaledCameraHeightOffset;

        m_updateGroundShadows = true; // applies next frame if camera is straight
    }
    else if (m_updateGroundShadows) {
        m_groundLayer->updateShadowXPos(0.f, 0.f);
        m_groundLayer->updateShadows();
        m_groundLayer2->updateShadowXPos(0.f, 0.f);
        m_groundLayer2->updateShadows();
        m_updateGroundShadows = false;
    }

    float camRight = viewRect.getMaxX();
    float camLeft = viewRect.getMinX();
    float camTop = viewRect.getMaxY();
    float camBottom = viewRect.getMinY();

    // camera bounds cap at 10,000,000 (kMaxCameraBounds)
    int leftSectionIdx = MAX(floorf(MIN(camLeft, kMaxCameraBounds) * m_sectionXFactor) - 1.f, 0);
    int rightSectionIdx = MAX(ceilf(MIN(camRight, kMaxCameraBounds) * m_sectionXFactor) + 1.f, 0);
    int bottomSectionIdx = MAX(floorf(MIN(camBottom, kMaxCameraBounds) * m_sectionYFactor) - 1.f, 0);
    int topSectionIdx = MAX(ceilf(MIN(camTop, kMaxCameraBounds) * m_sectionYFactor) + 1.f, 0);

    ccColor3B lightBGColor = m_effectManager->activeColorForIndex(1007);
    ccColor3B bgColor = m_effectManager->activeColorForIndex(1000);

    // calculate the live light background color
    m_lightBGColor = GameToolbox::transformColor(bgColor, 0.f, -0.2f, 0.2f);

    float screenRight = CCDirector::sharedDirector()->getScreenRight();

    int xSections = m_sections.size();

    // go through last frame's sections and
    // mark their objects as able to be removed
    for (int x = m_leftSectionIndex; x <= m_rightSectionIndex && x < xSections; x++) {
        std::vector<std::vector<GameObject*>*>* xSection = m_sections[x];

        int ySections = xSection ? m_sections[x]->size() : -1;
        for (int y = m_bottomSectionIndex; y <= m_topSectionIndex && y < ySections; y++) {
            std::vector<GameObject*>* section = (*m_sections[x])[y];

            if (section != NULL) {
                for (int i = 0; i < (*m_sectionSizes[x])[y]; i++) {
                    GameObject* obj = (*section)[i];
                    obj->m_shouldDeactivate = true;
                }
            }
        }
    }

    // clear the previous frame's linked objects
    for (int i = 0; i < m_lastLinkedVisibleObjectsCount; i++) {
        GameObject* obj = m_lastLinkedVisibleObjects[i];
        obj->m_shouldDeactivate = true;
    }

    // loop through the objects in the visible sections
    bool isEdgeSectionX = xSections >= rightSectionIdx - 1 || xSections <= leftSectionIdx + 1;
    for (int x = leftSectionIdx; x <= rightSectionIdx && x < xSections; x++)
    {
        std::vector<std::vector<GameObject*>*>* xSection = m_sections[x];
        int ySections = xSection ? m_sections[x]->size() : -1;

        for (int y = bottomSectionIdx; y <= topSectionIdx && y < ySections; y++) {

            bool isEdgeSectionY = ySections <= bottomSectionIdx + 1 || ySections >= topSectionIdx - 1;
            bool isEdgeSection = isEdgeSectionX || isEdgeSectionY;

            std::vector<GameObject*>* section = (*m_sections[x])[y];

            if (!section) continue;

            int objectCount = (*m_sectionSizes[x])[y];

            if (!isEdgeSection) {
                for (int i = 0; i < objectCount; i++) {

                    GameObject* obj = (*section)[i];

                    if (obj->m_isGroupDisabled) {
                        obj->m_shouldDeactivate = true;
                        continue;
                    }

                    if (obj->m_isActivated) {
                        obj->m_shouldDeactivate = false;
                        addToObjectsToShow(obj);

                        if (obj->m_linkVisibleIndex > 0)
                            linkVisibleIndices.insert(obj->m_linkVisibleIndex);

                        continue;
                    }

                    CCRect textureRect = obj->getObjectTextureRect();

                    // the real visibility test.
                    // check if the object's texture is on-screen, otherwise cull it
                    bool onScreen = textureRect.getMinX() <= camRight
                                 && textureRect.getMaxX() >= camLeft
                                 && textureRect.getMinY() <= camTop
                                 && textureRect.getMaxY() >= camBottom;

                    // custom particles and the end wall skip the visibility check
                    if (onScreen || obj->m_skipVisibilityCulling) 
                    {
                        obj->m_shouldDeactivate = false;
                        addToObjectsToShow(obj);

                        if (obj->m_linkVisibleIndex > 0)
                            linkVisibleIndices.insert(obj->m_linkVisibleIndex);

                        continue;
                    }

                    else obj->m_shouldDeactivate = true;
                }
            }
            else for (int i = 0; i < objectCount; i++) {

                GameObject* obj = (*section)[i];

                if (obj->m_isGroupDisabled) {
                    obj->m_shouldDeactivate = true;
                    continue;
                }

                CCRect textureRect = obj->getObjectTextureRect();

                bool onScreen = textureRect.getMinX() <= camRight
                             && textureRect.getMaxX() >= camLeft
                             && textureRect.getMinY() <= camTop
                             && textureRect.getMaxY() >= camBottom;

                if (onScreen || obj->m_skipVisibilityCulling) {
                    obj->m_shouldDeactivate = false;
                    addToObjectsToShow(obj);
                    
                    if (obj->m_linkVisibleIndex > 0)
                        linkVisibleIndices.insert(obj->m_linkVisibleIndex);

                    continue;
                }

                else obj->m_shouldDeactivate = true;  
            }
        }
    }

    CCObject* object;
    CCARRAY_FOREACH(m_uiObjects, object) {
        GameObject* obj = (GameObject*)object;

        if (obj->m_isGroupDisabled) {
            obj->m_shouldDeactivate = true;
            continue;
        }

        CCRect textureRect = obj->getObjectTextureRect();

        bool onScreen = textureRect.getMinX() <= winSize.width
                     && textureRect.getMaxX() >= 0.f
                     && textureRect.getMinY() <= winSize.height
                     && textureRect.getMaxY() >= 0.f;

        if (onScreen || obj->m_skipVisibilityCulling) {
            obj->m_shouldDeactivate = false;
            addToObjectsToShow(obj);

            if (obj->m_linkVisibleIndex > 0)
                linkVisibleIndices.insert(obj->m_linkVisibleIndex);
        }

        else obj->m_shouldDeactivate = true;
    }

    m_linkedVisibleObjectsCount = 0;

    for (int index : linkVisibleIndices) {
        for (GameObject* obj : m_visibilityGroups[index]) {
            if ((!obj->m_isActivated || obj->m_shouldDeactivate) && !obj->m_isGroupDisabled) {
                obj->m_shouldDeactivate = false;

                addToObjectsToShow(obj);

                if (m_linkedVisibleObjectsSize > m_linkedVisibleObjectsCount) {
                    m_linkedVisibleObjects[m_linkedVisibleObjectsCount] = obj;
                }
                else {
                    m_linkedVisibleObjects.push_back(obj);
                    m_linkedVisibleObjectsSize++;
                }

                m_linkedVisibleObjectsCount++;
            }
        }
    }

    for (int i = 0; i < m_lastLinkedVisibleObjectsCount; i++) {
        GameObject* obj = m_lastLinkedVisibleObjects[i];
        if (obj->m_shouldDeactivate) {
            obj->deactivateObject(false);
        }
    }

    m_lastLinkedVisibleObjectsCount = 0;

    // add the current linked-visible objects to last
    for (int i = 0; i < m_linkedVisibleObjectsCount; i++) {
        GameObject* obj = m_linkedVisibleObjects[i];

        if (m_lastLinkedVisibleObjectsSize > m_lastLinkedVisibleObjectsCount) {
            m_lastLinkedVisibleObjects[m_lastLinkedVisibleObjectsCount] = obj;
        }
        else {
            m_lastLinkedVisibleObjects.push_back(obj);
            m_lastLinkedVisibleObjectsSize++;
        }

        m_lastLinkedVisibleObjectsCount++;
    }

    // if we're not during a full level reset or the level hasn't just finished loading,
    // mark all objects in the sections as "should deactivate". This allows the next call to
    // deactivateObject to detach it from the scene and set m_isActivated to false.
    if (!m_objectsDeactivated) {
        for (int x = m_leftSectionIndex; x <= m_rightSectionIndex && x < xSections; x++) {
            std::vector<std::vector<GameObject*>*>* xSection = m_sections[x];
            int ySections = xSection ? m_sections[x]->size() : -1;

            for (int y = m_bottomSectionIndex; y <= m_topSectionIndex && y < ySections; y++) {
                std::vector<GameObject*>* section = (*m_sections[x])[y];

                if (section) {
                    for (int i = 0; i < (*m_sectionSizes[x])[y]; i++) {
                        (*section)[i]->deactivateObject(false);
                    }
                }
            }
        }
    }   

    // mark all UI objects for removal
    CCARRAY_FOREACH(m_uiObjects, object) {
        GameObject* obj = (GameObject*)object;
        if (obj) obj->deactivateObject(false);
    }

    // check objects that have been queued for deactivation
    CCDictElement* element;
    CCDICT_FOREACH(m_objectsToDeactivate, element) {
        GameObject* obj = (GameObject*)element->getObject();

        bool offScreen = obj->m_outerSectionIndex < leftSectionIdx
                      || obj->m_outerSectionIndex > rightSectionIdx
                      || obj->m_middleSectionIndex < bottomSectionIdx
                      || obj->m_middleSectionIndex > topSectionIdx;

        if (offScreen) obj->deactivateObject(true);
    }

    m_objectsToDeactivate->removeAllObjects();

    CCARRAY_FOREACH(m_batchNodes, object) {
        ((CCNode*)object)->updateChildIndexes();
    }

    if (m_glitterParticles) {
        float x = ((CCDirector::sharedDirector()->getScreenScaleFactorW() * 480.f) / 1.8f) / zoom;
        float y = (CCDirector::sharedDirector()->getScreenScaleFactorH() * 320.f) / 2;
        m_glitterParticles->setPosVar(ccp(x, y) / zoom);
    }

    m_objectsDeactivated = false;

    m_leftSectionIndex = leftSectionIdx;
    m_rightSectionIndex = rightSectionIdx;
    m_bottomSectionIndex = bottomSectionIdx;
    m_topSectionIndex = topSectionIdx;
}