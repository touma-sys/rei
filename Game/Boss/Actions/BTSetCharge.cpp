#include "pch.h"
#include "BTSetCharge.h"
#include "Game/Boss/Boss.h"

BTSetCharge::BTSetCharge(Boss& boss, bool isCharging)
	: m_boss{ boss }
	, m_isCharging{ isCharging }
{
}

Execution BTSetCharge::Run(float elapsedTime) {
	m_boss.SetCharging(m_isCharging);
	return Execution::Success;
}