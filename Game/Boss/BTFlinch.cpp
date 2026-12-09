#include "pch.h"
#include "BTFlinch.h"
#include "Boss.h"

BTFlinch::BTFlinch(Boss& boss)
	: m_boss{ boss }   // 受け取ったボスを覚えておく
{
}

Execution BTFlinch::Run(float elapsedTime) {
	if (m_boss.IsFlinching()) {       // ボスが怯み中なら
		return Execution::Running;    // 止まっておく
	}
	return Execution::Failure;        // 怯んでいない → 次の子へ
}
