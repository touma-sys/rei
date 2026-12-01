/**
 * @file   BTWarpSign.cpp
 *
 * @brief  ボスの行動：ワープの予兆に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTWarpSign.h"
#include "Game/Boss/Boss.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 */
BTWarpSign::BTWarpSign(Boss& boss)
	: m_boss{ boss }
{
}



/**
 * @brief プレイヤーから遠いワープ先を選んで予兆を出す
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success（すぐ終わる）
 */
Execution BTWarpSign::Run(float elapsedTime) {
	Vector2D player = m_boss.GetPlayerPosition();

	// プレイヤーから遠いワープ先だけを候補にする
	int candidates[WARP_POINT_COUNT];
	int count = 0;
	for (int i = 0; i < WARP_POINT_COUNT; i++) {
		float dx = WARP_POINTS[i].x - player.x;
		float dy = WARP_POINTS[i].y - player.y;
		if (std::sqrt(dx * dx + dy * dy) >= FAR_DISTANCE) {
			candidates[count] = i;
			count++;
		}
	}

	// 候補からランダム（候補がなければ全部からランダム）
	int index;
	if (count > 0) {
		index = candidates[GetRand(count - 1)];
	}
	else {
		index = GetRand(WARP_POINT_COUNT - 1);
	}

	m_boss.SetWarpTarget(WARP_POINTS[index]);
	m_boss.ShowSign();
	return Execution::Success;
}