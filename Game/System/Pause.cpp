/**
 * @file   Pause.cpp
 *
 * @brief  ポーズに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "Pause.h"
#include "Game/Game/Screen.h"

/**
 * @brief デフォルトコンストラクタ（最初はポーズしていない）
 *
 * @param なし
 */
Pause::Pause()
	: m_isPaused{false}   // 最初はポーズしていない
	, m_oldPKey{ 0 }    // 最初は P を押していない
{
}

/**
 * @brief ポーズ中かを取得する
 *
 * @param なし
 *
 * @return true：ポーズ中 / false：ポーズしていない
 */
bool Pause::IsPaused()
{
	return m_isPaused;               // ポーズ中かどうかを返す
}

/**
 * @brief 更新処理（P キーを押した瞬間に、ポーズを切りかえる）
 *
 * @param なし
 *
 * @return なし
 */
void Pause::Update()
{
	// 1. 今 P を押しているか
	int nowPKey = CheckHitKey(KEY_INPUT_P);

	// 2. 押した瞬間なら、ポーズを切り替える
	if (nowPKey == 1 && m_oldPKey == 0)
	{
	
		m_isPaused=!m_isPaused;
	}

	// 3. 次のフレームのために覚えておく
	m_oldPKey = nowPKey;
}

/**
 * @brief 描画処理（ポーズ中なら「ポーズ中」と表示する）
 *
 * @param なし
 *
 * @return なし
 */
void Pause::Render()
	{
		if (m_isPaused) {
			DrawString(Screen::CENTER_X - 30, Screen::CENTER_Y, L"ポーズ中", GetColor(255, 255, 255));
		}
	}
