#pragma once
#include"Game/Boss/Core/BTNode.h"
#include"Game/Game/GameMath.h"

class Player;
class Boss;
class BTBackStep
	:public BTNode
{
public:
	BTBackStep(Boss& boss );
	Execution  Run(float elapsedTime)override;
private:
	Boss& m_boss;
	static constexpr float BOSS_SPEED = 1000.0f;
	float m_bossdirection;
	bool m_isStarted;
};


