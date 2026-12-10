/**
 * @file   ResultScene.cpp
 *
 * @brief  結果（ゲームクリア・ゲームオーバー）の場面に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "ResultScene.h"

/**
 * @brief コンストラクタ
 *
 * @param[in] isClear true：ゲームクリア / false：ゲームオーバー
 */
ResultScreen::ResultScreen(bool isClear)
	: m_isClear{ isClear }
	, m_key{ 0 }
	, m_oldKey{ 0 }
{
}

/**
 * @brief 初期化処理
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::Initialize() {

}

/**
 * @brief 更新処理（スペースキーを押した瞬間にタイトルへ）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void ResultScreen::Update(float elapsedTime) {
	m_oldKey = m_key;
	m_key = GetJoypadInputState(DX_INPUT_KEY_PAD1);

	bool pressNow = (m_key & PAD_INPUT_10) != 0;      // スペースキー
	bool pressBefore = (m_oldKey & PAD_INPUT_10) != 0;
	if (pressNow && !pressBefore) {
		m_nextScene = SceneType::Title;   // 次はタイトルへ
	}
}

/**
 * @brief 描画処理（結果と操作の説明を表示する）
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::Render() {
	if (m_isClear) {
		DrawString(Screen::CENTER_X - 60, Screen::CENTER_Y - 50, L"GAME CLEAR", GetColor(255, 255, 100));
	}
	else {
		DrawString(Screen::CENTER_X - 60, Screen::CENTER_Y - 50, L"GAME OVER", GetColor(255, 80, 80));
	}
	DrawString(Screen::CENTER_X - 140, Screen::CENTER_Y + 50, L"スペースキーでタイトルへ", GetColor(255, 255, 255));
}

/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::Finalize() {

}