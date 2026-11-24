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