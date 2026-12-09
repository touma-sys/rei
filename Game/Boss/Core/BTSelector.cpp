/**
 * @file   BTSelector.cpp
 *
 * @brief  ビヘイビアツリーのセレクター（子を上から試す）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTSelector.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
BTSelector::BTSelector()
	: m_currentIndex{ 0 }
{
}



/**
 * @brief 子ノードを追加する
 *
 * @param[in] child 追加する子ノード
 *
 * @return なし
 */
void BTSelector::AddChild(std::unique_ptr<BTNode> child) {
	m_children.push_back(std::move(child));
}



/**
 * @brief 子ノードを上から試す
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success：どれかが成功 / Running：実行中 / Failure：全部失敗
 */
Execution BTSelector::Run(float elapsedTime) {
	if (m_children.empty()) {
		return Execution::Failure;
	}

	Execution result = m_children[m_currentIndex]->Run(elapsedTime);

	if (result == Execution::Running) {   // 実行中 → 続ける
		return Execution::Running;
	}
	if (result == Execution::Success) {   // 成功 → セレクター全体も成功
		m_currentIndex = 0;
		return Execution::Success;
	}

	// 失敗 → 次の子を試す
	m_currentIndex++;
	if (m_currentIndex >= (int)m_children.size()) {   // 全部失敗
		m_currentIndex = 0;
		return Execution::Failure;
	}
	return Execution::Running;
}



/**
 * @brief 最初に戻す（子どもも全部）
 *
 * @param なし
 *
 * @return なし
 */
void BTSelector::Reset() {
	m_currentIndex = 0;   // 1番目の子に戻す

	// 子ども全員を最初に戻す
	for (int i = 0; i < (int)m_children.size(); i++) {
		m_children[i]->Reset();
	}
}
