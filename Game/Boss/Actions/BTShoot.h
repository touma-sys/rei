/**
 * @file   BTShoot.h
 *
 * @brief  ボスの行動：円形弾の発射に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Boss/Core/BTNode.h"

// クラスの宣言 ===========================================================
class Boss;


// クラスの定義 ===========================================================
/**
 * @brief ボスの位置から円形に弾を撃つ行動
 */
class BTShoot : public BTNode
{
public:
	BTShoot(Boss& boss, int count, float speed, float angleOffset);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	int m_count;          // 何発撃つか
	float m_speed;        // 弾の速さ（1秒あたり）
	float m_angleOffset;  // 角度のずらし（隙間の位置を変える）
};