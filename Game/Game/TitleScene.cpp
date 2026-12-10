/**
 * @file   TitleScene.cpp
 *
 * @brief  タイトルの場面に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "TitleScene.h"


/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
TitleScene::TitleScene() 
: m_key{ 0 }
, m_oldKey{ 0 }
{
}

/**
 * @brief 初期化処理（今のキーの状態を覚えておく）
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::Initialize() {
	m_key = GetJoypadInputState(DX_INPUT_KEY_PAD1);
	m_oldKey = m_key;
}

/**
 * @brief 更新処理（スペースキーを押した瞬間にゲームへ）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void TitleScene::Update(float elapsedTime) {
	m_oldKey = m_key;
	m_key = GetJoypadInputState(DX_INPUT_KEY_PAD1);

	bool pressNow = (m_key & PAD_INPUT_10) != 0;      // スペースキー
	bool pressBefore = (m_oldKey & PAD_INPUT_10) != 0;
	if (pressNow && !pressBefore) {
		m_nextScene = SceneType::Game;   // 次はゲームへ
	}
}

/**
 * @brief 描画処理（タイトルと操作の説明を表示する）
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::Render() {
	DrawString(Screen::CENTER_X - 100, Screen::CENTER_Y - 50, L"タイトル名", GetColor(123, 123, 123));
	DrawString(Screen::CENTER_X - 120, Screen::CENTER_Y + 50, L"スペースキーでスタート", GetColor(123, 123, 123));
}

/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::Finalize() {

}