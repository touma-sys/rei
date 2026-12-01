#include "pch.h"
#include "BTSelector.h"

BTSelector::BTSelector()
	: m_currentIndex{ 0 }
{
}

void BTSelector::AddChild(std::unique_ptr<BTNode> child) {
	m_children.push_back(std::move(child));
}

Execution BTSelector::Run(float elapsedTime) {
	if (m_children.empty()) {
		return Execution::Failure;
	}

	Execution result = m_children[m_currentIndex]->Run(elapsedTime);

	if (result == Execution::Running) {   // 実行中 → 続ける
		return Execution::Running;
	}
	if (result == Execution::Success) {   // 成功 → セレクター全体も成功
		m_currentIndex = 0;
		return Execution::Success;
	}

	// 失敗 → 次の子を試す
	m_currentIndex++;
	if (m_currentIndex >= (int)m_children.size()) {   // 全部失敗
		m_currentIndex = 0;
		return Execution::Failure;
	}
	return Execution::Running;
}