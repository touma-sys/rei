#pragma once
#include "Game/Boss/Core/BTNode.h"
class Boss;

class BTSummon : public BTNode
{
public:
	BTSummon(Boss& boss, int count);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	int m_count;   // 何体呼ぶか
};