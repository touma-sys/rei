/**
 * @file   SpecialOfuda.cpp
 *
 * @brief  必殺技用のお札（Ofudaを継承）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "SpecialOfuda.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
SpecialOfuda::SpecialOfuda()
	: m_isHoming{ false }
	, m_lifeTimer{ 0.0f }
{
}



/**
 * @brief 与えるダメージを取得する
 *
 * @param なし
 *
 * @return ダメージ
 */
int SpecialOfuda::GetDamage() {
	return DAMAGE;
}



/**
 * @brief お札を出す（まだ飛ばない。プレイヤーのまわりを回る）
 *
 * @param なし
 *
 * @return なし
 */
void SpecialOfuda::Appear() {
	m_isActive = true;
	m_isHoming = false;
}



/**
 * @brief まわりを回っているときの位置と向きを決める（SpecialAttack が毎フレーム呼ぶ）
 *
 * @param[in] position      位置
 * @param[in] moveDirection 動いている向き（絵を回すのに使う）
 *
 * @return なし
 */
void SpecialOfuda::SetOrbit(Vector2D position, Vector2D moveDirection) {
	m_position = position;
	m_velocity = moveDirection;
}



/**
 * @brief 敵を追いかけて飛び始める
 *
 * @param[in] direction 最初に飛ぶ向き（長さ1）
 *
 * @return なし
 */
void SpecialOfuda::Launch(Vector2D direction) {
	m_velocity.x = direction.x * HOMING_SPEED;
	m_velocity.y = direction.y * HOMING_SPEED;
	m_isHoming = true;
	m_lifeTimer = 0.0f;
}



/**
 * @brief 敵を完全に追いかけて飛ぶ（毎フレーム、敵の方へまっすぐ向きを変えるので外れない）
 *
 * @param[in] timeScale      前のフレームからの経過時間[秒]
 * @param[in] targetPosition 追いかける位置
 * @param[in] hasTarget      追いかける敵がいるか（いなければ、まっすぐ飛ぶ）
 *
 * @return なし
 */
void SpecialOfuda::UpdateHoming(float timeScale, Vector2D targetPosition, bool hasTarget) {
	if (!m_isActive || !m_isHoming) {
		return;
	}

	m_lifeTimer += timeScale;

	// 敵の方へ向きを変える（敵の位置 − 今の位置 を長さ1にして、速さをかける）
	if (hasTarget) {
		float dx = targetPosition.x - m_position.x;
		float dy = targetPosition.y - m_position.y;
		float length = std::sqrt(dx * dx + dy * dy);
		if (length > 1.0f) {
			m_velocity.x = dx / length * HOMING_SPEED;
			m_velocity.y = dy / length * HOMING_SPEED;
		}
	}

	// 動かす
	m_position.x += m_velocity.x * timeScale;
	m_position.y += m_velocity.y * timeScale;

	// 時間切れ・画面の外に大きく出たら消える
	constexpr float MARGIN = 100.0f;
	if (m_lifeTimer >= LIFE_TIME ||
		m_position.x < -MARGIN || m_position.x > Screen::WIDTH + MARGIN ||
		m_position.y < -MARGIN || m_position.y > Screen::HEIGHT + MARGIN) {
		m_isActive = false;
	}
}



/**
 * @brief 飛んでいる途中かを取得する（まわりを回っている間は当たり判定をしない）
 *
 * @param なし
 *
 * @return true：飛んでいる / false：回っている・出ていない
 */
bool SpecialOfuda::IsHoming() {
	return m_isActive && m_isHoming;
}



/**
 * @brief 描画処理（進む向きに回して描き、まわりを光らせる）
 *
 * @param なし
 *
 * @return なし
 */
void SpecialOfuda::Render() {
	if (!m_isActive) {
		return;
	}

	int drawX = (int)m_position.x;
	int drawY = (int)m_position.y;

	// まわりの光（加算合成で明るく）
	SetDrawBlendMode(DX_BLENDMODE_ADD, 140);
	DrawCircle(drawX, drawY, 18, GetColor(255, 120, 255), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// お札本体：進んでいる向きに回す（元の絵は縦向きなので、90度足す）
	float angle = std::atan2(m_velocity.y, m_velocity.x) + DX_PI_F / 2.0f;
	int handle = ImageManager::GetInstance().Get(L"ofuda_spe");
	DrawRotaGraph(drawX, drawY, 1.0, angle, handle, TRUE);
}
