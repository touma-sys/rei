#include "pch.h"
#include "Boss.h"

Boss::Boss()
	:m_attackIndex{ -1 }
	, m_bossTimer{}
	, m_previousAttack{}
	, m_sameCount{ 0 }
	, m_selectCount{ 0 }
	, m_BossHP{}
	, m_isAlive{}
	, m_isSign{}
	, m_warpTarget{}
{
}

void Boss::Initialize(Vector2D startPositio) {
	m_Bossposition = startPositio;
	m_isSign = false;
	m_isAlive = true;
	m_BossHP = 100;
	m_testSequence.AddChild(std::make_unique<BTWarpSign>(*this));
	m_testSequence.AddChild(std::make_unique<BTWait>(1.0f));
	m_testSequence.AddChild(std::make_unique<BTWarp>(*this));
	m_testSequence.AddChild(std::make_unique<BTWait>(2.0f));
	//m_testSequence.AddChild(std::make_unique<BTBackStep>(*this));
	m_testSequence.AddChild(std::make_unique<BTRush>(*this));

}

// 更新処理
void Boss::Update(float elapsedTime, Vector2D playerPosition) {
	m_playerPosition = playerPosition;
	m_bossTimer -= elapsedTime;
	m_testSequence.Run(elapsedTime);

	if (m_bossTimer <= 0.0f) {
		m_previousAttack = m_attackIndex;
		m_attackIndex = m_skillSelector.SelectNext(m_previousAttack, false);
		m_bossTimer = BOSS_ABILITY;

		m_selectCount++;                          // 選ぶたびに1増やす
		if (m_previousAttack == m_attackIndex) {  // 前と同じ技なら
			m_sameCount++;                        // 1増やす
		}
	}
}

// 描画処理
void Boss::Render() const {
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
	DrawFormatString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 70, GetColor(255, 255, 255), L"%d", m_BossHP);
	DrawFormatString(10, 220, GetColor(255, 255, 255), L"選んだ:%d 同じ:%d", m_selectCount, m_sameCount);
	DrawFormatString(10, 250, GetColor(255, 255, 255), L"シーケンス:%d", m_testSequence.GetCurrentIndex());

	if (!m_isAlive) return;

	DrawCircle((int)m_Bossposition.x, (int)m_Bossposition.y, (int)RADIUS + 20, GetColor(255, 255, 255), TRUE);

	// ↓ここに予兆の描画を書く（今やっているところ）
	if (m_isSign) {
		DrawCircle((int)m_warpTarget.x, (int)m_warpTarget.y, (int)RADIUS + 20, GetColor(255, 255, 0), TRUE);
	}
}

Rect Boss::GetRect() {
	return Rect{ m_Bossposition.x - RADIUS, m_Bossposition.y - RADIUS,
		RADIUS * 2, RADIUS * 2 };
}

void Boss::TakeDamage(int damage) {
	m_BossHP -= damage;          // 体力を減らす
	if (m_BossHP <= 0) {         // 体力が0以下になったら
		m_isAlive = false;       // 祓われた
	}
}

bool Boss::IsAlive() {
	return m_isAlive;
}

void Boss::Deactivate() {
	m_isAlive = false;
}

Vector2D Boss::GetPosition() {
	return m_Bossposition;
}

void Boss::SetPosition(Vector2D target) {
	m_Bossposition = target;
}

void Boss::SetWarpTarget(Vector2D target) {
	m_warpTarget = target;
}

Vector2D Boss::GetWarpTarget() {
	return m_warpTarget;
}

void Boss::ShowSign() {
	m_isSign = true;
}

void Boss::HideSign() {
	m_isSign = false;
}
Vector2D Boss::GetPlayerPosition() {
	return m_playerPosition;

}