#pragma once
#include"Game/Boss/Core/BTNode.h"
#include"Game/Game/GameMath.h"
	class Boss;
class BTWarpSign
	:public BTNode
{
public:
	BTWarpSign(Boss& boss);
	 Execution  Run(float elapsedTime)override;
private:
	Boss& m_boss;
	static constexpr int WARP_POINT_COUNT = 5;
	static constexpr float FAR_DISTANCE = 400.0f;   // これより遠い場所を選ぶ
static constexpr Vector2D WARP_POINTS[(6)] = {
	{150,200},
	{1000,200},
	{640,300},
	{150,300},
	{100,500},
   { 1000,500 },

};

};

