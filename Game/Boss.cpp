#include "pch.h"
#include "Boss.h"
Boss::Boss()
	:m_attackIndex{}
	,m_bossTimer{}
	,m_previousAttack{}
{
}
void Boss::Initialize() {

}

// 更新処理
void Boss::Update(float elapsedTime) {
	m_bossTimer -= elapsedTime;
	if (m_bossTimer <= 0.0f) {
		m_previousAttack = m_attackIndex;
		m_attackIndex = m_skillSelector.SelectNext();
		m_bossTimer = BOSS_ABILITY;
	}
}

// 描画処理
void Boss::Render() const{
	DrawFormatString(10, 190, GetColor(255, 255, 255), L"%f", m_bossTimer);
		if (m_attackIndex == 0) {
			DrawString(10, 160, L"召喚", GetColor(255, 255, 255));
		}
		if (m_attackIndex == 1) {
			DrawString(10, 160, L"弾幕", GetColor(255, 255, 255));
		}
		if (m_attackIndex == 2) {
			DrawString(10, 160, L"突撃", GetColor(255, 255, 255));
		}
}
