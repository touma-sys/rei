#include "pch.h"
#include "BTSequence.h"
BTSequence::BTSequence()
	: m_currentIndex{ 0 }
{
}
void BTSequence::AddChild(std::unique_ptr<BTNode> child)
{
	m_children.push_back(std::move(child));
}
Execution  BTSequence::Run(float elapsedTime) {
	Execution result = m_children[m_currentIndex]->Run(elapsedTime);
	if (result == Execution::Running) {
		return Execution::Running;
	}
	if (result == Execution::Failure) {
		m_currentIndex = 0;
		return Execution::Failure;
	}
	m_currentIndex++;                               // ① 1つ進める

	if (m_currentIndex == m_children.size()) {       // ② 全部終わったら
		m_currentIndex = 0;
		return Execution::Success;
	}

	return Execution::Running;                      // ③ まだ残っている
}
int BTSequence::GetCurrentIndex() const{
	return m_currentIndex;
}