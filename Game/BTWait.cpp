#include "pch.h"
#include "BTWait.h"
BTWait::BTWait(float waitTime)
	: m_waitTime{ 0 }
	, m_remainingTime{ 0 }
{
}
Execution  BTWait::Run(float elapsedTime) {
	m_remainingTime -= elapsedTime;
	if (m_remainingTime <0.0f) {
		m_remainingTime = elapsedTime;
		return Execution::Success;
	}
	return Execution::Running;
}
