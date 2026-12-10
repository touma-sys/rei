/**
 * @file   BTWait.cpp
 *
 * @brief  ビヘイビアツリーの待機ノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTWait.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in] waitTime 待つ秒数
 */
BTWait::BTWait(float waitTime)
	: m_waitTime{ waitTime }
	, m_remainingTime{ waitTime }
{
}



/**
 * @brief 指定した秒数待つ
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success：待ち終わった / Running：待っている途中
 */
Execution BTWait::Run(float elapsedTime) {
	m_remainingTime -= elapsedTime;
	if (m_remainingTime <= 0.0f) {
		m_remainingTime = m_waitTime;
		return Execution::Success;
	}
	return Execution::Running;
}

/**
 * @brief 最初に戻す（残り時間を、設定の待ち時間に戻す）
 *
 * @param なし
 *
 * @return なし
 */
void BTWait::Reset() {
	m_remainingTime = m_waitTime;   // 残り時間を、最初の待ち時間（設定）に戻す
}