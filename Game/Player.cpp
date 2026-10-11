#include "pch.h"
#include "Player.h"
Player::Player()

:m_position()
{
	
}
// 初期化処理
void Player::Initialize(Vector2D startPosition) {
	m_position= startPosition;
}

// 更新処理
void Player::Update(int key) {
	float m_moveX = 0.0f;
	if (key & PAD_INPUT_LEFT) {
		m_position.x -= MOVE_SPEED; 
	}
	
		if (key & PAD_INPUT_RIGHT) {
			m_position.x+= MOVE_SPEED;
		}
		m_position.x += m_moveX;
}

// 描画処理
void Player::Render() {
	DrawBox((float)m_position.x, (float)m_position.y, (float)m_position.x+30, (float)m_position.y+30, GetColor(123, 123, 123), TRUE);
}

// 終了処理
void Player::Finalize() {

}