/**
 * @file   BTBackStep.cpp
 *
 * @brief  ボスの行動：後ろに下がる（未使用）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Boss/Boss.h"
#include "BTBackStep.h"
#include "Game/Game/Common/Screen.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 */
BTBackStep::BTBackStep(Boss& boss)
	: m_boss{ boss }
	, m_bossdirection{}
	, m_isStarted{ false }
{
}



/**
 * @brief プレイヤーと反対側の画面端まで下がる
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success：画面端に着いた / Running：下がっている途中
 */
Execution BTBackStep::Run(float elapsedTime) {
	if (!m_isStarted){
		// ← ここに、さっきの「向きを決める if」を書く
		if (m_boss.GetPosition().x - m_boss.GetPlayerPosition().x < 0) {
			m_bossdirection = 1.0f;
		}
		else {
			m_bossdirection = -1.0f;
		}
	m_isStarted =true;
}
	Vector2D pos = m_boss.GetPosition();
	pos.x += m_bossdirection*BOSS_SPEED*elapsedTime;
	m_boss.SetPosition(pos);
	if(m_boss.GetPosition().x<100.0f||m_boss.GetPosition().x > Screen::WIDTH - 100.0f){
	m_isStarted = false;
		return Execution::Success;
	}
	return Execution::Running;
}