/**
 * @file   BTSummon.h
 *
 * @brief  ボスの行動：雑魚の召喚に関するヘッダファイル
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
 * @brief 雑魚を指定した数だけ召喚する行動
 */
class BTSummon : public BTNode
{
public:
	BTSummon(Boss& boss, int count,int laterCount);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	int m_count;   // 何体呼ぶか
	int m_laterCount;   // 第2形態から何体呼ぶか
};