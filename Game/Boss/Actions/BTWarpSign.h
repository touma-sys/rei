/**
 * @file   BTWarpSign.h
 *
 * @brief  ボスの行動：ワープの予兆に関するヘッダファイル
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
 * @brief プレイヤーから遠いワープ先を選び、予兆を出す行動
 */
class BTWarpSign
	:public BTNode
{
public:
	BTWarpSign(Boss& boss);
	 Execution  Run(float elapsedTime)override;
private:
	Boss& m_boss;
	static constexpr int WARP_POINT_COUNT = 5;
	static constexpr float FAR_DISTANCE = 400.0f;   // これより遠い場所を選ぶ
static constexpr Vector2D WARP_POINTS[(6)] = {
	{150,200},
	{1000,200},
	{640,300},
	{150,300},
	{100,500},
   { 1000,500 },

};

};

