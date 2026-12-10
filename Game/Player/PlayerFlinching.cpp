/**
 * @file   PlayerFlinching.cpp
 *
 * @brief  プレイヤーの怯み（ノックバック）に関するソースファイル
 *
 * @date   2026/12/10
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "PlayerFlinching.h"



/**
 * @brief デフォルトコンストラクタ（最初は怯んでいない）
 *
 * @param なし
 */
PlayerFlinching::PlayerFlinching()
	: m_timer{ 0.0f }
	, m_dir{ 0.0f }
{
}



/**
 * @brief 怯ませる（向いている方向の反対に下がる）
 *
 * @param[in] facing 今向いている方向（右なら1、左なら-1）
 *
 * @return なし
 */
void PlayerFlinching::Start(float facing) {
	m_timer = FLINCH_TIME;
	m_dir = -facing;   // 右を向いていたら左へ、左を向いていたら右へ
}



/**
 * @brief タイマーを進める（毎フレーム呼ぶ）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void PlayerFlinching::Update(float elapsedTime) {
	if (m_timer > 0.0f) {
		m_timer -= elapsedTime;
	}
}



/**
 * @brief 怯み中かを取得する
 *
 * @param なし
 *
 * @return true：怯み中 / false：怯んでいない
 */
bool PlayerFlinching::IsFlinching() const {
	return m_timer > 0.0f;
}



/**
 * @brief 今下がる速さを取得する（最初が一番強く、だんだん弱くなる）
 *
 * @param なし
 *
 * @return 下がる速さ[1秒あたり]（右へ下がるならプラス、左へ下がるならマイナス）
 */
float PlayerFlinching::GetKnockbackSpeed() const {
	float power = m_timer / FLINCH_TIME;   // 1.0 → 0.0（残り時間の割合）
	if (power < 0.0f) {
		power = 0.0f;
	}
	return m_dir * KNOCKBACK_SPEED * power;
}
