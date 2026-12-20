/**
 * @file   BTRandomSkill.cpp
 *
 * @brief  ビヘイビアツリーの技選択ノード（マルコフ連鎖で技を選んで実行）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTRandomSkill.h"
#include "Game/Boss/Boss.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 * @param[in]     phase どの形態の確率表を使うか（1〜3）
 */
BTRandomSkill::BTRandomSkill(Boss& boss, int phase)
	: m_boss{ boss }
	, m_currentSkill{ -1 }
	, m_previousSkill{ -1 }
	, m_isRunning{ false }
	, m_phase{ phase }
{
}



/**
 * @brief 技（のシーケンス）を追加する
 *
 * @param[in] skill 追加する技
 *
 * @return なし
 */
void BTRandomSkill::AddSkill(std::unique_ptr<BTNode> skill) {
	m_skills.push_back(std::move(skill));
}



/**
 * @brief 技の途中でなければマルコフ連鎖で次の技を選び、その技を実行する
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return 選んだ技の実行結果
 */
Execution BTRandomSkill::Run(float elapsedTime) {
	if (m_skills.empty()) {
		return Execution::Failure;
	}

	// 技の途中でなければ、マルコフ連鎖で次の技を選ぶ
	if (!m_isRunning) {
		m_previousSkill = m_currentSkill;
		m_currentSkill = m_skillSelector.SelectNext(m_previousSkill, m_boss.HasMinion(), m_phase);
		m_isRunning = true;
	}

	Execution result = m_skills[m_currentSkill]->Run(elapsedTime);
	if (result != Execution::Running) {
		m_isRunning = false;   // 技が終わった
	}
	return result;
}

/**
 * @brief 最初に戻す（次の Run() で技を選び直す。技も全部最初に戻す）
 *
 * @param なし
 *
 * @return なし
 */
void BTRandomSkill::Reset() {
	m_isRunning = false;   // 技の途中じゃなくする → 次の Run() で技を選び直す

	for (int i = 0; i < (int)m_skills.size(); i++) {
		m_skills[i]->Reset();
	}
}