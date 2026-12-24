/**
 * @file   BTPhaseChange.cpp
 *
 * @brief  形態の切りかわり中のボスを止めておくノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/24
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTPhaseChange.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in] boss 切りかわり中かを聞く相手
 */
BTPhaseChange::BTPhaseChange(Boss& boss)
	: m_boss{ boss }
{
}



/**
 * @brief ボスが形態の切りかわり中なら、ここで止めておく（ほかの行動をさせない）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]（使わない）
 *
 * @return Running：切りかわり中（止めておく） / Failure：切りかわり中ではない（次の子へ）
 */
Execution BTPhaseChange::Run(float elapsedTime) {
	if (m_boss.IsChangingPhase()) {                  // ボスが形態の切りかわり中なら
		return Execution::Running;     // 止めておく
	}
	return Execution::Failure;         // 切りかわり中じゃない → 次の子へ
}