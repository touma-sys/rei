/**
 * @file   BTShootSpiral.cpp
 *
 * @brief  回りながら弾を出し続ける（らせん）ノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTShootSpiral.h"
#include "Game/Boss/Boss.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss      撃つボス
 * @param[in]     duration  撃ち続ける時間[秒]
 * @param[in]     interval  何秒ごとに撃つか
 * @param[in]     arms      1回に何方向へ撃つか
 * @param[in]     speed     弾の速さ[1秒あたり]
 * @param[in]     turnSpeed 向きが回る速さ[ラジアン/秒]
 */
BTShootSpiral::BTShootSpiral(Boss& boss, float duration, float interval, int arms, float speed, float turnSpeed)
	: m_boss{ boss }
	, m_duration{ duration }
	, m_interval{ interval }
	, m_arms{ arms }
	, m_speed{ speed }
	, m_turnSpeed{ turnSpeed }
	, m_timer{ 0.0f }
	, m_shotTimer{ 0.0f }
	, m_angle{ 0.0f }
{
}



/**
 * @brief 向きを回しながら、間隔ごとに弾を出す
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Running：撃っている途中 / Success：時間が来て終わった
 */
Execution BTShootSpiral::Run(float elapsedTime) {
	m_timer += elapsedTime;
	m_shotTimer -= elapsedTime;

	// 撃つ時間が来ていたら撃つ（1フレームが長くて2回分たまっていたら、2回撃つ）
	while (m_shotTimer <= 0.0f) {
		Vector2D center = m_boss.GetPosition();
		for (int i = 0; i < m_arms; i++) {
			float angle = m_angle + DX_TWO_PI_F * i / m_arms;   // 腕の数で360度を等分
			m_boss.FireBullet(center, Vector2D{ std::cos(angle) * m_speed, std::sin(angle) * m_speed });
		}
		m_angle += m_turnSpeed * m_interval;   // 次は少し回った向きから
		m_shotTimer += m_interval;
	}

	if (m_timer >= m_duration) {
		m_timer = 0.0f;
		m_shotTimer = 0.0f;
		return Execution::Success;
	}
	return Execution::Running;
}



/**
 * @brief 撃ち始める前に戻す（向きは戻さないので、次は前の続きの向きから回る）
 *
 * @param なし
 *
 * @return なし
 */
void BTShootSpiral::Reset() {
	m_timer = 0.0f;
	m_shotTimer = 0.0f;
}
