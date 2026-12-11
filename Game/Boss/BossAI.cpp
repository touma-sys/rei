/**
 * @file   BossAI.cpp
 *
 * @brief  ボスのAI（ビヘイビアツリーの組み立てと実行）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BossAI.h"
#include "Boss.h"
#include <memory>
#include "Game/Boss/Actions/BossFlinching.h"
#include "Game/Boss/Actions/BTPhaseChange.h"
#include "Game/Boss/Actions/BTSpawnClones.h"
#include "Game/Boss/Actions/BTWaitByPhase.h"
#include "Game/Boss/Actions/BTUltimate.h"

#include "BTFlinch.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 */
BossAI::BossAI(Boss& boss)
	: m_boss{ boss }
{
}



/**
 * @brief ビヘイビアツリーを組み立てる
 *
 * @param なし
 *
 * @return なし
 */
void BossAI::Initialize() {
	// ===== ① 逃げる：プレイヤーが近ければ、遠くへワープ =====
	auto escape = std::make_unique<BTSequence>();
	escape->AddChild(std::make_unique<BTIsPlayerNear>(m_boss, 300.0f));
	escape->AddChild(std::make_unique<BTWarpSign>(m_boss));
	escape->AddChild(std::make_unique<BTWait>(0.8f));
	escape->AddChild(std::make_unique<BTWarp>(m_boss));
	escape->AddChild(std::make_unique<BTSpawnClones>(m_boss));   // 第2形態から：ワープしたら偽物を出す

	// ===== ② 攻撃：3つの技（0:召喚 1:弾幕 2:突撃 の順で入れる） =====
	auto skills = std::make_unique<BTRandomSkill>(m_boss);

	// 0：召喚
	auto summon = std::make_unique<BTSequence>();
	summon->AddChild(std::make_unique<BTSetSummonCircle>(m_boss, true));
	summon->AddChild(std::make_unique<BTWait>(1.0f));
	summon->AddChild(std::make_unique<BTSummon>(m_boss, 3,5));
	summon->AddChild(std::make_unique<BTSetSummonCircle>(m_boss, false));
	summon->AddChild(std::make_unique<BTWait>(0.5f));
	skills->AddSkill(std::move(summon));

	// 1：弾幕
	auto barrage = std::make_unique<BTSequence>();
	barrage->AddChild(std::make_unique<BTSetCharge>(m_boss, true));
	barrage->AddChild(std::make_unique<BTWait>(1.0f));
	barrage->AddChild(std::make_unique<BTSetCharge>(m_boss, false));
	barrage->AddChild(std::make_unique<BTShoot>(m_boss, 16, 250.0f, 0.0f));
	barrage->AddChild(std::make_unique<BTWait>(0.4f));
	barrage->AddChild(std::make_unique<BTShoot>(m_boss, 16, 250.0f, DX_PI_F / 16.0f));
	barrage->AddChild(std::make_unique<BTWait>(0.4f));
	barrage->AddChild(std::make_unique<BTShoot>(m_boss, 16, 250.0f, 0.0f));
	barrage->AddChild(std::make_unique<BTWait>(0.5f));
	skills->AddSkill(std::move(barrage));

	// 2：突撃
	    auto rush = std::make_unique<BTSequence>();
		rush->AddChild(std::make_unique<BTWait>(1.0f));
		rush->AddChild(std::make_unique<BTRush>(m_boss));       
		rush->AddChild(std::make_unique<BTWait>(0.5f));         
		skills->AddSkill(std::move(rush));                     

	auto attack = std::make_unique<BTSequence>();
	attack->AddChild(std::make_unique<BTWaitByPhase>(m_boss, 1.0f, 0.4f));   // 休む（第3形態は0.4秒）
	attack->AddChild(std::move(skills));                // 技を選んで実行

	// ===== 通常の流れ：逃げる → ダメなら攻撃 =====
	auto normal = std::make_unique<BTSelector>();
	normal->AddChild(std::move(escape));
	normal->AddChild(std::move(attack));

	// ===== 一番上：切りかわり → 大技 → 怯み → 通常の流れ（上ほど優先） =====
	m_root.AddChild(std::make_unique<BTPhaseChange>(m_boss));   // 形態の切りかわり中は止める
	m_root.AddChild(std::make_unique<BTUltimate>(m_boss));      // 第3形態で体力が少なくなったら大技
	m_root.AddChild(std::make_unique<BTFlinch>(m_boss));        // 怯み中は止める
	m_root.AddChild(std::move(normal));                         // 通常の流れ
}



/**
 * @brief ビヘイビアツリーを実行する
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void BossAI::Update(float elapsedTime) {
	m_root.Run(elapsedTime);
}