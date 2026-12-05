#include "LevelEditorScene.h"

#include "CustomFunctions.h"
#include "GameManager.h"
#include "EffectGameObject.h"
#include "GameObject.h"
#include "GameToolbox.h"

using namespace cocos2d;

bool spawnNodeSort(const DelayedSpawnNode*& a, const DelayedSpawnNode*& b) {
    return a->m_spawnDelay > b->m_spawnDelay;
}

int triggerCompEffect(const void* a, const void* b)
{
    EffectGameObject* objA = *(EffectGameObject**)a;
    EffectGameObject* objB = *(EffectGameObject**)b;

    float delayA = objA->m_spawnTriggerDelay;
    float delayB = objB->m_spawnTriggerDelay;

    if (delayA == delayB) {
        delayA += objA->getTag();
        delayB += objB->getTag();
    }

    return (int)(delayA > delayB) - (int)(delayA < delayB);
}

void LevelEditorLayer::forceShowSelectedObjects(bool show)
{
    if (!m_editorUI) return;

    CCArray* selectedObjects;

    if (m_editorUI->m_selectedObjects->count() != 0) {
        selectedObjects = m_editorUI->m_selectedObjects;
    }
    else {
        if (m_editorUI->m_selectedObject == NULL) return;
        selectedObjects = CCArray::createWithObject(m_editorUI->m_selectedObject);
    }

    CCObject* object;
    CCARRAY_FOREACH(selectedObjects, object) {
        GameObject* obj = (GameObject*)object;
        if (!obj) break;

        if (show) {
            obj->m_isGroupDisabledTemp = obj->m_isGroupDisabled;
            obj->m_isGroupDisabled = false;
        }
        else {
            obj->m_isGroupDisabled = m_isGroupDisabledTemp;
        }
    }
}

void LevelEditorLayer::updateToggledGroups()
{
    for (int i = 0; i < 10000; i++) {
        if (m_toggledGroupStates[i] == 0) continue;
        
        CCArray* group = m_groups[i];
        if (group && m_toggledGroups[i] == m_effectManager->isGroupEnabled(i)) {

            bool wasToggled = m_toggledGroups[i];
            m_toggledGroups[i] = !wasToggled;

            CCObject* object;
            CCARRAY_FOREACH(group, object) {
                GameObject* obj = (GameObject*)object;

                if (!obj->m_isSpawnOrderTrigger) {
                    if (wasToggled)
                        obj->groupWasEnabled();
                    else
                        obj->groupWasDisabled();
                }
            }
        }
        m_toggledGroupStates[i]--;
    }
}

