#include "pch.h"
#include "Game/Boss/Boss.h"
#include "BTBackStep.h"
#include "Game/Game/Screen.h"

BTBackStep::BTBackStep(Boss& boss)
	: m_boss{ boss }
	, m_bossdirection{}
	, m_isStarted{ false }
{
}

Execution BTBackStep::Run(float elapsedTime) {
	if (!m_isStarted){
		// ← ここに、さっきの「向きを決める if」を書く
		if (m_boss.GetPosition().x - m_boss.GetPlayerPosition().x < 0) {
			m_bossdirection = 1.0f;
		}
		else {
			m_bossdirection = -1.0f;
		}
	m_isStarted =true;
}
	Vector2D pos = m_boss.GetPosition();
	pos.x += m_bossdirection*BOSS_SPEED*elapsedTime;
	m_boss.SetPosition(pos);
	if(m_boss.GetPosition().x<100.0f||m_boss.GetPosition().x > Screen::WIDTH - 100.0f){
	m_isStarted = false;
		return Execution::Success;
	}
	return Execution::Running;
}