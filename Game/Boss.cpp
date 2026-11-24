#include "pch.h"
#include "Boss.h"
Boss::Boss()
	:m_attackIndex{-1}
	,m_bossTimer{}
	,m_previousAttack{}
	,m_sameCount{0}
	, m_selectCount{0}
{
}
void Boss::Initialize() {

}

// 更新処理
void Boss::Update(float elapsedTime) {
	m_bossTimer -= elapsedTime;
	
	if (m_bossTimer <= 0.0f) {
		m_previousAttack = m_attackIndex;
		m_attackIndex = m_skillSelector.SelectNext(m_previousAttack,false);
		m_bossTimer = BOSS_ABILITY;

	m_selectCount++;                          // 選ぶたびに1増やす

	if (m_previousAttack == m_attackIndex) {   // 前と同じ技なら
		m_sameCount++;                        // 1増やす
	}	}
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
		DrawFormatString(10, 220, GetColor(255, 255, 255), L"選んだ:%d 同じ:%d", m_selectCount, m_sameCount);
}
