#include "pch.h"
#include "Player.h"
Player::Player()
:m_position{}
,m_velocity{}
, m_facing{1}
, m_isGrounded{false}
{
	
}
// 初期化処理
void Player::Initialize(Vector2D startPosition) {
	m_position= startPosition;
}

// 更新処理
void Player::Update(int key, int oldKey, float timeScale, float groundY){	
	m_technique.Update(key,oldKey,timeScale);
	float m_moveX = 0.0f;
	    if (key & PAD_INPUT_LEFT) {
		    m_position.x -= MOVE_SPEED* timeScale;
			m_facing = -1;
		}
		if (key & PAD_INPUT_RIGHT) {
			m_position.x+= MOVE_SPEED* timeScale;
			m_facing = +1;
		}
		if ((key & PAD_INPUT_UP)&&m_isGrounded) {
			m_velocity.y -= JUMP_POWER;
			m_isGrounded = false;
		}
		/*if (key & PAD_INPUT_DOWN) {
			m_position.y += MOVE_SPEED;
		}*/
		m_position.x += m_moveX;
		if (m_technique.IsDashing()) {
			// ダッシュ中：ダッシュの速度で動く（重力なし）
			Vector2D dashVelocity = m_technique.GetDashVelocity();
			m_position.x += dashVelocity.x * timeScale;
			m_position.y += dashVelocity.y * timeScale;
			m_velocity.y = 0.0f;
		}
		else {
			// ふだん：重力で落ちる
			m_velocity.y += GRAVITY * timeScale;
			if (m_velocity.y > MAX_FALL_SPEED) {
				m_velocity.y = MAX_FALL_SPEED;
			}
			m_position.y += m_velocity.y * timeScale;
		}
		if (m_position.y+40> groundY) {
			m_position.y = groundY - 40;
			m_isGrounded = true;
		 m_velocity.y = 0.0f;
		}
		
}

// 描画処理
void Player::Render() {
	DrawBox((int)m_position.x, (int)m_position.y, (int)m_position.x+50, (int)m_position.y+50, GetColor(123, 123, 123), TRUE);
}

// 終了処理
void Player::Finalize() {

}
Vector2D Player::GetPosition() {
	return m_position;
}
Rect Player::GetRect() {
	return Rect{ m_position.x, m_position.y, RADIUS, RADIUS };

}
bool Player::IsDashing() {
	return m_technique.IsDashing();

}
float Player::GetFacing() {
	return m_facing;
}
int Player::GetDashCount() {
	return m_technique.GetDashCount();
}
