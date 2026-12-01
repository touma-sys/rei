#pragma once
#include "BTNode.h"
class Boss;

// プレイヤーが近ければ Success、遠ければ Failure
class BTIsPlayerNear : public BTNode
{
public:
	BTIsPlayerNear(Boss& boss, float distance);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	float m_distance;   // これより近ければ「近い」
};