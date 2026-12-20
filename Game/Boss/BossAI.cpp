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
#include "Game/Boss/Actions/BTShootFan.h"
#include "Game/Boss/Actions/BTShootSpiral.h"
#include "Game/Boss/Core/BTIsPhase.h"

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
 * @brief ビヘイビアツリーを組み立てる（形態ごとに別のツリーを持ち、今の形態のツリーだけが動く）
 *
 * @param なし
 *
 * @return なし
 */
void BossAI::Initialize() {
	// ===== 一番上：切りかわり → 大技 → 怯み → 今の形態のツリー（上ほど優先。毎フレーム上から調べ直す） =====
	m_root.AddChild(std::make_unique<BTPhaseChange>(m_boss));   // 形態の切りかわり中は止める
	m_root.AddChild(std::make_unique<BTUltimate>(m_boss));      // 第3形態で体力が少なくなったら大技
	m_root.AddChild(std::make_unique<BTFlinch>(m_boss));        // 怯み中は止める
	m_root.AddChild(MakePhase1Tree());                          // 第1形態のときだけ動く
	m_root.AddChild(MakePhase2Tree());                          // 第2形態のときだけ動く
	m_root.AddChild(MakePhase3Tree());                          // 第3形態のときだけ動く
}



/**
 * @brief 第1形態のツリー（様子見：待ちが長い。近づかれたらワープで逃げるだけ）
 *
 * @param なし
 *
 * @return 第1形態のツリー
 */
std::unique_ptr<BTNode> BossAI::MakePhase1Tree() {
	// 逃げる：プレイヤーが近ければ、遠くへワープ
	auto escape = std::make_unique<BTSequence>();
	escape->AddChild(std::make_unique<BTIsPlayerNear>(m_boss, 300.0f));
	escape->AddChild(std::make_unique<BTWarpSign>(m_boss));
	escape->AddChild(std::make_unique<BTWait>(0.8f));
	escape->AddChild(std::make_unique<BTWarp>(m_boss));

	// 技（0:召喚 1:弾幕 2:突撃 の順で入れる）
	auto skills = std::make_unique<BTRandomSkill>(m_boss, 1);
	skills->AddSkill(MakeSummon());

	// 弾幕：全方向に16発を3回（前と同じ）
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

	// 突撃：1回
	auto rush = std::make_unique<BTSequence>();
	rush->AddChild(std::make_unique<BTWait>(1.0f));
	rush->AddChild(std::make_unique<BTRush>(m_boss));
	rush->AddChild(std::make_unique<BTWait>(0.5f));
	skills->AddSkill(std::move(rush));

	// 攻撃：長めに休んでから技
	auto attack = std::make_unique<BTSequence>();
	attack->AddChild(std::make_unique<BTWait>(1.2f));
	attack->AddChild(std::move(skills));

	// 逃げる → ダメなら攻撃
	auto normal = std::make_unique<BTSelector>();
	normal->AddChild(std::move(escape));
	normal->AddChild(std::move(attack));

	// 入口：第1形態のときだけ
	auto tree = std::make_unique<BTSequence>();
	tree->AddChild(std::make_unique<BTIsPhase>(m_boss, 1));
	tree->AddChild(std::move(normal));
	return tree;
}



/**
 * @brief 第2形態のツリー（追いつめる：ワープしたら分身。プレイヤーをねらう扇形の弾幕。待ちが短い）
 *
 * @param なし
 *
 * @return 第2形態のツリー
 */
std::unique_ptr<BTNode> BossAI::MakePhase2Tree() {
	// 逃げる：ワープしたら分身を出す
	auto escape = std::make_unique<BTSequence>();
	escape->AddChild(std::make_unique<BTIsPlayerNear>(m_boss, 300.0f));
	escape->AddChild(std::make_unique<BTWarpSign>(m_boss));
	escape->AddChild(std::make_unique<BTWait>(0.8f));
	escape->AddChild(std::make_unique<BTWarp>(m_boss));
	escape->AddChild(std::make_unique<BTSpawnClones>(m_boss));

	auto skills = std::make_unique<BTRandomSkill>(m_boss, 2);
	skills->AddSkill(MakeSummon());

	// 弾幕：プレイヤーに向けて扇形を3回（最後は広く）
	auto barrage = std::make_unique<BTSequence>();
	barrage->AddChild(std::make_unique<BTSetCharge>(m_boss, true));
	barrage->AddChild(std::make_unique<BTWait>(0.8f));
	barrage->AddChild(std::make_unique<BTSetCharge>(m_boss, false));
	barrage->AddChild(std::make_unique<BTShootFan>(m_boss, 5, DX_PI_F / 3.0f, 300.0f));          // 5発・60度
	barrage->AddChild(std::make_unique<BTWait>(0.3f));
	barrage->AddChild(std::make_unique<BTShootFan>(m_boss, 5, DX_PI_F / 3.0f, 300.0f));
	barrage->AddChild(std::make_unique<BTWait>(0.3f));
	barrage->AddChild(std::make_unique<BTShootFan>(m_boss, 9, DX_PI_F * 2.0f / 3.0f, 320.0f));   // 9発・120度
	barrage->AddChild(std::make_unique<BTWait>(0.5f));
	skills->AddSkill(std::move(barrage));

	// 突撃：1回（溜めが短い）
	auto rush = std::make_unique<BTSequence>();
	rush->AddChild(std::make_unique<BTWait>(0.8f));
	rush->AddChild(std::make_unique<BTRush>(m_boss));
	rush->AddChild(std::make_unique<BTWait>(0.4f));
	skills->AddSkill(std::move(rush));

	auto attack = std::make_unique<BTSequence>();
	attack->AddChild(std::make_unique<BTWait>(0.8f));
	attack->AddChild(std::move(skills));

	auto normal = std::make_unique<BTSelector>();
	normal->AddChild(std::move(escape));
	normal->AddChild(std::move(attack));

	auto tree = std::make_unique<BTSequence>();
	tree->AddChild(std::make_unique<BTIsPhase>(m_boss, 2));
	tree->AddChild(std::move(normal));
	return tree;
}



