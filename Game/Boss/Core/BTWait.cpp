#include "pch.h"
#include "BTWait.h"
BTWait::BTWait(float waitTime)
	: m_waitTime{ waitTime }
	, m_remainingTime{ waitTime }
{
}
Execution BTWait::Run(float elapsedTime) {
	m_remainingTime -= elapsedTime;
	if (m_remainingTime <= 0.0f) {
		m_remainingTime = m_waitTime;
		return Execution::Success;
	}
	return Execution::Running;
}