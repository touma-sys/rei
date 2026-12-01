#pragma once
#include "BTSelector.h"

#include "GameMath.h"
#include "BTSequence.h"
#include "BTWait.h"
#include "BTWarpSign.h"
#include "BTWarp.h"
#include "BTRush.h"
#include "BTSetCharge.h"
#include "BTShoot.h"
#include "BTSetSummonCircle.h"
#include "BTSummon.h"
#include "BTIsPlayerNear.h"
#include "BTRandomSkill.h"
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