#include "pch.h"
#include "TitleScene.h"
TitleScene::TitleScene() 
: m_key{ 0 }
, m_oldKey{ 0 }
{
}
void TitleScene::Initialize() {
	m_key = GetJoypadInputState(DX_INPUT_KEY_PAD1);
	m_oldKey = m_key;
}
void TitleScene::Update(float elapsedTime) {
	m_oldKey = m_key;
	m_key = GetJoypadInputState(DX_INPUT_KEY_PAD1);

	bool pressNow = (m_key & PAD_INPUT_10) != 0;      // スペースキー
	bool pressBefore = (m_oldKey & PAD_INPUT_10) != 0;
	if (pressNow && !pressBefore) {
		m_nextScene = SceneType::Game;   // 次はゲームへ
	}
}
void TitleScene::Render() {
	DrawString(Screen::CENTER_X - 100, Screen::CENTER_Y - 50, L"タイトル名", GetColor(123, 123, 123));
	DrawString(Screen::CENTER_X - 120, Screen::CENTER_Y + 50, L"スペースキーでスタート", GetColor(123, 123, 123));
}

void TitleScene::Finalize() {

}