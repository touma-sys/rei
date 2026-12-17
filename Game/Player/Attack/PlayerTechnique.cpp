/**
 * @file   PlayerTechnique.cpp
 *
 * @brief  プレイヤーの技（霊力ダッシュ）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "PlayerTechnique.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
PlayerTechnique::PlayerTechnique() 
	:m_dashDirection{}
	,m_dashTimer{0.0f}
	,m_isDashing{false}
	,m_dashnumber{0}
{

}



/**
 * @brief 初期化処理
 *
 * @param なし
 *
 * @return なし
 */
void PlayerTechnique::Initialize() {

}



/**
 * @brief 更新処理（ダッシュの開始と時間切れ）
 *
 * @param[in] canControl 操作できるか（怯み中は false）
 * @param[in,out] spirit 霊力ゲージ（ダッシュを始めたら DASH_COST だけ減らす）
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void PlayerTechnique::Update(bool canControl, SpiritGauge& spirit, float timeScale) {
	InputManager& input = InputManager::GetInstance();
	bool isDashPressed = canControl && input.IsPressed(InputManager::ACTION_DASH);   // ダッシュを押した瞬間
	// 霊力が足りるときだけダッシュする（Use は減らしてしまうので、条件の一番最後に書く）
	if (isDashPressed && !m_isDashing && spirit.Use(DASH_COST)) {
		m_isDashing = true;
		m_dashTimer = DASH_TIME;
		m_dashnumber++;
		Vector2D dir{ 0.0f, 0.0f };
		if (input.IsDown(InputManager::ACTION_RIGHT)) dir.x += 1.0f;
		if (input.IsDown(InputManager::ACTION_LEFT))  dir.x -= 1.0f;
		if (input.IsDown(InputManager::ACTION_UP))    dir.y -= 1.0f;
		if (input.IsDown(InputManager::ACTION_DOWN))  dir.y += 1.0f;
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



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void PlayerTechnique::Render() {

}



/**
 * @brief ダッシュ中かを取得する
 *
 * @param なし
 *
 * @return true：ダッシュ中 / false：ダッシュしていない
 */
bool PlayerTechnique::IsDashing() {
	return m_isDashing;
}



/**
 * @brief ダッシュの速度を取得する
 *
 * @param なし
 *
 * @return ダッシュの速度
 */
Vector2D PlayerTechnique::GetDashVelocity() {
	return Vector2D{ m_dashDirection.x * DASH_SPEED, m_dashDirection.y * DASH_SPEED };
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void PlayerTechnique::Finalize() {

}



/**
 * @brief 何回目のダッシュかを取得する
 *
 * @param なし
 *
 * @return ダッシュの回数
 */
int PlayerTechnique::GetDashCount() {
	return m_dashnumber;
}