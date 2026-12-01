#include "pch.h"
#include "BTIsPlayerNear.h"
#include "Game/Boss/Boss.h"
#include <cmath>

BTIsPlayerNear::BTIsPlayerNear(Boss& boss, float distance)
	: m_boss{ boss }
	, m_distance{ distance }
{
}

Execution BTIsPlayerNear::Run(float elapsedTime) {
	Vector2D boss = m_boss.GetPosition();
	Vector2D player = m_boss.GetPlayerPosition();
	float dx = player.x - boss.x;
	float dy = player.y - boss.y;
	float length = std::sqrt(dx * dx + dy * dy);

	if (length < m_distance) {
		return Execution::Success;   // 近い
	}
	return Execution::Failure;       // 遠い
}