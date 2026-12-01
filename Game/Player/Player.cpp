/**
 * @file   Player.cpp
 *
 * @brief  プレイヤー（移動・ジャンプ・重力）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Player.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Player::Player()
:m_position{}
,m_velocity{}
, m_facing{1}
, m_isGrounded{false}
{
	
}



/**
 * @brief 初期化処理
 *
 * @param[in] startPosition 最初の位置
 *
 * @return なし
 */
void Player::Initialize(Vector2D startPosition) {
	m_position= startPosition;
}



/**
 * @brief 更新処理（移動・ジャンプ・ダッシュ・重力・着地）
 *
 * @param[in] key 現在のキー情報
 * @param[in] oldKey 前回のキー情報
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 * @param[in] groundY 地面の高さ
 *
 * @return なし
 */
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



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void Player::Render() {
	DrawBox((int)m_position.x, (int)m_position.y, (int)m_position.x+50, (int)m_position.y+50, GetColor(123, 123, 123), TRUE);
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void Player::Finalize() {

}



/**
 * @brief 位置を取得する
 *
 * @param なし
 *
 * @return 位置
 */
Vector2D Player::GetPosition() {
	return m_position;
}



/**
 * @brief 当たり判定用の四角形を取得する
 *
 * @param なし
 *
 * @return 当たり判定用の四角形
 */
Rect Player::GetRect() {
	return Rect{ m_position.x, m_position.y, RADIUS, RADIUS };

}



/**
 * @brief ダッシュ中かを取得する
 *
 * @param なし
 *
 * @return true：ダッシュ中 / false：ダッシュしていない
 */
bool Player::IsDashing() {
	return m_technique.IsDashing();

}



/**
 * @brief 向き（右:1 / 左:-1）を取得する
 *
 * @param なし
 *
 * @return 向き（右:1 / 左:-1）
 */
float Player::GetFacing() {
	return m_facing;
}



/**
 * @brief 何回目のダッシュかを取得する
 *
 * @param なし
 *
 * @return ダッシュの回数
 */
int Player::GetDashCount() {
	return m_technique.GetDashCount();
}
