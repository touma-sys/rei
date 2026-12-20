/**
 * @file   BTShootFan.cpp
 *
 * @brief  プレイヤーに向けて扇形に弾を撃つノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTShootFan.h"
#include "Game/Boss/Boss.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss        撃つボス
 * @param[in]     count       何発撃つか
 * @param[in]     spreadAngle 扇の広さ[ラジアン]（端から端まで）
 * @param[in]     speed       弾の速さ[1秒あたり]
 */
BTShootFan::BTShootFan(Boss& boss, int count, float spreadAngle, float speed)
	: m_boss{ boss }
	, m_count{ count }
	, m_spreadAngle{ spreadAngle }
	, m_speed{ speed }
{
}



/**
 * @brief プレイヤーのいる向きを真ん中にして、扇形に撃つ
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]（使わない）
 *
 * @return Success（1回撃ったら終わり）
 */
Execution BTShootFan::Run(float elapsedTime) {
	Vector2D center = m_boss.GetPosition();
	Vector2D player = m_boss.GetPlayerPosition();
	float baseAngle = std::atan2(player.y - center.y, player.x - center.x);   // プレイヤーのいる向き

	for (int i = 0; i < m_count; i++) {
		// t：-0.5（扇の左端）〜 +0.5（右端）。1発だけなら真ん中
		float t = (m_count <= 1) ? 0.0f : (float)i / (m_count - 1) - 0.5f;
		float angle = baseAngle + m_spreadAngle * t;
		m_boss.FireBullet(center, Vector2D{ std::cos(angle) * m_speed, std::sin(angle) * m_speed });
	}
	return Execution::Success;
}
