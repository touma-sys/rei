#include "pch.h"
#include "BTRandomSkill.h"
#include "Game/Boss/Boss.h"

BTRandomSkill::BTRandomSkill(Boss& boss)
	: m_boss{ boss }
	, m_currentSkill{ -1 }
	, m_previousSkill{ -1 }
	, m_isRunning{ false }
{
}

void BTRandomSkill::AddSkill(std::unique_ptr<BTNode> skill) {
	m_skills.push_back(std::move(skill));
}

Execution BTRandomSkill::Run(float elapsedTime) {
	if (m_skills.empty()) {
		return Execution::Failure;
	}

	// 技の途中でなければ、マルコフ連鎖で次の技を選ぶ
	if (!m_isRunning) {
		m_previousSkill = m_currentSkill;
		m_currentSkill = m_skillSelector.SelectNext(m_previousSkill, m_boss.HasMinion());
		m_isRunning = true;
	}

	Execution result = m_skills[m_currentSkill]->Run(elapsedTime);
	if (result != Execution::Running) {
		m_isRunning = false;   // 技が終わった
	}
	return result;
}