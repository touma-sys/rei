#include "pch.h"
#include "BTReactiveSelector.h"
BTReactiveSelector::BTReactiveSelector() 
:m_children{}
,m_runningIndex{-1}
{

}
void BTReactiveSelector::AddChild(std::unique_ptr<BTNode> child) {
	m_children.push_back(std::move(child));
}
Execution BTReactiveSelector::Run(float elapsedTime) {
for (int i = 0; i < (int)m_children.size(); i++) {
	Execution result = m_children[i]->Run(elapsedTime);

	if (result == Execution::Failure) {
		continue;      // 次の子へ
	}
	if (m_runningIndex != -1 && i < m_runningIndex) {
		m_children[m_runningIndex]->Reset();   // 割り込まれた子を最初に戻す
	}
	m_runningIndex = i;   // 今動いている子を覚えておく

	return result;   // Running か Success なら、それを返して終わり
}
m_runningIndex = -1;   // 全部 Failure → 誰も動いていない  
return Execution::Failure;   // 全部の子が Failure だった
}


// 最初に戻す（子どもも全部）
void BTReactiveSelector::Reset() {
	m_runningIndex = -1;   // 誰も動いていない状態に戻す

	// 子ども全員を最初に戻す
	for (int i = 0; i < (int)m_children.size(); i++) {
		m_children[i]->Reset();
	}
}
