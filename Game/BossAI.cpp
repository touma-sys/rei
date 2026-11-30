#include "pch.h"
#include "BossAI.h"
#include "GameMath.h"
#include "BTWait.h"
#include "BTWarpSign.h"
#include "BTWarp.h"
#include "BTRush.h"
#include "BTSetCharge.h"
#include "Boss.h"
#include "BTSetSummonCircle.h"
#include "BTSummon.h"
#include "BTShoot.h"
#include <memory>

BossAI::BossAI(Boss& boss)
	: m_boss{ boss }
	, m_attackIndex{ -1 }       // まだ技を選んでいない
	, m_previousAttack{ -1 }
{
}

void BossAI::Initialize() {
	// 突撃：ワープの予兆 → ワープ → ため → 弧を描いて突撃 → 休む
	m_rushSequence.AddChild(std::make_unique<BTWarpSign>(m_boss));
	m_rushSequence.AddChild(std::make_unique<BTWait>(2.0f));
	m_rushSequence.AddChild(std::make_unique<BTWarp>(m_boss));
	m_rushSequence.AddChild(std::make_unique<BTWait>(2.0f));
	m_rushSequence.AddChild(std::make_unique<BTRush>(m_boss));
	m_rushSequence.AddChild(std::make_unique<BTWait>(2.0f));

	// 召喚（仮：待つだけ）
	m_summonSequence.AddChild(std::make_unique<BTWait>(2.0f));

	// 弾幕：光る → 1秒ため → 3回撃つ（2回目は隙間をずらす）→ 休む
	m_barrageSequence.AddChild(std::make_unique<BTSetCharge>(m_boss, true));
	m_barrageSequence.AddChild(std::make_unique<BTWait>(1.0f));
	m_barrageSequence.AddChild(std::make_unique<BTSetCharge>(m_boss, false));
	m_barrageSequence.AddChild(std::make_unique<BTShoot>(m_boss, 16, 250.0f, 0.0f));
	m_barrageSequence.AddChild(std::make_unique<BTWait>(0.4f));
	m_barrageSequence.AddChild(std::make_unique<BTShoot>(m_boss, 16, 250.0f, DX_PI_F / 16.0f));
	m_barrageSequence.AddChild(std::make_unique<BTWait>(0.4f));
	m_barrageSequence.AddChild(std::make_unique<BTShoot>(m_boss, 16, 250.0f, 0.0f));
	m_barrageSequence.AddChild(std::make_unique<BTWait>(1.5f));

	// 召喚：召喚陣 → 1秒ため → 3体呼ぶ → 召喚陣を消す → 休む
	m_summonSequence.AddChild(std::make_unique<BTSetSummonCircle>(m_boss, true));
	m_summonSequence.AddChild(std::make_unique<BTWait>(1.0f));
	m_summonSequence.AddChild(std::make_unique<BTSummon>(m_boss, 3));
	m_summonSequence.AddChild(std::make_unique<BTSetSummonCircle>(m_boss, false));
	m_summonSequence.AddChild(std::make_unique<BTWait>(1.5f));
}

void BossAI::Update(float elapsedTime) {
	// 最初（-1）は「終わった」扱いにして、すぐ最初の技を選ぶ
	Execution result = Execution::Success;

	// 今の技のシーケンスを動かす
	if (m_attackIndex == 0) {
		result = m_summonSequence.Run(elapsedTime);
	}
	if (m_attackIndex == 1) {
		result = m_barrageSequence.Run(elapsedTime);
	}
	if (m_attackIndex == 2) {
		result = m_rushSequence.Run(elapsedTime);
	}

	// 技が終わったら、マルコフ連鎖で次の技を選ぶ
	if (result != Execution::Running) {
		m_previousAttack = m_attackIndex;
		m_attackIndex = m_skillSelector.SelectNext(m_previousAttack, false);
	}
}