/**
 * @brief 第3形態のツリー（本気：ワープしたらすぐ反撃。らせん＋輪の弾幕。突撃2連続。待ちがいちばん短い）
 *
 * @param なし
 *
 * @return 第3形態のツリー
 */
std::unique_ptr<BTNode> BossAI::MakePhase3Tree() {
	// 逃げる：ワープ → 分身 → すぐ短いらせん（コンボ）
	auto escape = std::make_unique<BTSequence>();
	escape->AddChild(std::make_unique<BTIsPlayerNear>(m_boss, 300.0f));
	escape->AddChild(std::make_unique<BTWarpSign>(m_boss));
	escape->AddChild(std::make_unique<BTWait>(0.8f));
	escape->AddChild(std::make_unique<BTWarp>(m_boss));
	escape->AddChild(std::make_unique<BTSpawnClones>(m_boss));
	escape->AddChild(std::make_unique<BTWait>(0.2f));
	escape->AddChild(std::make_unique<BTShootSpiral>(m_boss, 0.6f, 0.08f, 3, 240.0f, 2.4f));

	auto skills = std::make_unique<BTRandomSkill>(m_boss, 3);
	skills->AddSkill(MakeSummon());

	// 弾幕：3本のらせんを1.6秒 → 最後に全方向の輪
	auto barrage = std::make_unique<BTSequence>();
	barrage->AddChild(std::make_unique<BTSetCharge>(m_boss, true));
	barrage->AddChild(std::make_unique<BTWait>(0.7f));
	barrage->AddChild(std::make_unique<BTSetCharge>(m_boss, false));
	barrage->AddChild(std::make_unique<BTShootSpiral>(m_boss, 1.6f, 0.08f, 3, 260.0f, 2.4f));
	barrage->AddChild(std::make_unique<BTShoot>(m_boss, 24, 280.0f, 0.0f));
	barrage->AddChild(std::make_unique<BTWait>(0.5f));
	skills->AddSkill(std::move(barrage));

	// 突撃：2回続ける（端まで行ったら、折り返してもう1回）
	auto rush = std::make_unique<BTSequence>();
	rush->AddChild(std::make_unique<BTWait>(0.6f));
	rush->AddChild(std::make_unique<BTRush>(m_boss));
	rush->AddChild(std::make_unique<BTWait>(0.3f));
	rush->AddChild(std::make_unique<BTRush>(m_boss));
	rush->AddChild(std::make_unique<BTWait>(0.5f));
	skills->AddSkill(std::move(rush));

	auto attack = std::make_unique<BTSequence>();
	attack->AddChild(std::make_unique<BTWait>(0.4f));
	attack->AddChild(std::move(skills));

	auto normal = std::make_unique<BTSelector>();
	normal->AddChild(std::move(escape));
	normal->AddChild(std::move(attack));

	auto tree = std::make_unique<BTSequence>();
	tree->AddChild(std::make_unique<BTIsPhase>(m_boss, 3));
	tree->AddChild(std::move(normal));
	return tree;
}



/**
 * @brief 技：召喚（召喚陣を出して、雑魚を呼ぶ。数は BTSummon が形態で変える）
 *
 * @param なし
 *
 * @return 召喚の流れ
 */
std::unique_ptr<BTNode> BossAI::MakeSummon() {
	auto summon = std::make_unique<BTSequence>();
	summon->AddChild(std::make_unique<BTSetSummonCircle>(m_boss, true));
	summon->AddChild(std::make_unique<BTWait>(1.0f));
	summon->AddChild(std::make_unique<BTSummon>(m_boss, 3, 5));   // 第1形態は3体、第2形態からは5体
	summon->AddChild(std::make_unique<BTSetSummonCircle>(m_boss, false));
	summon->AddChild(std::make_unique<BTWait>(0.5f));
	return summon;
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