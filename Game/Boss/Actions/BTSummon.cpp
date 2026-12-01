#include "pch.h"
#include "BTSummon.h"
#include "Game/Boss/Boss.h"

BTSummon::BTSummon(Boss& boss, int count)
	: m_boss{ boss }
	, m_count{ count }
{
}

Execution BTSummon::Run(float elapsedTime) {
	Vector2D center = m_boss.GetPosition();

	// ボスの下に、横一列に並べて呼ぶ
	for (int i = 0; i < m_count; i++) {
		float offsetX = (i - (m_count - 1) / 2.0f) * 80.0f;
		m_boss.SummonMinion(Vector2D{ center.x + offsetX, center.y + 80.0f });
	}
	return Execution::Success;
}