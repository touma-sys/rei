/**
 * @file   BTWarp.h
 *
 * @brief  ボスの行動：ワープに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Game/Boss/Core/BTNode.h"
#include"Game/Game/Common/GameMath.h"

// クラスの宣言 ===========================================================
class Boss;

// クラスの定義 ===========================================================
/**
 * @brief ワープ先へ移動して予兆を消す行動
 */
class BTWarp
	:public BTNode
{
public:
	BTWarp(Boss& boss);
	Execution  Run(float elapsedTime)override;
private:
	Boss& m_boss;


};

