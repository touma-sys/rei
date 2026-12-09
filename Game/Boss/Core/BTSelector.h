/**
 * @file   BTSelector.h
 *
 * @brief  ビヘイビアツリーのセレクター（子を上から試す）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "BTNode.h"
#include <vector>
#include <memory>

// 子を上から試す（どれか成功したら成功、全部失敗したら失敗）

// クラスの定義 ===========================================================
/**
 * @brief 子ノードを上から試す（どれか成功で成功、全部失敗で失敗）
 */
class BTSelector : public BTNode
{
public:
	BTSelector();
	Execution Run(float elapsedTime) override;
	void AddChild(std::unique_ptr<BTNode> child);
	void Reset() override;   // 最初に戻す（子どもも全部）
private:
	int m_currentIndex;                               // 今、何番目の子を試しているか
	std::vector<std::unique_ptr<BTNode>> m_children;  // 子たち
};