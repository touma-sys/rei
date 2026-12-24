/**
 * @file   BTRush.cpp
 *
 * @brief  ボスの行動：弧を描く突撃に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Boss/Boss.h"
#include "BTRush.h"
#include "Game/Game/Common/Screen.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boss 行動させるボス
 */
BTRush::BTRush(Boss& boss)
	: m_boss{ boss }
	, m_bossdirection{}
	, m_isStarted{ false }
	, m_startPosition{} 
	, m_end{}
	, m_lowY{}   // 弧のいちばん低い高さ
{
}



/**
 * @brief 弧を描いてプレイヤー側の画面端まで突撃する
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success：画面端に着いた / Running：突撃中
 */
Execution BTRush::Run(float elapsedTime) {
	if (!m_isStarted) {
		// 向きを決める
		if (m_boss.GetPosition().x - m_boss.GetPlayerPosition().x < 0) {
			m_bossdirection = 1.0f;
		}
		else {
			m_bossdirection = -1.0f;
		}
		// ★ スタートを覚える
		m_startPosition = m_boss.GetPosition();
		m_lowY = m_boss.GetPlayerPosition().y;
		// ★ ゴールを決める
		if (m_bossdirection > 0) {
			m_end.x = Screen::WIDTH - 100.0f;          // 右に行くなら、右の端（1180）
		}
		else {
			m_end.x = 100.0f;          // 右に行くなら、右の端（1180）
		}

		m_isStarted = true;
		m_boss.SetRushing(true);   // 突撃の絵にする
	}

	Vector2D pos = m_boss.GetPosition();
	pos.x += m_bossdirection * BOSS_SPEED * elapsedTime;
	m_boss.SetPosition(pos);
	float progress = (pos.x-m_startPosition.x) / (m_end.x-m_startPosition.x);   // ← ここ
	float drop = m_lowY - m_startPosition.y;                      // 下がる量
	pos.y = m_startPosition.y + drop * std::sin(progress * DX_PI_F);
	m_boss.SetPosition(pos);
	if (m_boss.GetPosition().x < 100.0f || m_boss.GetPosition().x > Screen::WIDTH - 100.0f) {
		m_isStarted = false;
		m_boss.SetRushing(false);   // 突撃の絵をやめる
		return Execution::Success;
	}
	return Execution::Running; 
}

/**
 * @brief 最初に戻す（突撃をまだ始めていない状態にして、突撃の絵もやめる）
 *
 * @param なし
 *
 * @return なし
 */
void BTRush::Reset() {
	m_isStarted = false;   // 突撃をまだ始めていない状態に戻す
	m_boss.SetRushing(false);   // 突撃の絵もやめる
}