/**
 * @file   BTShoot.cpp
 *
 * @brief  ボスの行動：円形弾の発射に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTShoot.h"
#include "Game/Boss/Boss.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 * @param[in] count 1回に撃つ弾の数
 * @param[in] speed 弾の速さ[1秒あたり]
 * @param[in] angleOffset 角度のずらし[ラジアン]
 */
BTShoot::BTShoot(Boss& boss, int count, float speed, float angleOffset)
	: m_boss{ boss }
	, m_count{ count }
	, m_speed{ speed }
	, m_angleOffset{ angleOffset }
{
}



/**
 * @brief ボスの位置から円形に弾を撃つ
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success（すぐ終わる）
 */
Execution BTShoot::Run(float elapsedTime) {
	Vector2D center = m_boss.GetPosition();

	// 360度を等分して、全方向に撃つ
	for (int i = 0; i < m_count; i++) {
		float angle = DX_TWO_PI_F * i / m_count + m_angleOffset;
		Vector2D velocity{ std::cos(angle) * m_speed, std::sin(angle) * m_speed };
		m_boss.FireBullet(center, velocity);
	}
	return Execution::Success;
}