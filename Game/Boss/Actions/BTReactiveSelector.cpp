/**
 * @file   BTReactiveSelector.cpp
 *
 * @brief  毎フレーム上から調べ直すセレクター（上の子が割り込める）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "BTReactiveSelector.h"


/**
 * @brief デフォルトコンストラクタ（最初は誰も動いていない）
 *
 * @param なし
 */
BTReactiveSelector::BTReactiveSelector() 
:m_children{}
,m_runningIndex{-1}
{

}

/**
 * @brief 子ノードを追加する（先に追加したほうが優先される）
 *
 * @param[in] child 追加する子ノード
 *
 * @return なし
 */
void BTReactiveSelector::AddChild(std::unique_ptr<BTNode> child) {
	m_children.push_back(std::move(child));
}

/**
 * @brief 毎フレーム、一番上の子から順に調べ直して実行する（上の子が割り込んだら、前に動いていた子を最初に戻す）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return 実行結果（Success：成功 / Failure：全部の子が失敗 / Running：実行中）
 */
Execution BTReactiveSelector::Run(float elapsedTime) {
for (int i = 0; i < (int)m_children.size(); i++) {
	Execution result = m_children[i]->Run(elapsedTime);

	if (result == Execution::Failure) {
		continue;      // 次の子へ
	}
	if (m_runningIndex != -1 && i < m_runningIndex) {
		m_children[m_runningIndex]->Reset();   // 割り込まれた子を最初に戻す
	}
	m_runningIndex = i;   // 今動いている子を覚えておく

	return result;   // Running か Success なら、それを返して終わり
}
m_runningIndex = -1;   // 全部 Failure → 誰も動いていない  
return Execution::Failure;   // 全部の子が Failure だった
}


/**
 * @brief 最初に戻す（子どもも全部）
 *
 * @param なし
 *
 * @return なし
 */
void BTReactiveSelector::Reset() {
	m_runningIndex = -1;   // 誰も動いていない状態に戻す

	// 子ども全員を最初に戻す
	for (int i = 0; i < (int)m_children.size(); i++) {
		m_children[i]->Reset();
	}
}
