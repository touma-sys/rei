#pragma once
#include"BTNode.h"
class Boss;
class BTWarp
	:public BTNode

{
public:
	BTWarp(Boss& boss);
private:
	Execution  Run(float elapsedTime)override;
	Boss m_boss;
};

