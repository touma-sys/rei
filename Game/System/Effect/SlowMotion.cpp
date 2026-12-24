/**
 * @file   SlowMotion.cpp
 *
 * @brief  スロー演出に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/System/Effect/SlowMotion.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
SlowMotion::SlowMotion()
	: m_timer{ 0.0f }
	, m_scale{ 1.0f }
{
}



/**
 * @brief スローを始める
 *
 * @param[in] duration スローにする時間[秒]
 * @param[in] scale    スロー中の時間の速さ（0.3 なら 0.3倍）
 *
 * @return なし
 */
void SlowMotion::Start(float duration, float scale) {
	m_timer = duration;
	m_scale = scale;
}



/**
 * @brief 残り時間を減らす（スローの影響を受けないように、本当の時間で減らす）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void SlowMotion::Update(float elapsedTime) {
	if (m_timer > 0.0f) {
		m_timer -= elapsedTime;
	}
}



/**
 * @brief 今の時間の速さを取得する
 *
 * @param なし
 *
 * @return スロー中は m_scale、スローでないときは 1.0
 */
float SlowMotion::GetScale() {
	if (m_timer > 0.0f) {
		return m_scale;
	}
	return 1.0f;
}
