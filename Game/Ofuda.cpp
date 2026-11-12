#include "pch.h"
#include "Ofuda.h"
Ofuda::Ofuda()
	: m_position{}
	, m_velocity{}
	, m_isActive{ false }   // 飛んでいるか
{

}
// 初期化処理
void Ofuda::Initialize() {
}

// 更新処理
void Ofuda::Update(float timeScale ,Vector2D targetPosition,bool toTarge) {
	if (m_isActive) {
		
		m_position.x += m_velocity.x * timeScale;
		m_position.y += m_velocity.y * timeScale;
		// 画面の外に出たら消える
		if (m_position.x < 0.0f ||
			m_position.x > Screen::WIDTH ||
			m_position.y < 0.0f ||
			m_position.y > Screen::HEIGHT) {
			m_isActive = false;
		}
		Vector2D toTarget;
		
		toTarget.x = targetPosition.x - m_position.x;   // 行きたい場所 − 今いる場所
		toTarget.y = targetPosition.y - m_position.y;

		
		float length = std::sqrt(toTarget.x * toTarget.x + toTarget.y * toTarget.y);
		if (m_isActive&& toTarge) {
			if (length <= HOMING_RANGE) {
				toTarget.x = toTarget.x / length;
				toTarget.y = toTarget.y / length;
				m_velocity.x = toTarget.x * SPEED;
				m_velocity.y = toTarget.y * SPEED;
			}
		}

	}
}


// 描画処理
void Ofuda::Render() {
	if (m_isActive) {
		DrawCircle((int)m_position.x, (int)m_position.y, (int)RADIUS, GetColor(255, 0, 255), TRUE);
}

}

// 終了処理
void Ofuda::Fire(Vector2D startPosition, Vector2D direction) {
	m_position = startPosition;
	m_velocity.x = direction.x *SPEED;   // 向き × 速さ
	m_velocity.y = direction.y * SPEED;
	m_isActive = true;
}
Rect Ofuda::GetRect() {
	return Rect{ m_position.x - RADIUS, m_position.y - RADIUS, RADIUS * 2, RADIUS * 2 };
}
bool Ofuda::IsActive() {
	return m_isActive;
}
void Ofuda::Deactivate() {
	m_isActive = false;
}
Vector2D Ofuda::GetPosition() {
	return m_position;
}
int Ofuda::GetDamage() {
	return DAMAGE;
}
