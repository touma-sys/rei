#pragma once
#include"BTNode.h"
#include <vector>
#include <memory>
class BTSequence:public BTNode
{
public:
	BTSequence();
	Execution  Run(float elapsedTime) override;
	void AddChild(std::unique_ptr<BTNode> child);
	int GetCurrentIndex()const;
private:
	int m_currentIndex;   // 今、何番目の子か
std::vector<std::unique_ptr<BTNode>> m_children;   // 子たち
};


