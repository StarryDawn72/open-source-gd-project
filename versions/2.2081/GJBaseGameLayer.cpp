#include "GJBaseGameLayer.h"

using namespace cocos2d;

#define kMiddlegroundBaseScale 1.2f
#define kMiddlegroundBaseSpeed 0.3f

/*
    Updates the ground, background, and middleground
    parallax based on camera position every frame.
*/

void GJBaseGameLayer::bumpPlayer(PlayerObject* player, EffectGameObject* object) {

    if (canBeActivatedByPlayer(player, object)) {

        player->m_lastEffectObjectPos = object->getPosition() + ccp(0, -10);
        object->activatedByPlayer(player);

        float bumpMod = getBumpMod(player, (int)object->getType());

        player->m_lastEffectObject = object;

        if (object->m_isReverse)
            player->reversePlayer(object);

        player->bumpPlayer(bumpMod, (int)object->getType(), object->m_hasNoEffects, object);

        gameEventTriggered(objectTypeToGameEvent((int)object->getType()), 0, 0);
        gameEventTriggered(GJGameEvent::PadActivated, 0, 0);        
    }
}

/*
	Handles behavior for every object type when they collide with the player.
	The main collision resolution happens in checkCollisions (where this function's called).
*/
void GJBaseGameLayer::collisionCheckObjects(PlayerObject* object, std::vector<GameObject*>* objects, int objectCount, float dt)
{
	PlayerObject* player = object;

	CCRect playerRect = player->getObjectRect();

	float playerMaxX = playerRect.getMaxX();
	float playerMinX = playerRect.getMinX();
	float playerMaxY = playerRect.getMaxY();
	float playerMinY = playerRect.getMinY();
	
	for (int i = 0; i < objectCount; i++) {
		GameObject* obj = (*objects)[i];
		GameObjectType type = obj->m_objectType;

		if (type == GameObjectType::Decoration || obj->m_isGroupDisabled || obj->m_isDisabled)
			continue;
		
		if (type == GameObjectType::Breakable || type == GameObjectType::Solid)
		{
			if (m_solidCollisionObjectsIndex > m_solidCollisionObjectsCount)
				m_solidCollisionObjects[m_solidCollisionObjectsCount] = obj;
			else {
				m_solidCollisionObjects.push_back(obj);
				m_solidCollisionObjectsIndex++;
			}
			m_solidCollisionObjectsCount++;
			continue;
		}

		if (type == GameObjectType::Hazard || type == GameObjectType::AnimatedHazard)
		{
			if (m_hazardCollisionObjectsIndex > m_hazardCollisionObjectsCount)
				m_hazardCollisionObjects[m_hazardCollisionObjectsCount] = obj;
			else {
				m_hazardCollisionObjects.push_back(obj);
				m_hazardCollisionObjectsIndex++;
			}
			m_hazardCollisionObjectsCount++;
			continue;
		}

		if (type == GameObjectType::CollisionObject)
			continue;

		if (obj->hasBeenActivatedByPlayer(player))
			continue;

		CCRect objectRect;

		if (type == GameObjectType::Slope)
			objectRect = obj->getObjectRect(2.0f, 2.0f);
		else
			objectRect = obj->getObjectRect();

		if (obj->m_objectRadius <= 0.0f)
		{
			if (
			   playerMaxX < objectRect.getMinX()
			|| playerMinX > objectRect.getMaxX()
			|| playerMaxY < objectRect.getMinY()
			|| playerMinY > objectRect.getMaxY())
			{
				// Not colliding
				continue;
			}
		}
		else if (!playerCircleCollision(player, obj))
			continue;
		
		bool colliding = true;

		if (obj->m_shouldUseOuterOb && (!m_levelSettings->m_fixRadiusCollision || obj->m_objectRadius <= 0.0f))
		{
			OBB2D* objectOB = obj->getOrientedBox();
			player->updateOrientedBox();
			OBB2D* playerOB = player->getOrientedBox();

			colliding = objectOB->overlaps1Way(playerOB) && playerOB->overlaps1Way(objectOB);
		}

		if (obj->getType() == GameObjectType::Slope)
			objectRect = obj->getObjectRect();

		if (colliding && canTouchObject(obj)) {
			switch (obj->m_objectType) {
				case GameObjectType::InverseGravityPortal: {

					bool canBeActivated = canBeActivatedByPlayer(player, (EffectGameObject*)obj);
					bool noEffects = canBeActivated;
					if (canBeActivated) {

						if (!player->m_isUpsideDown && !obj->m_hasNoEffects)
							playGravityEffect(true);
						
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						if (!obj->m_hasNoEffects && obj->m_isHide)
							noEffects = true;

						flipGravity(player, true, noEffects);
						obj->playShineEffect();
						obj->activatedByPlayer(player);

						gameEventTriggered(GJGameEvent::PortalGravityFlip, 0, 0);
					}
					break;
				}
				case GameObjectType::NormalGravityPortal: {

					bool canBeActivated = canBeActivatedByPlayer(player, (EffectGameObject*)obj);
					bool noEffects = canBeActivated;

					if (canBeActivated) {

						if (player->m_isUpsideDown && !obj->m_hasNoEffects)
							playGravityEffect(false);
						
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						if (!obj->m_hasNoEffects && obj->m_isHide)
							noEffects = true;

						flipGravity(player, false, noEffects);
						obj->playShineEffect();
						obj->activatedByPlayer(player);

						gameEventTriggered(GJGameEvent::PortalGravityNormal, 0, 0);
					}
					break;
				}
				case GameObjectType::ShipPortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						playerWillSwitchMode(player, obj);
						switchToFlyMode(player, obj, false, (int)GameObjectType::ShipPortal);
						obj->playShineEffect();
						obj->activatedByPlayer(player);
					}
					break;
				case GameObjectType::CubePortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj))
					{
						playerWillSwitchMode(player, obj);

						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;
						player->switchedToMode(GameObjectType::CubePortal);
						player->modeDidChange();

						obj->playShineEffect();
						obj->activatedByPlayer(player);
					}
					break;
				case GameObjectType::YellowJumpPad:
				case GameObjectType::PinkJumpPad:
				case GameObjectType::RedJumpPad:
				case GameObjectType::SpiderPad:
					bumpPlayer(player, (EffectGameObject*)obj);
					break;
				case GameObjectType::GravityPad:
					gravBumpPlayer(player, (EffectGameObject*)obj);
					break;
				case GameObjectType::YellowJumpRing:
				case GameObjectType::PinkJumpRing:
				case GameObjectType::GravityRing:
				case GameObjectType::GreenRing:
				case GameObjectType::DropRing:
				case GameObjectType::RedJumpRing:
				case GameObjectType::CustomRing:
				case GameObjectType::DashRing:
				case GameObjectType::GravityDashRing:
				case GameObjectType::SpiderOrb:
					playerTouchedRing(player, (RingObject*)obj);
					break;
				case GameObjectType::InverseMirrorPortal:
					if (!m_isEditor && canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						toggleFlipped(true, obj->m_hasNoEffects);

						obj->playShineEffect();
						obj->triggerActivated(0.0f);

						gameEventTriggered(GJGameEvent::PortalFlip, 0, 0);
					}
					break;
				case GameObjectType::NormalMirrorPortal:
					if (!m_isEditor && canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						toggleFlipped(false, obj->m_hasNoEffects);
						obj->playShineEffect();
						obj->triggerActivated(0.0f);

						gameEventTriggered(GJGameEvent::PortalUnFlip, 0, 0);
					}
					break;
				case GameObjectType::BallPortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						playerWillSwitchMode(player, obj);
						switchToRollMode(player, obj, false);
						obj->playShineEffect();
						obj->activatedByPlayer(player);
					}
					break;
				case GameObjectType::RegularSizePortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						player->togglePlayerScale(false, obj->m_hasNoEffects);
						obj->playShineEffect();
						obj->activatedByPlayer(player);

						gameEventTriggered(GJGameEvent::PortalNormalScale, 0, 0);
					}
					break;
				case GameObjectType::MiniSizePortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						player->togglePlayerScale(true, obj->m_hasNoEffects);
						obj->playShineEffect();
						obj->activatedByPlayer(player);
						
						gameEventTriggered(GJGameEvent::PortalMiniScale, 0, 0);
					}
					break;
				case GameObjectType::UfoPortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj))
					{
						playerWillSwitchMode(player, obj);
						switchToFlyMode(player, obj, false, (int)GameObjectType::UfoPortal);
						obj->playShineEffect();
						obj->activatedByPlayer(player);
					}
					break;
				case GameObjectType::Modifier:
				case GameObjectType::EnterEffectObject:
					playerTouchedTrigger(player, (EffectGameObject*)obj);
					break;
				case GameObjectType::SecretCoin:
					if (!m_isPracticeMode) {
						obj->triggerObject(this, player->m_uniqueID, nullptr);
						obj->triggerActivated(0.0f);

						destroyObject(obj);

						if (!hasUniqueCoin((EffectGameObject*)obj))
							pickupItem((EffectGameObject*)obj);

						gameEventTriggered(GJGameEvent::UserCoin, 0, 0);
					}
					break;
				case GameObjectType::DualPortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						m_player2->m_isBeingSpawnedByDualPortal = true;
						toggleDualMode(obj, true, player, false);
						m_player2->m_isBeingSpawnedByDualPortal = false;

						obj->playShineEffect();
						obj->triggerActivated(0.0f);

						gameEventTriggered(GJGameEvent::PortalDualOn, 0, 0);
					}
					break;
				case GameObjectType::SoloPortal:
					if (canBeActivatedByPlayer(player, (EffectGameObject*)obj)) {
						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						toggleDualMode(obj, false, player, false);
						obj->playShineEffect();
						obj->triggerActivated(0.0f);

						gameEventTriggered(GJGameEvent::PortalDualOff, 0, 0);
					}
					break;
				case GameObjectType::Slope:
					player->collidedWithSlope(dt, obj, false);
					playerRect =  player->getObjectRect();
					playerMaxX = playerRect.getMaxX();
					playerMinX = playerRect.getMinX();
					playerMaxY = playerRect.getMaxY();
					playerMinY = playerRect.getMinY();
					break;
				case GameObjectType::WavePortal:
					if (m_isPlatformer || !canBeActivatedByPlayer(player, (EffectGameObject*)obj))
						break;
					
					playerWillSwitchMode(player, obj);
					switchToFlyMode(player, obj, false, (int)GameObjectType::WavePortal);
					obj->playShineEffect();
					obj->activatedByPlayer(player);
					break;
				case GameObjectType::RobotPortal:
					if (!canBeActivatedByPlayer(player, (EffectGameObject*)obj))
						break;

					playerWillSwitchMode(player, obj);
					switchToRobotMode(player, obj, false);
					obj->playShineEffect();
					obj->activatedByPlayer(player);
					break;
				case GameObjectType::TeleportPortal:
					if (!canBeActivatedByPlayer(player, (EffectGameObject*)obj))
						break;

					gameEventTriggered(GJGameEvent::PortalTeleport, 0, 0);
					teleportPlayer((TeleportPortalObject*)obj, player);
					playerRect =  player->getObjectRect();
					playerMaxX = playerRect.getMaxX();
					playerMinX = playerRect.getMinX();
					playerMaxY = playerRect.getMaxY();
					playerMinY = playerRect.getMinY();
					break;
				case GameObjectType::Collectible:
					if (m_effectManager->hasBeenTriggered(obj->m_uniqueID, 0)) {
						obj->triggerActivated(0.0f);
						destroyObject(obj);
						break;
					}

					m_effectManager->storeTriggeredID(obj->m_uniqueID, 0);
					if (obj->m_objectID == kObjectSpawnTrigger)
					{
						std::vector<int> remapKeys;
						((SpawnTriggerGameObject*)obj)->updateRemapKeys(remapKeys);
					}

					obj->triggerObject(this, player->m_uniqueID, nullptr);
					gameEventTriggered(GJGameEvent::PickupItem, 0, 0);
					obj->triggerActivated(0.0f);
					destroyObject(obj);
					break;

				case GameObjectType::UserCoin:
					if (m_isPracticeMode)
						break;
					
					if (m_effectManager->hasBeenTriggered(obj->m_uniqueID, 0)) {
						obj->triggerActivated(0.0f);
						destroyObject(obj);
						break;
					}

					m_effectManager->storeTriggeredID(obj->m_uniqueID, 0);

					obj->triggerObject(this, player->m_uniqueID, nullptr);

					if (!hasUniqueCoin((EffectGameObject*)obj))
						pickupItem((EffectGameObject*)obj);

					gameEventTriggered(GJGameEvent::UserCoin, 0, 0);
					obj->triggerActivated(0.0f);
					destroyObject(obj);
					break;
				case GameObjectType::SpiderPortal:
					if (!canBeActivatedByPlayer(player, (EffectGameObject*)obj))
						break;

					playerWillSwitchMode(player, obj);
					switchToSpiderMode(player, obj, false);
					obj->playShineEffect();
					obj->activatedByPlayer(player);
					break;
				case GameObjectType::Special:
					player->touchedObject(obj);
					break;
				case GameObjectType::SwingPortal:
					if (m_isPlatformer || !canBeActivatedByPlayer(player, (EffectGameObject*)obj))
						break;

					playerWillSwitchMode(player, obj);
					switchToFlyMode(player, obj, false, (int)GameObjectType::SwingPortal);
					obj->playShineEffect();
					obj->activatedByPlayer(player);
					break;
				case GameObjectType::GravityTogglePortal: {

					bool canBeActivated = canBeActivatedByPlayer(player, (EffectGameObject*)obj);
					bool noEffects = canBeActivated;
					if (canBeActivated)
					{
						if (!obj->m_hasNoEffects)
							playGravityEffect(!player->m_isUpsideDown);

						player->m_lastEffectObjectPos = obj->getPosition();
						player->m_lastEffectObject = obj;

						if (!obj->m_hasNoEffects && obj->m_isHide)
							noEffects = true;

						flipGravity(player, !player->m_isUpsideDown, noEffects);
						
						obj->playShineEffect();
						obj->activatedByPlayer(player);
						gameEventTriggered(GJGameEvent::PortalGravityInvert, 0, 0);
					}
					break;
				}
				case GameObjectType::TeleportOrb:
					playerTouchedRing(player, (RingObject*)obj);
					playerRect =  player->getObjectRect();
					playerMaxX = playerRect.getMaxX();
					playerMinX = playerRect.getMinX();
					playerMaxY = playerRect.getMaxY();
					playerMinY = playerRect.getMinY();
					break;
				default:
					break;
			}
		}
	}
}

