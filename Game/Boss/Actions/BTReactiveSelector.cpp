#include "pch.h"
#include "BTReactiveSelector.h"
BTReactiveSelector::BTReactiveSelector() 
:m_children{}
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

	return result;   // Running か Success なら、それを返して終わり
}

return Execution::Failure;   // 全部の子が Failure だった
}