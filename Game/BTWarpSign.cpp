#include "pch.h"
#include "BTWarpSign.h"
#include "Boss.h"      // ← .cpp ではちゃんと読み込む

BTWarpSign::BTWarpSign(Boss& boss)
	: m_boss{boss}
{
}
Execution BTWarpSign::Run(float elapsedTime) {
	int index = GetRand(4);
	m_boss.SetWarpTarget(WARP_POINTS[index]);
	m_boss.ShowSign();
	return Execution::Success;

}