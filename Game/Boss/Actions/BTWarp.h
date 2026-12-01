#pragma once
#include"Game/Boss/Core/BTNode.h"
#include"Game/Game/GameMath.h"
class Boss;
class BTWarp
	:public BTNode
{
public:
	BTWarp(Boss& boss);
	Execution  Run(float elapsedTime)override;
private:
	Boss& m_boss;


};

