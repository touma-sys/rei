/**
 * @file   BTWaitByPhase.h
 *
 * @brief  形態によって待ち時間が変わるノードに関するヘッダファイル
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
 * @brief 決まった時間だけ待つノード（最後の形態だけ、待ち時間が短くなる）
 */
class BTWaitByPhase : public BTNode
{
public:
	BTWaitByPhase(Boss& boss, float waitTime, float lastPhaseWaitTime);
	Execution Run(float elapsedTime) override;
	void Reset() override;   // 最初に戻す
private:
	Boss& m_boss;                // 形態を聞く相手
	float m_waitTime;            // ふだんの待ち時間[秒]
	float m_lastPhaseWaitTime;   // 最後の形態の待ち時間[秒]
	float m_remainingTime;       // 残り時間[秒]
	bool  m_isWaiting;           // 待っている途中か
};