void GJBaseGameLayer::createBackground(int index)
{
    if (m_background && m_background->getTag() == index)
        return;

    if (m_background)
        removeBackground();

    index = MIN(MAX(index, 1), 59);

    bool useMirroredRepeat = true;

    // Some backgrounds shouldn't mirror vertically
    switch (index) {
        case 16:
        case 35:
        case 37:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50:
        case 51:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
            useMirroredRepeat = false;
            break;
        default:
            break;
    }

    CCSprite* sprite = CCSprite::create(GM->getBGTexture(index));
    m_background = sprite;

    sprite->setTag(index);

    ccTexParams params = ccTexParams{};
    params.minFilter = GL_LINEAR;
    params.magFilter = GL_LINEAR;
    params.wrapS     = GL_REPEAT;
    params.wrapT     = useMirroredRepeat ? GL_MIRRORED_REPEAT : GL_REPEAT;

    CCTexture2D* texture = m_background->getTexture();
    texture->setTexParameters(&params);

    m_objectParent->addChild(m_background, -60);

    m_background->setAnchorPoint(ccp(0.0f, 0.0f));
    m_background->setScale(AppDelegate::get()->bgScale());
    m_background->setBlendFunc({GL_ONE, GL_ZERO});
    m_background->setColor(ccc3(40, 126, 255));

    m_gameState.m_backgroundWidth = m_background->m_obRect.size.width * m_background->getScale();
}

