#pragma once
#include "Core/BTNode.h"
#include "Boss.h"
class BTFlinch:
	public BTNode
{
public: 
	BTFlinch(Boss& boss);
	Execution Run(float elapsedTime)override;
private:
	Boss& m_boss;
};

