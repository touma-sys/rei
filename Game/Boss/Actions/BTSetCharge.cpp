/**
 * @file   BTSetCharge.cpp
 *
 * @brief  ボスの行動：弾幕の予兆（ため）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTSetCharge.h"
#include "Game/Boss/Boss.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 * @param[in] isCharging true：光らせる / false：やめる
 */
BTSetCharge::BTSetCharge(Boss& boss, bool isCharging)
	: m_boss{ boss }
	, m_isCharging{ isCharging }
{
}



/**
 * @brief ボスの弾幕の予兆（光る）を切りかえる
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success（すぐ終わる）
 */
Execution BTSetCharge::Run(float elapsedTime) {
	m_boss.SetCharging(m_isCharging);
	return Execution::Success;
}