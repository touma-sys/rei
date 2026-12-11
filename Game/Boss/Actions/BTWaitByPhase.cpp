/**
 * @file   BTWaitByPhase.cpp
 *
 * @brief  形態によって待ち時間が変わるノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTWaitByPhase.h"
#include "Game/Boss/Boss.h"



// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in] boss              形態を聞く相手のボス
 * @param[in] waitTime          ふだんの待ち時間[秒]
 * @param[in] lastPhaseWaitTime 最後の形態の待ち時間[秒]
 */
BTWaitByPhase::BTWaitByPhase(Boss& boss, float waitTime, float lastPhaseWaitTime)
	: m_boss{ boss }
	, m_waitTime{ waitTime }
	, m_lastPhaseWaitTime{ lastPhaseWaitTime }
	, m_remainingTime{ 0.0f }
	, m_isWaiting{ false }
{
}



/**
 * @brief 待つ（待ち始めるときに、今の形態で待ち時間を決める）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Running：待っている途中 / Success：待ち終わった
 */
Execution BTWaitByPhase::Run(float elapsedTime) {
	// 待ち始め：最後の形態なら短く待つ
	if (!m_isWaiting) {
		m_remainingTime = (m_boss.GetPhase() >= BossPhase::LAST_PHASE) ? m_lastPhaseWaitTime : m_waitTime;
		m_isWaiting = true;
	}

	m_remainingTime -= elapsedTime;
	if (m_remainingTime <= 0.0f) {
		m_isWaiting = false;   // 次に呼ばれたら、また待ち時間を決め直す
		return Execution::Success;
	}
	return Execution::Running;
}



/**
 * @brief 最初に戻す（次に呼ばれたら、待ち始めからやり直す）
 *
 * @param なし
 *
 * @return なし
 */
void BTWaitByPhase::Reset() {
	m_isWaiting = false;
}
