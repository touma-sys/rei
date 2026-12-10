/**
 * @file   BTFlinch.cpp
 *
 * @brief  怯み中のボスを止めておくノードに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "BTFlinch.h"
#include "Boss.h"

/**
 * @brief コンストラクタ
 *
 * @param[in] boss 怯んでいるかを聞く相手のボス
 */
BTFlinch::BTFlinch(Boss& boss)
	: m_boss{ boss }   // 受け取ったボスを覚えておく
{
}

/**
 * @brief ボスが怯み中なら、ここで止めておく
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Running：怯み中（止めておく） / Failure：怯んでいない（次の子へ）
 */
Execution BTFlinch::Run(float elapsedTime) {
	if (m_boss.IsFlinching()) {       // ボスが怯み中なら
		return Execution::Running;    // 止まっておく
	}
	return Execution::Failure;        // 怯んでいない → 次の子へ
}
