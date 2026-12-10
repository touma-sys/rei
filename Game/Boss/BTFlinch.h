/**
 * @file   BTFlinch.h
 *
 * @brief  怯み中のボスを止めておくノードに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include "Core/BTNode.h"

class Boss;   // Boss というクラスがあることだけ伝える（Boss.h は .cpp で読み込む）

// ボスが怯み中なら Running、怯んでいなければ Failure を返すノード
class BTFlinch : public BTNode
{
public:
	BTFlinch(Boss& boss);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;   // 怯んでいるかを聞く相手
};
