bool GJBaseGameLayer::isGroupParentOf(GameObject* object, int groupID)
{
    if (!object) return false;
    CCArray* groups = m_parentGroupsDict->objectForKey(groupID);
    return groups && groups->containsObject(object);
}