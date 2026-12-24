/**
 * @file   BTBackStep.h
 *
 * @brief  ボスの行動：後ろに下がる（未使用）に関するヘッダファイル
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
class Player;
class Boss;

// クラスの定義 ===========================================================
/**
 * @brief プレイヤーと反対側の画面端まで下がる行動（未使用）
 */
class BTBackStep
	:public BTNode
{
public:
	BTBackStep(Boss& boss );
	Execution  Run(float elapsedTime)override;
private:
	Boss& m_boss;
	static constexpr float BOSS_SPEED = 1000.0f;
	float m_bossdirection;
	bool m_isStarted;
};


