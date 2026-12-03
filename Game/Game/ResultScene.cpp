#include "pch.h"
#include "ResultScene.h"

ResultScreen::ResultScreen(bool isClear)
	: m_isClear{ isClear }
	, m_key{ 0 }
	, m_oldKey{ 0 }
{
}

void ResultScreen::Initialize() {

}

void ResultScreen::Update(float elapsedTime) {
	m_oldKey = m_key;
	m_key = GetJoypadInputState(DX_INPUT_KEY_PAD1);

	bool pressNow = (m_key & PAD_INPUT_10) != 0;      // スペースキー
	bool pressBefore = (m_oldKey & PAD_INPUT_10) != 0;
	if (pressNow && !pressBefore) {
		m_nextScene = SceneType::Title;   // 次はタイトルへ
	}
}

void ResultScreen::Render() {
	if (m_isClear) {
		DrawString(Screen::CENTER_X - 60, Screen::CENTER_Y - 50, L"GAME CLEAR", GetColor(255, 255, 100));
	}
	else {
		DrawString(Screen::CENTER_X - 60, Screen::CENTER_Y - 50, L"GAME OVER", GetColor(255, 80, 80));
	}
	DrawString(Screen::CENTER_X - 140, Screen::CENTER_Y + 50, L"スペースキーでタイトルへ", GetColor(255, 255, 255));
}

void ResultScreen::Finalize() {

}