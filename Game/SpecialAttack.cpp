#include "pch.h"
#include "SpecialAttack.h"
SpecialAttack::SpecialAttack() 
:m_directing{}
,m_ofudas{}
,m_eventtimer{}
{

}
void SpecialAttack::Initialize() {

}

// 更新処理
void SpecialAttack::Update(int key, int oldKey, float timeScale, Vector2D playerPosition, float facing) {
	bool Newkey    = (key & PAD_INPUT_2)    != 0;
	bool NewoldKey = (oldKey & PAD_INPUT_2) != 0;
	if (Newkey && !NewoldKey&& !m_directing) {
		m_directing = true;
		m_eventtimer = ANIM;
	}
	if (m_directing) {
		m_eventtimer -=timeScale;
		if (m_eventtimer <= 0.0f) {
			m_directing = false;
			m_ofudas[0].Fire(playerPosition,Vector2D{facing,0.0f});
			for (int i = 0;i < OFUDA_COUNT;i++) {
				m_ofudas[i].Fire(Vector2D(playerPosition.x, playerPosition.y - i * 30), Vector2D{ facing, 0.0f });
			}

		}
	}
	for (int i = 0; i < OFUDA_COUNT; i++) {
		m_ofudas[i].Update(timeScale, Vector2D{ 0.0f, 0.0f }, false);
	}
}

// 描画処理
void SpecialAttack::Render() {
	for (int i = 0; i < OFUDA_COUNT; i++) {
		m_ofudas[i].Render();
		if (m_directing) {
			DrawString(10, 100, L"SPECIAL", GetColor(255, 0, 255));
		}
	}
}

// 終了処理
void SpecialAttack::Fire() {

}