#include "pch.h"
#include "BTPhaseChange.h"
BTPhaseChange::BTPhaseChange(Boss& boss)
    :m_boss{boss}
{

}
Execution BTPhaseChange::Run(float elapsedTime) {
	if (m_boss.IsChangingPhase()) {                  // ボスが形態の切りかわり中なら
		return Execution::Running;     // 止めておく
	}
	return Execution::Failure;         // 切りかわり中じゃない → 次の子へ
}