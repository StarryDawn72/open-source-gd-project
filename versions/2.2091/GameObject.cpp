#include "GameObject.h"

using namespace cocos2d;

bool GameObject::getObjectRectDirty()
{
    return m_isObjectRectDirty;
}

const CCRect& GameObject::getObjectRect()
{
    return getObjectRect2(m_spriteWidthScale, m_spriteHeightScale);
}

CCRect* getObjectRectPointer()
{
    if (m_isObjectRectDirty)
        getObjectRect();
    
    return &m_objectRect;
}

/*
	Calculates the Y-coordinate of the angled
	face of a slope with a given X-coordinate.
*/
double GameObject::slopeYPos(float x) {
    CCRect objectRect = getObjectRect();

    double minX  = objectRect.getMinX();
    double maxX  = objectRect.getMaxX();
    double minY  = objectRect.getMinY();
    double maxY  = objectRect.getMaxY();

    double slope = objectRect.size.height / objectRect.size.width;
    double yPos;

    if (minX < x) {
        double dx = x - maxX;

        if (m_slopeUphill)
            yPos = maxY + dx * slope;
        else
            yPos = minY - dx * slope;
    }
	else {
        double dx = minX - x;

        if (m_slopeUphill)
            yPos = minY - dx * slope;
        else
            yPos = maxY + dx * slope;
    }

    if (m_slopeIsHazard) {
        if (slopeFloorTop())
            return yPos - 4.0;
        else
            return yPos + 4.0;
    }

    return yPos;
}

/*
	Overload that returns the Y-coordinate of the
	point at which the slope rises given a CCRect.
*/
double GameObject::slopeYPos(CCRect *rect)
{

    if (m_slopeUphill == slopeFloorTop())
        return slopeYPos(rect->getMaxX());
	else
		return slopeYPos(rect->getMinX());

}

double GameObject::slopeYPos(GameObject *object)
{
    return this->slopeYPos(&object->getObjectRect());
}

CCRect GameObject::getObjectRect(float width, float height)
{
    if (m_isMirroredByScale) {
        m_scaleX = fabs(m_scaleX);
        m_scaleY = fabs(m_scaleY);
    }

    CCSize size = CCSizeMake(m_width * m_scaleX, m_height * m_scaleY);

    size.width *= width;
    size.height *= height;

    CCPoint intrinsicOffset = getBoxOffset();

    if (m_hasSwappedDimensions) {
        float h = size.height;
        size.height = size.width;
        size.width = h;
    }

    CCPoint pos = getRealPosition() + intrinsicOffset;

    return CCRectMake(
        pos.x - (size.width / 2),
        pos.y - (size.height / 2),
        size.width,
        size.height
    );
}

const cocos2d::CCRect& GameObject::getObjectRect2(float width, float height)
{
    CCRect rect;

    if (m_isObjectRectDirty) {
        m_isObjectRectDirty = false;

        if (m_shouldUseOuterOb)
            rect = getOuterObjectRect();
        else
            rect = getObjectRect(width, height);

        m_objectRect = rect;
    }
    
    return m_objectRect;
}

CCParticleSystemQuad* GameObject::createAndAddParticle(int objectType, const char *plistName, int tag, tCCPositionType positionType)
{
	if (!PL || this->m_hasNoParticles)
		return NULL;

	auto particle = PL->createParticle(objectType, plistName, tag, positionType);
	m_particleString = GL->getParticleKey(objectType, plistName, tag, positionType);

	m_hasParticles = true;
	return particle;
}