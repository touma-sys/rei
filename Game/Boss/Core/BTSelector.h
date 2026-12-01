#pragma once
#include "BTNode.h"
#include <vector>
#include <memory>

// 子を上から試す（どれか成功したら成功、全部失敗したら失敗）
class BTSelector : public BTNode
{
public:
	BTSelector();
	Execution Run(float elapsedTime) override;
	void AddChild(std::unique_ptr<BTNode> child);
private:
	int m_currentIndex;                               // 今、何番目の子を試しているか
	std::vector<std::unique_ptr<BTNode>> m_children;  // 子たち
};