/*
    Overlap test used in pre-2.2 levels against the object's circle and the player's axis-aligned bounding box.
*/
bool GJBaseGameLayer::objectIntersectsCircle(GameObject* object, GameObject* circle)
{
    CCRect objectRect = object->getObjectRect();
    float radius = circle->getObjectRadius();
    CCPoint circlePos = circle->getRealPosition();

    float maxX = objectRect.getMaxX();
    float minX = objectRect.getMinX();
    float maxY = objectRect.getMaxY();
    float minY = objectRect.getMinY();
    
    if (objectRect.containsPoint(circlePos))
        return true;

    if (fabsf(ccpDistance(ccp(maxX, maxY), circlePos)) < radius)
        return true;

    if (fabsf(ccpDistance(ccp(maxX, minY), circlePos)) < radius)
        return true;

    if (fabsf(ccpDistance(ccp(minX, minY), circlePos)) < radius)
        return true;

    return fabsf(ccpDistance(ccp(minX, maxY), circlePos)) < radius;
}  

bool GJBaseGameLayer::playerCircleCollision(PlayerObject* player, GameObject* object)
{
    if (m_levelSettings->m_fixRadiusCollision)
        return playerIntersectsCircle(player, object);
    else
        return objectIntersectsCircle(player, object);
}

