/**
 * @file   BossFlinching.cpp
 *
 * @brief  ボスの怯み（怯みの時間と、怯みが効かない時間）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "BossFlinching.h"


/**
 * @brief デフォルトコンストラクタ（最初は怯んでいないし、怯みも効く状態）
 *
 * @param なし
 */
BossFlinching::BossFlinching()
:m_immuneTimer{}
,m_staggerTimer{}
{

}

/**
 * @brief 怯ませる（怯んでいる最中や、怯みが効かない時間中は何もしない）
 *
 * @param なし
 *
 * @return なし
 */
void BossFlinching::Start() {
// 怯んでいる最中、または怯みが効かない時間中なら、何もしないで終わる
	if (m_staggerTimer > 0.0f || m_immuneTimer > 0.0f) {
		return;
	}

	// ここまで来たら怯ませる
	m_staggerTimer = STAGGER_TIME;
}

/**
 * @brief タイマーを進める（怯みが終わった瞬間に、怯みが効かない時間を始める）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void BossFlinching::Update(float elapsedTime){
	// 怯みのタイマー
	if (m_staggerTimer > 0.0f) {          // ← 怯んでいる間だけ中に入る
		m_staggerTimer -= elapsedTime;    // 残り時間を減らす

		if (m_staggerTimer <= 0.0f) {                 // ← ここで「今0以下になった」を調べる
			m_immuneTimer = IMMUNE_TIME;  // 怯みが効かない時間をスタート
		}
	}

	// 怯みが効かないタイマー
	// （ここはあとで考える）
	if (m_immuneTimer > 0.0f) {
		m_immuneTimer -= elapsedTime;
	}
}


/**
 * @brief 今怯んでいるかを取得する
 *
 * @param なし
 *
 * @return true：怯み中 / false：怯んでいない
 */
bool BossFlinching::IsStaggering()const {
	return m_staggerTimer > 0.0f;
}