void LevelEditorLayer::updateVisibility(float dt)
{
    forceShowSelectedObjects(true);
    preUpdateVisibility(dt);
    forceShowSelectedObjects(false);

    bool playtesting = m_playbackMode == PlaybackMode::Playing;

    ccColor3B playerColor1 = m_effectManager->activeColorForIndex(1005);

    m_effectManager->calculateLightBGColor(playerColor1);

    ccColor3B modifiedBgColor = GameToolbox::transformColor(m_background->getColor(), 0.0f, -0.3f, 0.4f);

    bool gvHideInvisible = GM->getGameVariable(kGVHideInvisible);
    bool gvEditorLDM = GM->getGameVariable(kGVEditorLDM);

    for (int i = 0; i < m_activeObjectsCount; i++) {

        GameObject* obj = m_activeObjects[i];
        
        if (m_playbackMode == PlaybackMode::Not) {
            obj->updateStartPos();
            obj->setPosition(obj->getRealPosition());
        }

        if (obj->m_isActivated) { // already visible

            if (m_updateColorSprites || obj->m_updateParents) {
                obj->addMainSpriteToParent(true);
                obj->addColorSpriteToParent(true);
                obj->m_updateParents = false;
            }
            // else if main or secondary color is blending
            else if (m_blendingColors2[obj->getMainColorMode()] || (obj->hasSecondaryColor() && m_blendingColors2[obj->getSecondaryColorMode()])) {
                obj->addMainSpriteToParent(false);
                obj->addColorSpriteToParent(false);
                obj->m_updateParents = false;
            }
        }

        obj->activateObject(); // attach it to the scene if it isn't yet

        // object ID 2065: custom particle
        if (m_previewAnimations && obj->getHasSyncedAnimation() || m_previewParticles && obj->m_objectID == 2065 && obj->getHasSyncedAnimation())
            ((EffectGameObject*)obj)->updateSyncedAnimation(m_gameState.m_totalTime, -1);

        if (m_previewAnimations && obj->getHasRotateAction())
            ((EnhancedGameObject*)obj)->updateRotateAction(dt);

        if (m_playbackMode == PlaybackMode::Not && obj->getHasSyncedAnimation() && ((EnhancedGameObject*)obj)->m_animateOnTrigger)
            ((EnhancedGameObject*)obj)->previewAnimateOnTrigger();

        if (obj->getType() == GameObjectType::Collectible)
            ((EffectGameObject*)obj)->updateInteractiveHover(playtesting ? m_hoverNode->getPosition().y : 0.0f);

        float opacity = 255.0f;

        if (!playtesting && !validGroup(obj, false))
            opacity = 50.0f; // objects on editor layers other than current get transparency

        if ((gvHideInvisible && obj->m_isHide || gvEditorLDM && obj->m_isHighDetail) && !obj->m_isSelected) {
            opacity = 0.0f;
        }
        // object ID 3032: keyframe object
        else if (obj->m_objectID == 3032 && m_playbackMode != PlaybackMode::Not) {
            opacity = 50.0f;
        }

        if (!m_previewMode && obj->hasSecondaryColor()) {
            obj->m_detailColor->m_opacity = opacity * 0.7f;
            
            // the shine around animated objects such as the black monsters (GJBeast) appear fully white outside of preview mode.
            if (obj->m_hasAnimatedChild) ((AnimatedGameObject*)obj)->updateChildSpriteColor(ccWHITE);
        }

        if (!m_previewMode || obj->m_isSelected) {
            obj->getMainColor()->m_opacity = 1.0f;
        }
        else {
            obj->getMainColor()->m_opacity = m_effectManager->activeOpacityForIndex(obj->getMainColorMode());

            if (obj->hasSecondaryColor()) {
                obj->getSecondaryColor()->m_opacity = m_effectManager->activeOpacityForIndex(obj->getSecondaryColorMode());
            }

            int mainColorID = obj->getMainColorMode();
            ccColor3B color = ccc3(255, 255, 255);

            color = m_effectManager->activeColorForIndex(mainColorID);

            if (obj->m_groupCount > 0) {
                for (int j = 0; j < obj->m_groupCount; j++) {
                    color = m_effectManager->colorForGroupID(obj->getGroupID(j), color, !obj->m_customSpriteColor);
                }
            }

            if (!isDefaultHSV(obj->m_baseColor->m_hsv))
                color = m_effectManager->colorForEffect(color, obj->m_baseColor->m_hsv);

            obj->updateMainColor(color);

            float mainOpacity = mainColorID > 0 ? m_effectManager->activeOpacityForIndex(mainColorID) : 1.0f;

            if (obj->m_groupCount > 0) {
                for (int j = 0; j < obj->m_groupCount; j++) {
                    mainOpacity = mainOpacity * m_effectManager->opacityModForGroup(obj->getGroupID(j));
                }
            }

            obj->m_baseColor->m_opacity = mainOpacity;

            if (obj->hasSecondaryColor()) {
                int secondaryColorID = obj->getSecondaryColorMode();
                
                ccColor3B secondColor = ccc3(255, 255, 255);

                // reserved color channel 1012: "Lighter"
                if (secondaryColorID == 1012) {
                    secondColor = m_effectManager->colorForEffect(color, cchsv(0.0f, 0.65f, 0.15f, false, true));
                }
                else {
                    if (secondaryColorID > 0)
                        secondColor = m_effectManager->activeColorForIndex(secondaryColorID);

                    if (obj->m_groupCount > 0) {
                        for (int j = 0; j < obj->m_groupCount; j++) {
                            secondColor = m_effectManager->colorForGroupID(obj->getGroupID(j), secondColor, false);
                        }
                    }
                }

                if (!isDefaultHSV(obj->m_detailColor->m_hsv))
                    secondColor = m_effectManager->colorForEffect(secondColor, obj->m_detailColor->m_hsv);

                obj->updateSecondaryColor(secondColor);

                float detailOpacity = secondaryColorID > 0 ? m_effectManager->activeOpacityForIndex(secondaryColorID) : 1.0f;

                if (obj->m_groupCount > 0) {
                    for (int j = 0; j < obj->m_groupCount; j++) {
                        detailOpacity = detailOpacity * m_effectManager->opacityModForGroup(obj->getGroupID(j));
                    }
                }
                obj->m_detailColor->m_opacity = detailOpacity;
            }

            if (obj->m_hasAnimatedChild)
                ((AnimatedGameObject*)obj)->updateChildSpriteColor(modifiedBgColor);
        }

        if (!m_previewMode && obj->isColorObject())
            opacity *= 0.7f;

        if (m_previewMode && m_updateColorSprites && obj->m_colorSprite != NULL)
            obj->setOpacity(0); // dead

        obj->setOpacity(opacity);

        if (m_previewMode || !obj->m_updateEditorColor || obj->m_isSelected)
            obj->m_updateEditorColor = false;
        else
            obj->updateObjectEditorColor();

        obj->setPosition(obj->getRealPosition());
    }

    updateEnterEffects(dt);
    processAreaVisualActions(dt);
    updateParticles(dt);
    m_updateColorSprites = false;
    sortBatchnodeChildren(0.0f);
    updateKeyframeObjects();
    updateDebugDraw();
}