/**
 * @file   BTRush.h
 *
 * @brief  ボスの行動：弧を描く突撃に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Game/Boss/Core/BTNode.h"
#include"Game/Game/Common/GameMath.h"


// クラスの宣言 ===========================================================
	class Player;
	class Boss;

// クラスの定義 ===========================================================
/**
 * @brief 弧を描いてプレイヤー側の画面端まで突撃する行動
 */
	class BTRush
		:public BTNode
	{
	public:
		BTRush(Boss& boss);
		Execution  Run(float elapsedTime)override;
		void Reset() override;   // 最初に戻す（突撃をまだ始めていない状態にする）
	private:
		Boss& m_boss;
		static constexpr float BOSS_SPEED = 1000.0f;
		float m_bossdirection;
		bool m_isStarted;
		Vector2D m_startPosition;   // 突撃を始めた位置（x と y）
		Vector2D m_end;
		float m_lowY;   // 弧のいちばん低い高さ
	};





