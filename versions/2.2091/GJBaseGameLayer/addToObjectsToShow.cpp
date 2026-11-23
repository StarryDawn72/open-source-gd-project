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