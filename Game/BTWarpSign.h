#pragma once
#include"BTNode.h"
#include"GameMath.h"
	class Boss;
class BTWarpSign
	:public BTNode
{
public:
	BTWarpSign(Boss& boss);
	 Execution  Run(float elapsedTime)override;
private:
	Boss& m_boss;
static constexpr Vector2D WARP_POINTS[(6)] = {
	{150,200},
	{1000,200},
	{640,300},
	{150,300},
	{100,500},
   { 1000,500 },

};

};

