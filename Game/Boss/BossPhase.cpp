/**
 * @file   BossPhase.cpp
 *
 * @brief  ボスの形態（第1〜第3）と切りかわりの時間に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/24
 */

#include "pch.h"
#include "BossPhase.h"

/**
 * @brief デフォルトコンストラクタ（最初は第1形態、切りかわり中ではない）
 *
 * @param なし
 */
BossPhase::BossPhase()
	: m_phase{ 1 }
	, m_changeTimer{ 0.0f }
	, m_justChanged{ false }
{
}

/**
 * @brief 体力が0になったときに呼ぶ（最後の形態でなければ、切りかわりを始める）
 *
 * @param なし
 *
 * @return なし
 */
void BossPhase::OnHPZero() {
	if (IsLastPhase()) {     // 最後の形態なら、切りかわらない
		return;
	}
	m_changeTimer = CHANGE_TIME;   // 切りかわりを始める
}

/**
 * @brief 更新処理（タイマーを進めて、切りかわりが終わったら次の形態にする）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void BossPhase::Update(float elapsedTime) {
	if (m_changeTimer > 0.0f) {          // 切りかわり中だけ中に入る
		m_changeTimer -= elapsedTime;

		if (m_changeTimer <= 0.0f) {     // 今、切りかわりが終わった
			m_phase++;                   // 次の形態へ
			m_justChanged = true;        // 「今切りかわった」合図を出す
		}
	}
}

/**
 * @brief 今何形態目かを取得する
 *
 * @param なし
 *
 * @return 形態の番号（1〜3）
 */
int BossPhase::GetPhase() const {
	return m_phase;
}

/**
 * @brief 形態が切りかわっている途中かを取得する
 *
 * @param なし
 *
 * @return true：切りかわり中 / false：切りかわり中ではない
 */
bool BossPhase::IsChanging() const {
	return m_changeTimer > 0.0f;
}

/**
 * @brief 最後の形態かを取得する
 *
 * @param なし
 *
 * @return true：最後の形態 / false：まだ次の形態がある
 */
bool BossPhase::IsLastPhase() const {
	return m_phase >= LAST_PHASE;
}

/**
 * @brief 今のフレームで切りかわりが終わったかを取得する（一度受け取ったら合図は消える）
 *
 * @param なし
 *
 * @return true：今切りかわった / false：切りかわっていない
 */
bool BossPhase::IsJustChanged() {
	bool result = m_justChanged;   // ① 今の合図を覚えておく
	m_justChanged = false;         // ② 合図を false に戻す
	return result;                 // ③ 覚えておいた値を返す
}



/**
 * @brief その形態から始める（「この形態から再挑戦」で使う。切りかわりの途中ではない状態にする）
 *
 * @param[in] phase 始める形態（1〜LAST_PHASE）
 *
 * @return なし
 */
void BossPhase::StartFrom(int phase) {
	if (phase < 1) {
		phase = 1;
	}
	if (phase > LAST_PHASE) {
		phase = LAST_PHASE;
	}
	m_phase = phase;
	m_changeTimer = 0.0f;
	m_justChanged = false;
}



/**
 * @brief 切りかわりの進み具合を取得する（演出に使う）
 *
 * @param なし
 *
 * @return 0.0（始まった瞬間）→ 1.0（終わり）。切りかわり中でなければ 0.0
 */
float BossPhase::GetChangeProgress() const {
	if (m_changeTimer <= 0.0f) {
		return 0.0f;
	}
	return 1.0f - m_changeTimer / CHANGE_TIME;   // 残り時間が減るほど 1.0 に近づく
}
