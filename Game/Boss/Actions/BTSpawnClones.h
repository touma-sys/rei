/**
 * @file   BTSpawnClones.h
 *
 * @brief  分身（偽物）を出すノードに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Boss/Core/BTNode.h"

// クラスの宣言 ===========================================================
class Boss;

// クラスの定義 ===========================================================
/**
 * @brief 分身（偽物）を出すノード（第2形態からだけ出す。すぐ Success）
 */
class BTSpawnClones : public BTNode
{
public:
	BTSpawnClones(Boss& boss);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;   // 偽物を出すボス
};
