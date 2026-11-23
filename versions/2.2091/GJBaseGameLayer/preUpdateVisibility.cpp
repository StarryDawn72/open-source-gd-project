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