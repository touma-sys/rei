#include "pch.h"
#include "BTShoot.h"
#include "Game/Boss/Boss.h"
#include <cmath>

BTShoot::BTShoot(Boss& boss, int count, float speed, float angleOffset)
	: m_boss{ boss }
	, m_count{ count }
	, m_speed{ speed }
	, m_angleOffset{ angleOffset }
{
}

Execution BTShoot::Run(float elapsedTime) {
	Vector2D center = m_boss.GetPosition();

	// 360度を等分して、全方向に撃つ
	for (int i = 0; i < m_count; i++) {
		float angle = DX_TWO_PI_F * i / m_count + m_angleOffset;
		Vector2D velocity{ std::cos(angle) * m_speed, std::sin(angle) * m_speed };
		m_boss.FireBullet(center, velocity);
	}
	return Execution::Success;
}