#include "pch.h"
#include "BTSetSummonCircle.h"
#include "Game/Boss/Boss.h"

BTSetSummonCircle::BTSetSummonCircle(Boss& boss, bool isShow)
	: m_boss{ boss }
	, m_isShow{ isShow }
{
}

Execution BTSetSummonCircle::Run(float elapsedTime) {
	m_boss.SetSummonCircle(m_isShow);
	return Execution::Success;
}