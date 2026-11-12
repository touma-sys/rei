#include "pch.h"
#include "PlayerTechnique.h"
PlayerTechnique::PlayerTechnique() 
	:m_dashDirection{}
	,m_dashTimer{0.0f}
	,m_isDashing{false}
	,m_dashnumber{0}
{

}
// 初期化処理
void PlayerTechnique::Initialize() {

}

// 更新処理
void PlayerTechnique::Update(int key, int oldKey, float timeScale) {
	bool pressedNow = (key & PAD_INPUT_1) != 0;
	bool pressedBefore = (oldKey & PAD_INPUT_1) != 0;
	if (pressedNow && !pressedBefore && !m_isDashing) {
		m_isDashing =true ;
		m_dashTimer = DASH_TIME;
		m_dashnumber++;
		Vector2D dir{ 0.0f, 0.0f };

		if (key & PAD_INPUT_RIGHT) dir.x += 1.0f;
		if (key & PAD_INPUT_LEFT)  dir.x -= 1.0f;
		if (key & PAD_INPUT_UP)    dir.y -= 1.0f;
		if (key & PAD_INPUT_DOWN)  dir.y += 1.0f;
		if (dir.x == 0.0f && dir.y == 0.0f) {
			dir.x = 1.0f;
		}
		float length = std::sqrt(dir.x*dir.x+dir.y*dir.y);
		dir.x = dir.x / length;
		dir.y = dir.y / length;

		m_dashDirection = dir;
}
		if (m_isDashing) {
			m_dashTimer -= timeScale;

			if (m_dashTimer <= 0.0f) {
				m_isDashing = false;
			
		}
	}
}

// 描画処理
void PlayerTechnique::Render() {

}
bool PlayerTechnique::IsDashing() {
	return m_isDashing;
}
Vector2D PlayerTechnique::GetDashVelocity() {
	return Vector2D{ m_dashDirection.x * DASH_SPEED, m_dashDirection.y * DASH_SPEED };
}
// 終了処理
void PlayerTechnique::Finalize() {

}
int PlayerTechnique::GetDashCount() {
	return m_dashnumber;
}