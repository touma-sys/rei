/**
 * @file   BTIsPhase.h
 *
 * @brief  「今その形態か」を調べる条件ノードに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "BTNode.h"

// クラスの宣言 ===========================================================
class Boss;

// クラスの定義 ===========================================================
/**
 * @brief 今その形態なら Success、ちがえば Failure（形態ごとのツリーの入口に置く）
 */
class BTIsPhase : public BTNode
{
public:
	BTIsPhase(Boss& boss, int phase);
	Execution Run(float elapsedTime) override;

private:
	Boss& m_boss;
	int   m_phase;   // 調べる形態（1〜3）
};
