/**
 * @file   Hitstop.cpp
 *
 * @brief  ヒットストップに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/System/Effect/Hitstop.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Hitstop::Hitstop() 
	:m_isStopping{false}
	,m_stopTimer{}
{

}



/**
 * @brief ヒットストップを始める
 *
 * @param[in] duration 止める時間[秒]
 *
 * @return なし
 */
void Hitstop::Start(float duration) {
	m_isStopping = true;
	m_stopTimer = duration;
}



/**
 * @brief 残り時間を減らし、0になったら止めるのを終える
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void Hitstop::Update(float elapsedTime) {
	if (m_isStopping) {
		m_stopTimer -= elapsedTime;
		if (m_stopTimer <= 0.0f) {
			m_isStopping = false;
		}
	}
}



/**
 * @brief 今止まっているかを取得する
 *
 * @param なし
 *
 * @return true：止まっている / false：止まっていない
 */
bool Hitstop::IsStopping() {
	return m_isStopping;
}