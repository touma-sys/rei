/**
 * @file   BTIsPhase.cpp
 *
 * @brief  「今その形態か」を調べる条件ノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTIsPhase.h"
#include "Game/Boss/Boss.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss  調べるボス
 * @param[in]     phase 調べる形態（1〜3）
 */
BTIsPhase::BTIsPhase(Boss& boss, int phase)
	: m_boss{ boss }
	, m_phase{ phase }
{
}



/**
 * @brief 今その形態かを調べる
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]（使わない）
 *
 * @return Success：その形態 / Failure：ちがう形態
 */
Execution BTIsPhase::Run(float elapsedTime) {
	if (m_boss.GetPhase() == m_phase) {
		return Execution::Success;
	}
	return Execution::Failure;
}
