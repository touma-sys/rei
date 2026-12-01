/**
 * @file   BTIsPlayerNear.cpp
 *
 * @brief  ビヘイビアツリーの条件ノード（プレイヤーが近いか）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTIsPlayerNear.h"
#include "Game/Boss/Boss.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 * @param[in] distance これより近ければ「近い」とする距離
 */
BTIsPlayerNear::BTIsPlayerNear(Boss& boss, float distance)
	: m_boss{ boss }
	, m_distance{ distance }
{
}



/**
 * @brief プレイヤーが近いかを調べる
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success：近い / Failure：遠い
 */
Execution BTIsPlayerNear::Run(float elapsedTime) {
	Vector2D boss = m_boss.GetPosition();
	Vector2D player = m_boss.GetPlayerPosition();
	float dx = player.x - boss.x;
	float dy = player.y - boss.y;
	float length = std::sqrt(dx * dx + dy * dy);

	if (length < m_distance) {
		return Execution::Success;   // 近い
	}
	return Execution::Failure;       // 遠い
}