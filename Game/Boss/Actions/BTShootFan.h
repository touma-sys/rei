/**
 * @file   BTShootFan.h
 *
 * @brief  プレイヤーに向けて扇形に弾を撃つノードに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Boss/Core/BTNode.h"

// クラスの宣言 ===========================================================
class Boss;

// クラスの定義 ===========================================================
/**
 * @brief プレイヤーのいる向きを真ん中にして、扇形に弾を撃つ（すぐ Success）
 */
class BTShootFan : public BTNode
{
public:
	BTShootFan(Boss& boss, int count, float spreadAngle, float speed);
	Execution Run(float elapsedTime) override;

private:
	Boss& m_boss;
	int   m_count;         // 何発撃つか
	float m_spreadAngle;   // 扇の広さ[ラジアン]（端から端まで）
	float m_speed;         // 弾の速さ[1秒あたり]
};
