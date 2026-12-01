/**
 * @file   BTSetSummonCircle.h
 *
 * @brief  ボスの行動：召喚陣の表示に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Boss/Core/BTNode.h"

// クラスの宣言 ===========================================================
class Boss;


// クラスの定義 ===========================================================
/**
 * @brief 召喚陣の表示を切りかえる行動
 */
class BTSetSummonCircle : public BTNode
{
public:
	BTSetSummonCircle(Boss& boss, bool isShow);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	bool m_isShow;   // true：召喚陣を出す / false：消す
};