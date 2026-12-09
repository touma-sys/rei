#pragma once
#include "Game/Boss/Core/BTNode.h"
#include <vector>
#include <memory>

// 毎フレーム、一番上の子から調べ直すセレクター（上の子が割り込める）
class BTReactiveSelector : public BTNode
{
public:
	BTReactiveSelector();
	Execution Run(float elapsedTime) override;
	void AddChild(std::unique_ptr<BTNode> child);   // 子を追加する
private:
	std::vector<std::unique_ptr<BTNode>> m_children;  // 子たち
};