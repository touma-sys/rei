/**
 * @file   BTIsPlayerNear.h
 *
 * @brief  ビヘイビアツリーの条件ノード（プレイヤーが近いか）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "BTNode.h"

// クラスの宣言 ===========================================================
class Boss;

// プレイヤーが近ければ Success、遠ければ Failure

// クラスの定義 ===========================================================
/**
 * @brief プレイヤーが近いかを調べる条件ノード
 */
class BTIsPlayerNear : public BTNode
{
public:
	BTIsPlayerNear(Boss& boss, float distance);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	float m_distance;   // これより近ければ「近い」
};