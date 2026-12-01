#include "CCCircleWave.h"

using namespace cocos2d;

void CCCircleWave::updatePosition(float dt)
{
	if (m_target) setPosition(m_target->getPosition());
}

CCCircleWave::~CCCircleWave()
{
    if (m_target) m_target->release();
}

void CCCircleWave::setPosition(const CCPoint& position)
{
    setPosition(position);
    m_position = position;
}

/*
	CCNode::draw override. Uses the current drawn
	radius to choose from a set of hard coded LOD's
	every draw call.
*/
void CCCircleWave::draw()
{
	if (m_blendAdditive)
		ccGLBlendFunc(GL_SRC_ALPHA, GL_ONE);

	if (m_circleMode == CircleMode::Outline)
		glLineWidth(m_lineWidth);

	float opacity = MIN(MAX(0.0f, m_opacityMod * m_opacity), 255.0f);

	ccDrawColor4B(m_color.r, m_color.g, m_color.b, opacity);

	unsigned int segments;
	if      (m_radius < 10.0f)  segments = 10;
	else if (m_radius < 20.0f)  segments = 15;
	else if (m_radius < 40.0f)  segments = 20;
	else if (m_radius < 200.0f) segments = 30;
	else                        segments = 50;

	if (m_circleMode == CircleMode::Outline)
		ccDrawCircle(m_position, m_radius, 0, segments, false);
	else
		ccDrawFilledCircle(m_position, m_radius, 0, segments);

	if (m_blendAdditive)
		ccGLBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
}

void CCCircleWave::removeMeAndCleanup()
{
    if (m_delegate)
        m_delegate->circleWaveWillBeRemoved(this);

    CCNode::removeMeAndCleanup();
}

void CCCircleWave::baseSetup(float radius)
{
    m_radius = radius;
    m_opacity = 255.0f;
    m_opacityMod = 1.0f;
    m_color.r = 255;
    m_color.g = 255;
    m_color.b = 255;
    m_lineWidth = 2;
    m_circleMode = CircleMode::Filled;
    m_target = NULL;
    m_blendAdditive = true;
}

bool CCCircleWave::init(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut)
{
	baseSetup(startRadius);
	CCAction* action;

	// fade in and out over duration seconds.
	if (fadeIn) {
		m_opacity = 0.0f;

        action = CCSpawn::create(
            CCActionTween::create(duration, "radius", m_radius, endRadius),
            CCSequence::create(
                CCActionTween::create(duration * 0.5f, "opacity", m_opacity, 255.0f),
                CCActionTween::create(duration * 0.5f, "opacity", 255.0f, 0.0f),
                CCCallFunc::create(this, callfunc_selector(CCCircleWave::removeMeAndCleanup)),
                NULL
            ),
            NULL
        );
	}
	else { // fade out only.

		CCActionInterval* radiusTween = CCActionTween::create(duration, "radius", m_radius, endRadius);
		CCActionInterval* opacityTween = CCActionTween::create(duration, "opacity", m_opacity, 0.0f);

		if (easeOut) {
			// ease the radius and fade tweens if the "easeOut" parameter is true
			radiusTween = CCEaseOut::create(radiusTween, 2.0f);
			opacityTween = CCEaseOut::create(CCActionTween::create(duration, "opacity", m_opacity, 0.0f), 2.0f);
		}

        action = CCSequence::create(
            CCSpawn::create(radiusTween, opacityTween, NULL),
            CCCallFunc::create(this, callfunc_selector(CCCircleWave::removeMeAndCleanup)),
            NULL
        );
	}

	CCDirector::sharedDirector()->getActionManager()->addAction(action, this, false);
	return true;
}

CCCircleWave* CCCircleWave::create(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut)
{
    CCCircleWave* ret = new CCCircleWave();
    if (ret->init(startRadius, endRadius, duration, fadeIn, easeOut)) {
        ret->autorelease();
        return ret;
    }
	else {
        delete ret;
        return NULL;
    }
}

CCCircleWave* CCCircleWave::create(float startRadius, float endRadius, float duration, bool fadeIn)
{
    return CCCircleWave::create(startRadius, endRadius, duration, fadeIn, true);
}

void CCCircleWave::followObject(CCNode* newTarget, bool staticPosition)
{
	if (m_target) m_target->release();
	m_target = newTarget;
	m_target->retain();

	unschedule(schedule_selector(CCCircleWave::updatePosition));

	if (!staticPosition)
		schedule(schedule_selector(CCCircleWave::updatePosition), 0);

	setPosition(m_target->getPosition());
}

void CCCircleWave::updateTweenAction(float value, const char* key)
{
	std::string keyString = std::string(key);

	if (keyString == "opacity")
        m_opacity = value;
	else if (keyString == "radius")
        m_radius = value;

	if (m_target) setPosition(m_target->getPosition());
}