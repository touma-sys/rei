/**
 * @file   BTSequence.cpp
 *
 * @brief  ビヘイビアツリーのシーケンス（子を順番に実行）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTSequence.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
BTSequence::BTSequence()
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
void BTSequence::AddChild(std::unique_ptr<BTNode> child)
{
	m_children.push_back(std::move(child));
}



/**
 * @brief 子ノードを順番に実行する
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success：全部成功 / Running：実行中 / Failure：どれかが失敗
 */
Execution  BTSequence::Run(float elapsedTime) {
	Execution result = m_children[m_currentIndex]->Run(elapsedTime);
	if (result == Execution::Running) {
		return Execution::Running;
	}
	if (result == Execution::Failure) {
		m_currentIndex = 0;
		return Execution::Failure;
	}
	m_currentIndex++;                               // ① 1つ進める

	if (m_currentIndex == m_children.size()) {       // ② 全部終わったら
		m_currentIndex = 0;
		return Execution::Success;
	}

	return Execution::Running;                      // ③ まだ残っている
}



/**
 * @brief 今、何番目の子を実行しているかを取得する
 *
 * @param なし
 *
 * @return 実行中の子の番号
 */
int BTSequence::GetCurrentIndex() const{
	return m_currentIndex;
}

/**
 * @brief 最初に戻す（子どもも全部）
 *
 * @param なし
 *
 * @return なし
 */
void BTSequence::Reset() {
	m_currentIndex = 0;   // 1番目の手順に戻す

	// 子ども全員を最初に戻す
	for (int i = 0; i < (int)m_children.size(); i++) {
		m_children[i]->Reset();
	}
}