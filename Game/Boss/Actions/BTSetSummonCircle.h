#pragma once
#include "Game/Boss/Core/BTNode.h"
class Boss;

class BTSetSummonCircle : public BTNode
{
public:
	BTSetSummonCircle(Boss& boss, bool isShow);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	bool m_isShow;   // true：召喚陣を出す / false：消す
};