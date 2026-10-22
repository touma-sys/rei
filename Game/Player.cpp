#include "pch.h"
#include "Player.h"
Player::Player()
:m_position()
,m_velocity()
{
	
}
// 初期化処理
void Player::Initialize(Vector2D startPosition) {
	m_position= startPosition;
}

// 更新処理
void Player::Update(int key,float timeScale, float groundY) {
	float m_moveX = 0.0f;
	    if (key & PAD_INPUT_LEFT) {
		    m_position.x -= MOVE_SPEED* timeScale;
	    }
		if (key & PAD_INPUT_RIGHT) {
			m_position.x+= MOVE_SPEED* timeScale;
		}
		if ((key & PAD_INPUT_UP)&&m_isGrounded) {
			m_velocity.y -= JUMP_POWER;
			m_isGrounded = false;
		}
		/*if (key & PAD_INPUT_DOWN) {
			m_position.y += MOVE_SPEED;
		}*/
		m_position.x += m_moveX;
		m_velocity.y += GRAVITY  * timeScale;
		
		if (m_velocity.y > MAX_FALL_SPEED) {
			m_velocity.y = MAX_FALL_SPEED;
		}

		m_position.y += m_velocity.y * timeScale;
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
	return Rect{ m_position.x- RADIUS,m_position.y- RADIUS,
		RADIUS*2,RADIUS*2 };

}