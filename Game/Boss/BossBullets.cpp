#include "pch.h"
#include "BossBullets.h"
#include "Game/Game/Screen.h"

BossBullets::BossBullets()
	: m_bullets{}
{
}

void BossBullets::Fire(Vector2D position, Vector2D velocity) {
	// 使っていない弾を1つ探して撃つ
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!m_bullets[i].isActive) {
			m_bullets[i].position = position;
			m_bullets[i].velocity = velocity;
			m_bullets[i].isActive = true;
			return;
		}
	}
}

void BossBullets::Update(float elapsedTime) {
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!m_bullets[i].isActive) continue;

		m_bullets[i].position.x += m_bullets[i].velocity.x * elapsedTime;
		m_bullets[i].position.y += m_bullets[i].velocity.y * elapsedTime;

		// 画面の外に出たら消す
		if (m_bullets[i].position.x < -50.0f || m_bullets[i].position.x > Screen::WIDTH + 50.0f ||
			m_bullets[i].position.y < -50.0f || m_bullets[i].position.y > Screen::HEIGHT + 50.0f) {
			m_bullets[i].isActive = false;
		}
	}
}

void BossBullets::Render() const {
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!m_bullets[i].isActive) continue;
		DrawCircle((int)m_bullets[i].position.x, (int)m_bullets[i].position.y,
			(int)RADIUS, GetColor(150, 200, 255), TRUE);
	}
}

bool BossBullets::CheckHit(Rect target) {
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!m_bullets[i].isActive) continue;

		Rect bulletRect{ m_bullets[i].position.x - RADIUS, m_bullets[i].position.y - RADIUS,
			RADIUS * 2, RADIUS * 2 };
		if (IsOverlap(bulletRect, target)) {
			m_bullets[i].isActive = false;
			return true;
		}
	}
	return false;
}