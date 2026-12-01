#pragma once
#include "Game/Game/GameMath.h"
#include "Game/Boss/Core/BTSelector.h"
#include "Game/Boss/Core/BTIsPlayerNear.h"
#include "Game/Boss/Core/BTRandomSkill.h"
#include "Game/Boss/Core/BTSequence.h"
#include "Game/Boss/Core/BTWait.h"

#include "Game/Boss/Actions/BTWarpSign.h"
#include "Game/Boss/Actions/BTWarp.h"
#include "Game/Boss/Actions/BTRush.h"
#include "Game/Boss/Actions/BTSetCharge.h"
#include "Game/Boss/Actions/BTShoot.h"
#include "Game/Boss/Actions/BTSetSummonCircle.h"
#include "Game/Boss/Actions/BTSummon.h"

class Boss;

class BossAI
{
public:
	BossAI(Boss& boss);
	void Initialize();
	void Update(float elapsedTime);
private:
	Boss& m_boss;
	BTSelector m_root;   // 一番上の判断（逃げる or 攻撃）
};