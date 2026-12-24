/**
 * @file   BTPhaseChange.h
 *
 * @brief  形態の切りかわり中のボスを止めておくノードに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/24
 */

#pragma once
#include "Game/Boss/Core/BTNode.h"
#include"Game/Boss/Boss.h"

// ボスが形態の切りかわり中なら Running、そうでなければ Failure を返すノード
class BTPhaseChange : public BTNode
{
public:
	BTPhaseChange(Boss& boss);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;   // 切りかわり中かを聞く相手
};