/**
 * @file   BTSummon.cpp
 *
 * @brief  ボスの行動：雑魚の召喚に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTSummon.h"
#include "Game/Boss/Boss.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 * @param[in] count 召喚する雑魚の数
 */
BTSummon::BTSummon(Boss& boss, int count)
	: m_boss{ boss }
	, m_count{ count }
{
}



/**
 * @brief ボスの下に雑魚を横一列で召喚する
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success（すぐ終わる）
 */
Execution BTSummon::Run(float elapsedTime) {
	Vector2D center = m_boss.GetPosition();

	// ボスの下に、横一列に並べて呼ぶ
	for (int i = 0; i < m_count; i++) {
		float offsetX = (i - (m_count - 1) / 2.0f) * 80.0f;
		m_boss.SummonMinion(Vector2D{ center.x + offsetX, center.y + 80.0f });
	}
	return Execution::Success;
}