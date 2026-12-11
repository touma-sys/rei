/**
 * @file   BTUltimate.cpp
 *
 * @brief  大技（全画面攻撃＋安全地帯）のノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTUltimate.h"
#include "Game/Boss/Boss.h"



// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in] boss 大技を使うボス
 */
BTUltimate::BTUltimate(Boss& boss)
	: m_boss{ boss }
	, m_step{ STEP_NONE }
	, m_timer{ 0.0f }
	, m_isUsed{ false }
{
}



/**
 * @brief 大技を進める（使える条件を満たしたら始めて、溜め → 全画面攻撃 → 疲れる の順に進む）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Failure：使わない（次の子へ） / Running：大技の途中 / Success：大技が終わった
 */
Execution BTUltimate::Run(float elapsedTime) {
	// まだ始まっていない：使える条件を満たしたら始める
	if (m_step == STEP_NONE) {
		if (m_isUsed || !m_boss.CanUseUltimate()) {
			return Execution::Failure;   // 使わない → 次の子（怯み・通常の流れ）へ
		}
		m_isUsed = true;                 // 1回だけ
		m_step = STEP_CHARGE;
		m_timer = Boss::ULT_CHARGE_TIME;
		m_boss.SetUltimateState(Boss::ULT_CHARGE);
	}

	// 今の段階の時間を進める
	m_timer -= elapsedTime;
	if (m_timer > 0.0f) {
		return Execution::Running;
	}

	// 時間が来たら、次の段階へ
	switch (m_step) {
	case STEP_CHARGE:   // 溜め終わり → 全画面攻撃
		m_step = STEP_FLASH;
		m_timer = Boss::ULT_FLASH_TIME;
		m_boss.SetUltimateState(Boss::ULT_FLASH);
		m_boss.FireUltimate();           // ここでダメージ判定（GameScene が受け取る）
		return Execution::Running;

	case STEP_FLASH:    // 攻撃終わり → 疲れて止まる（攻撃のチャンス）
		m_step = STEP_TIRED;
		m_timer = Boss::ULT_TIRED_TIME;
		m_boss.SetUltimateState(Boss::ULT_TIRED);
		return Execution::Running;

	default:            // 疲れ終わり → 大技おしまい
		m_step = STEP_NONE;
		m_boss.SetUltimateState(Boss::ULT_NONE);
		return Execution::Success;
	}
}



/**
 * @brief 途中で止められたら、最初に戻す（もう使ったことは覚えたまま）
 *
 * @param なし
 *
 * @return なし
 */
void BTUltimate::Reset() {
	if (m_step != STEP_NONE) {
		m_step = STEP_NONE;
		m_boss.SetUltimateState(Boss::ULT_NONE);
	}
}