/*
    Standard overlap test against the player's circular hitbox and an object's circular hitbox.
*/
bool GJBaseGameLayer::playerIntersectsCircle(PlayerObject *player, GameObject *object)
{
    float dist = ccpDistance(player->getPosition(), object->getRealPosition());
    float radius = object->getObjectRadius();

    return dist <= (radius + (player->getObjectRect().size.width / 2));
}

/*
    Updates the ground, background, and middleground
    parallax based on camera position every frame.
*/
void GJBaseGameLayer::updateCameraBGArt(CCPoint cameraPosition, float zoom)
{
    CCSize winSize = CCDirector::sharedDirector()->getWinSize();

    bool editorNotPlaying = m_isEditor && !m_started;

    // Background parallax section //

    float lastZoomedScreenH = winSize.height / m_gameState.m_lastCameraZoom;
    float lastZoomedScreenW = winSize.width / m_gameState.m_lastCameraZoom;

    CCPoint screenHalfSize = ccp(winSize.width  / m_gameState.m_cameraZoom * 0.5f,
                                 winSize.height / m_gameState.m_cameraZoom * 0.5f);

    CCPoint screenCenter = cameraPosition + screenHalfSize;

    CCPoint lastScreenHalfSize = ccp(lastZoomedScreenW * 0.5f, lastZoomedScreenH * 0.5f);
    CCPoint lastScreenCenter = m_gameState.m_cameraLastPosition + lastScreenHalfSize;
    CCPoint stepDiff = lastScreenCenter - screenCenter;

    m_gameState.m_cameraStepDiff = stepDiff;

    if (m_skipArtReload) // Unsure about the name
        stepDiff = CCPointZero;

    float flipProgress = m_gameState.m_levelFlipProgress;
    float flipFactor;
    
    // flipFactor is used to make the background art slow down
    // and smoothly scroll back the other way when the level flips from a mirror portal.
    // 1 -> 0 -> -1
    if (flipProgress > 0.5f)
        flipFactor = (flipProgress - 0.5f) * -2.0f;
    else
        flipFactor = 1.0f - (flipProgress * 2.0f);

    CCPoint bgPos = m_background->getPosition();

    CCPoint newBackgroundPos = ccp(bgPos.x + (stepDiff.x * m_gameState.m_backgroundSpeedX * zoom * flipFactor),
                                   bgPos.y + (stepDiff.y * m_gameState.m_backgroundSpeedY * zoom));

    if (m_gameState.m_backgroundWidth != 0.0f) {
        newBackgroundPos.x = fmodf(newBackgroundPos.x, m_gameState.m_backgroundWidth);

        if (newBackgroundPos.x > 0.0f)
            newBackgroundPos.x -= m_gameState.m_backgroundWidth;
    }

    m_background->setPosition(newBackgroundPos);

    // Middleground parallax section //

    if (m_middleground) {
        float prevMgScale = m_middleground->m_groundScale;

        float levelZoomY = m_objectLayer->getScaleY();
        float levelZoomX = m_objectLayer->getScaleX();
        float levelY = m_objectLayer->getPosition().y;

        float mgScale = editorNotPlaying
            ? m_objectLayer->getScaleY()
            : 1.0f - (1.0 - fabsf(levelZoomX)) * kMiddlegroundBaseSpeed;

        float finalMgScale = mgScale * kMiddlegroundBaseScale;
        float deltaMiddlegroundWidth = 0.0f;

        if (m_middleground->m_groundScale != finalMgScale)
            deltaMiddlegroundWidth = m_middleground->scaleGround(finalMgScale);

        float mgStep = (stepDiff.x * m_gameState.m_middlegroundSpeedX * (zoom / finalMgScale) * flipFactor) + deltaMiddlegroundWidth * 0.5;
        float newMiddlegroundY;

        if (prevMgScale == 0.0f)
            prevMgScale = mgScale * kMiddlegroundBaseScale;

        if (editorNotPlaying) {
            newMiddlegroundY = levelY + ((m_middleground->m_ground2Offset + m_gameState.m_middleGroundOffsetY) * finalMgScale);
            bool zoomChanged = m_gameState.m_lastCameraZoom != m_gameState.m_cameraZoom;

            if (zoomChanged)
                mgStep = ((winSize.width / finalMgScale) - (winSize.width / prevMgScale)) * 0.5f;
        }
        else
        {
            float middlegroundOffsetY = m_middleground->m_ground2Offset + m_gameState.m_middleGroundOffsetY;
            float zoomBlend = (1.0f - m_gameState.m_middlegroundSpeedY) + (levelZoomY * m_gameState.m_middlegroundSpeedY);
            float scrollOffsetY = cameraPosition.y * m_gameState.m_middlegroundSpeedY;

            newMiddlegroundY = (middlegroundOffsetY * zoomBlend) - scrollOffsetY;
        }

        m_middleground->setPosition(ccp(0.0f, newMiddlegroundY));

        CCPoint mgPos = m_middleground->m_ground1Sprite->getPosition();
        CCPoint newMiddlegroundPos = ccp(mgPos.x + mgStep, mgPos.y);

        float newX = newMiddlegroundPos.x;
        float textureWidth = m_middleground->m_textureWidth;

        while (newX < -textureWidth)
            newX += textureWidth;

        while (newX > 0.0f)
            newX -= textureWidth;

        newMiddlegroundPos.x = newX;

        if (m_gameState.m_cameraAngle != 0.0f)
            newMiddlegroundPos.x = newX - textureWidth;

        m_middleground->updateGroundPos(newMiddlegroundPos);
    }

    // Ground parallax section //

    float deltaGroundWidth = 0.0f;

    if (m_gameState.m_lastCameraZoom != m_gameState.m_cameraZoom)
    {
        deltaGroundWidth = m_groundLayer->scaleGround(m_gameState.m_cameraZoom);
        m_groundLayer2->scaleGround(m_gameState.m_cameraZoom);
    }

    CCPoint groundPos = m_groundLayer->m_ground1Sprite->getPosition();
    float newGroundX = groundPos.x + (flipFactor * stepDiff.x);
    CCPoint newGroundPos = ccp(newGroundX + (deltaGroundWidth * 0.5f), groundPos.y);
    
    float textureWidth = m_groundLayer->m_textureWidth;

    while (newGroundPos.x < -textureWidth)
        newGroundPos.x += textureWidth;

    while (newGroundPos.x > 0.0f)
        newGroundPos.x -= textureWidth;

    if (m_gameState.m_cameraAngle != 0.0f)
        newGroundPos.x -= textureWidth;

    m_groundLayer->updateGroundPos(newGroundPos);
    m_groundLayer2->updateGroundPos(newGroundPos);

    // Note:
    // m_cameraUnzoomedHeightOffset is always zero.
    // yOff is therefore always zero.
    float yOff = m_cameraUnzoomedHeightOffset * m_gameState.m_cameraZoom * 0.5f;

    CCPoint levelPos = m_objectLayer->getPosition();

    float groundWorldY = m_gameState.m_cameraZoom * 91.0f;
    float dualProgress = m_gameState.m_dualAnimationProgress;
    float winHalfHeight = winSize.height * 0.5f;
    float minGroundY = levelPos.y + groundWorldY;

    float ceilingMaxY = yOff + winSize.height;

    float dualHalfHeight = m_gameState.m_lastModeHeight * 0.5f;

    float groundDualOffset = (((winHalfHeight + (1.0f - dualHalfHeight)) + yOff) * dualProgress) - yOff;
    float ceilingDualOffset = (winHalfHeight + (dualHalfHeight - 1.0f));

    float ceilingDualTravel = ceilingMaxY - ceilingDualOffset;

    float newGroundY = MAX(groundDualOffset, minGroundY);
    float newCeilingY = ceilingMaxY - (ceilingDualTravel * dualProgress);

    m_groundLayer->setPosition(ccp(0.0f, newGroundY));
    m_groundLayer2->setPosition(ccp(0.0f, newCeilingY));

    // Hide the layers when they're off screen
    bool groundOnScreen = !m_hideGround && m_groundLayer->getPosition().y > -yOff;
    m_groundLayer->toggleVisible01(groundOnScreen);

    bool ceilingOnScreen = !m_hideGround && m_groundLayer2->getPosition().y < ceilingMaxY;
    m_groundLayer2->toggleVisible01(ceilingOnScreen);
}