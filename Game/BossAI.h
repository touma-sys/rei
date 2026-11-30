#pragma once
#include"BTSequence.h"
#include"SkillSelector.h"
#include "BTWait.h"
#include "BTWarpSign.h" 
#include "BTWarp.h"
#include "BTBackStep.h"
#include"BTRush.h"
#include<memory>
class Boss;

class BossAI
{
public:
	BossAI(Boss& boss);
	void Initialize();
	void Update(float elapsedTime);
private:
	Boss& m_boss;
	BTSequence m_summonSequence;   // 召喚
	BTSequence m_barrageSequence;   // 弾幕
	BTSequence m_rushSequence;   // 突撃
	SkillSelector m_skillSelector;   // 次の技を選ぶ係
	int m_attackIndex;               // 今の技の番号
	int m_previousAttack;            // 前の技の番号
};

