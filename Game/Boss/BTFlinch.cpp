#include "pch.h"
#include "BTFlinch.h"
BTFlinch::BTFlinch(Boss& boss)
	: m_boss{ boss }   // 受け取ったボスを覚えておく
{
}
Execution BTFlinch::Run(float elapsedTime) {
	if (m_boss.IsFlinching()) {      // ボスが怯み中なら
		return Execution::Running;
	}
	return Execution::Failure;        // 怯んでいない
}