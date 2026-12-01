/**
 * @file   BTSetSummonCircle.cpp
 *
 * @brief  ボスの行動：召喚陣の表示に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTSetSummonCircle.h"
#include "Game/Boss/Boss.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 * @param[in] isShow true：表示する / false：消す
 */
BTSetSummonCircle::BTSetSummonCircle(Boss& boss, bool isShow)
	: m_boss{ boss }
	, m_isShow{ isShow }
{
}



/**
 * @brief ボスの召喚陣の表示を切りかえる
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success（すぐ終わる）
 */
Execution BTSetSummonCircle::Run(float elapsedTime) {
	m_boss.SetSummonCircle(m_isShow);
	return Execution::Success;
}