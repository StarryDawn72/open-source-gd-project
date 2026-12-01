#include "RingObject.h"

void RingObject::powerOnObject(int state)
{
	powerOnObject(state);

	if (!m_isRingPoweredOn && !GM->m_performanceMode && !GM->m_editorEnabled && !m_hasNoEffects) {
		spawnCircle();
	}
}

/*
	Spawns the expanding ripple effect when the player
	touches an orb, unless it's a player touch toggle block.
*/
void RingObject::spawnCircle()
{
	if ( PL && !m_hasNoEffects && m_objectID != kObjectPlayerTouchToggleBlock )
	{
		float startRadius = 5.0f;
		float endRadius = 55.0f;
		float duration = 0.25f;
		bool fadeIn = false;

		auto circleEffect = CCCircleWave::create(startRadius, endRadius, duration, fadeIn);

		circleEffect->setPosition(getPosition());
		PL->m_objectLayer->addChild(circleEffect, 0);

		circleEffect->m_circleMode = CircleMode::Outline;
		circleEffect->followObject(this, false);
		circleEffect->m_delegate = PL;
		
		PL->addCircle(circleEffect);
	}
}