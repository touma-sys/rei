#pragma once
#include "Game/Boss/Core/BTNode.h"
class Boss;

class BTSetCharge : public BTNode
{
public:
	BTSetCharge(Boss& boss, bool isCharging);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	bool m_isCharging;   // true：光らせる / false：やめる
};