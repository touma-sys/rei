/**
 * @file   BTSpawnClones.cpp
 *
 * @brief  分身（偽物）を出すノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTSpawnClones.h"
#include "Game/Boss/Boss.h"



// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in] boss 偽物を出すボス
 */
BTSpawnClones::BTSpawnClones(Boss& boss)
	: m_boss{ boss }
{
}



/**
 * @brief 分身（偽物）を出す（第2形態からだけ。第1形態では何もしない）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success（すぐ終わる）
 */
Execution BTSpawnClones::Run(float elapsedTime) {
	m_boss.SpawnClones();   // 第2形態かどうかは Boss が調べる
	return Execution::Success;
}
