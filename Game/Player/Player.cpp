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
#include "Game/System/ImageManager.h"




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
, m_hp{ MAX_HP }
, m_invincibleTimer{ 0.0f }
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
	// 無敵時間を減らす
	if (m_invincibleTimer > 0.0f) {
		m_invincibleTimer -= timeScale;
	}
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
	// 体力の表示
	DrawFormatString(10, 70, GetColor(255, 255, 255), L"HP:%d", m_hp);

	// 無敵中は点滅させる（0.1秒ごとに表示／非表示）
	if (m_invincibleTimer > 0.0f && (int)(m_invincibleTimer * 10.0f) % 2 == 0) {
		return;
	}
	// ===== 画像の描画 =====
	// player.png は横4コマ×縦5段。今は1段目の1コマ目（立ち）だけを使う
	constexpr int   FRAME_W = 464;        // 1コマの幅
	constexpr int   FRAME_H = 460;        // 1コマの高さ
	constexpr float SCALE   = 0.25f;      // 縮小率（464px → 約116px）
	constexpr float FOOT_Y  = 202.0f;     // コマの中心から足元までの距離（元の画像で）

	int frameX = 0;   // 何コマ目か（横）
	int frameY = 0;   // 何段目か（縦）

	// 描く場所（画像の中心）：横は今までの四角の真ん中、縦は足元が地面に付くように
	int drawX = (int)(m_position.x + 25.0f);
	int drawY = (int)(m_position.y + 40.0f - FOOT_Y * SCALE);

	// 元の絵は右向きなので、左を向いているときだけ左右反転する
	int isTurn = (m_facing < 0) ? TRUE : FALSE;

	int handle = ImageManager::GetInstance().Get(L"player");
	DrawRectRotaGraph(drawX, drawY,
		frameX * FRAME_W, frameY * FRAME_H, FRAME_W, FRAME_H,
		SCALE, 0.0, handle, TRUE, isTurn);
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



/**
 * @brief ダメージを受ける（無敵中・倒れているときは受けない）
 *
 * @param[in] damage 受けるダメージ
 *
 * @return なし
 */
void Player::TakeDamage(int damage) {
	if (m_invincibleTimer > 0.0f || m_hp <= 0) {
		return;
	}
	m_hp -= damage;
	if (m_hp < 0) {
		m_hp = 0;
	}
	m_invincibleTimer = INVINCIBLE_TIME;   // しばらく無敵
}



/**
 * @brief 生きているかを取得する
 *
 * @param なし
 *
 * @return true：生きている / false：倒れている
 */
bool Player::IsAlive() {
	return m_hp > 0;
}



/**
 * @brief 無敵中かを取得する
 *
 * @param なし
 *
 * @return true：無敵中 / false：無敵ではない
 */
bool Player::IsInvincible() {
	return m_invincibleTimer > 0.0f;
}



/**
 * @brief 今の体力を取得する
 *
 * @param なし
 *
 * @return 今の体力
 */
int Player::GetHP() {
	return m_hp;
}
