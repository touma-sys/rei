/**
 * @file   BTSetCharge.h
 *
 * @brief  ボスの行動：弾幕の予兆（ため）に関するヘッダファイル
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
 * @brief 弾幕の予兆（青く光る）を切りかえる行動
 */
class BTSetCharge : public BTNode
{
public:
	BTSetCharge(Boss& boss, bool isCharging);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	bool m_isCharging;   // true：光らせる / false：やめる
};