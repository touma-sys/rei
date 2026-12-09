/**
 * @file   BTSequence.h
 *
 * @brief  ビヘイビアツリーのシーケンス（子を順番に実行）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"BTNode.h"
#include <vector>
#include <memory>

// クラスの定義 ===========================================================
/**
 * @brief 子ノードを順番に実行する（全部成功で成功、1つでも失敗で失敗）
 */
class BTSequence:public BTNode
{
public:
	BTSequence();
	Execution  Run(float elapsedTime) override;
	void AddChild(std::unique_ptr<BTNode> child);
	int GetCurrentIndex()const;
	void Reset() override;   // 最初に戻す（子どもも全部）
private:
	int m_currentIndex;   // 今、何番目の子か
std::vector<std::unique_ptr<BTNode>> m_children;   // 子たち
};


