/**
 * @file   BTReactiveSelector.h
 *
 * @brief  毎フレーム上から調べ直すセレクター（上の子が割り込める）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include "Game/Boss/Core/BTNode.h"
#include <vector>
#include <memory>

// 毎フレーム、一番上の子から調べ直すセレクター（上の子が割り込める）
class BTReactiveSelector : public BTNode
{
public:
	BTReactiveSelector();
	Execution Run(float elapsedTime) override;
	void AddChild(std::unique_ptr<BTNode> child);   // 子を追加する
	void Reset() override;   // 最初に戻す（子どもも全部）
private:
	std::vector<std::unique_ptr<BTNode>> m_children;  // 子たち
	int m_runningIndex;   // 前のフレームで動いていた子の番号（いなければ -1）  ← 追加

};