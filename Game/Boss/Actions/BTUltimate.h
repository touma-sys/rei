/**
 * @file   BTUltimate.h
 *
 * @brief  大技（全画面攻撃＋安全地帯）のノードに関するヘッダファイル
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
 * @brief 大技のノード（溜め → 全画面攻撃 → 疲れて止まる。戦いの中で1回だけ）
 */
class BTUltimate : public BTNode
{
public:
	BTUltimate(Boss& boss);
	Execution Run(float elapsedTime) override;
	void Reset() override;   // 途中で止められたら、最初に戻す（もう使ったことは覚えたまま）
private:
	static constexpr int STEP_NONE   = 0;   // 使っていない
	static constexpr int STEP_CHARGE = 1;   // 溜め
	static constexpr int STEP_FLASH  = 2;   // 全画面攻撃
	static constexpr int STEP_TIRED  = 3;   // 疲れて止まる

	Boss& m_boss;     // 大技を使うボス
	int   m_step;     // 今どの段階か
	float m_timer;    // 今の段階の残り時間[秒]
	bool  m_isUsed;   // もう使ったか（1回だけ）
};
