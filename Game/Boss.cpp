#include "pch.h"
#include "Boss.h"

Boss::Boss()
	: m_BossHP{}
	, m_isAlive{}
	, m_isSign{}
	, m_warpTarget{}
	, m_Bossposition{}
	, m_playerPosition{}
	, m_ai{ *this }
	, m_isCharging{ false }
	, m_isSummonCircle{ false }
{
}

void Boss::Initialize(Vector2D startPositio) {
	m_Bossposition = startPositio;
	m_isSign = false;
	m_isAlive = true;
	m_BossHP = 100;
	m_ai.Initialize();

}

// 更新処理
void Boss::Update(float elapsedTime, Vector2D playerPosition) {
	m_playerPosition = playerPosition;
	m_ai.Update(elapsedTime);
	m_bullets.Update(elapsedTime);
	m_minions.Update(elapsedTime, m_playerPosition);
}
// 描画処理
void Boss::Render() const {
	// 弾と雑魚（ボスが倒れても残るので、先に描く）
	m_bullets.Render();
	m_minions.Render();

	// 体力
	DrawFormatString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 70, GetColor(255, 255, 255), L"%d", m_BossHP);

	if (!m_isAlive) return;

	// 召喚陣（本体の後ろに、紫の輪っか）
	if (m_isSummonCircle) {
		DrawCircle((int)m_Bossposition.x, (int)m_Bossposition.y + 80, (int)RADIUS + 60,
			GetColor(180, 80, 255), FALSE, 4);
	}

	// 本体（弾幕の予兆中は青く光る）
	unsigned int bodyColor = GetColor(255, 255, 255);
	if (m_isCharging) {
		bodyColor = GetColor(100, 180, 255);
	}
	DrawCircle((int)m_Bossposition.x, (int)m_Bossposition.y, (int)RADIUS + 20, bodyColor, TRUE);

	// ワープの予兆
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
void Boss::SetCharging(bool isCharging) {
	m_isCharging = isCharging;
}

void Boss::FireBullet(Vector2D position, Vector2D velocity) {
	m_bullets.Fire(position, velocity);
}

bool Boss::HitBullet(Rect target) {
	return m_bullets.CheckHit(target);
}
void Boss::SetSummonCircle(bool isShow) {
	m_isSummonCircle = isShow;
}

void Boss::SummonMinion(Vector2D position) {
	m_minions.Spawn(position);
}

bool Boss::HasMinion() const {
	return m_minions.HasAlive();
}

Enemy& Boss::GetMinion(int index) {
	return m_minions.Get(index);
}