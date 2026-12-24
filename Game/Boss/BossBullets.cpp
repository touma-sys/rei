/**
 * @file   BossBullets.cpp
 *
 * @brief  ボスの弾の管理に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BossBullets.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/ImageManager.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
BossBullets::BossBullets()
	: m_bullets{}
{
}



/**
 * @brief 使っていない弾を1発撃つ
 *
 * @param[in] position 撃つ位置
 * @param[in] velocity 速度
 *
 * @return なし
 */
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



/**
 * @brief 全部の弾を動かし、画面外の弾を消す
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void BossBullets::Update(float elapsedTime) {
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!m_bullets[i].isActive) continue;

		m_bullets[i].position.x += m_bullets[i].velocity.x * elapsedTime;
		m_bullets[i].position.y += m_bullets[i].velocity.y * elapsedTime;

		// 画面の外に出たら消す
		if (m_bullets[i].position.x < -50.0f || m_bullets[i].position.x > Screen::WIDTH + 50.0f ||
			m_bullets[i].position.y < -50.0f || m_bullets[i].position.y > Screen::HEIGHT + 50.0f) {
			m_bullets[i].isActive = false;   // 使い終わった弾を空ける（空けないと、400発で撃てなくなる）
		}
	}
}



/**
 * @brief 全部の弾を描画する
 *
 * @param なし
 *
 * @return なし
 */
void BossBullets::Render() const {
	// effect.png（ボスの弾）は横4コマ×縦1段。今は1コマ目だけを使う
	constexpr int   FRAME_W = 1032;   // 1コマの幅
	constexpr int   FRAME_H = 1024;   // 1コマの高さ
	constexpr float SCALE = 0.1f;     // 縮小率（光の輪が約30pxになる）

	int handle = ImageManager::GetInstance().Get(L"effect");

	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!m_bullets[i].isActive) continue;   // 撃っていない弾は描かない

		// 弾の位置を中心にして、1コマ目を切り取って描く
		DrawRectRotaGraph((int)m_bullets[i].position.x, (int)m_bullets[i].position.y,
			0, 0, FRAME_W, FRAME_H,
			SCALE, 0.0, handle, TRUE);
	}
}



/**
 * @brief 弾が相手に当たったか調べる（当たった弾は消える）
 *
 * @param[in] target 当たり判定をする相手の四角形
 *
 * @return true：当たった / false：当たっていない
 */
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

/**
 * @brief 弾を全部消す
 *
 * @param なし
 *
 * @return なし
 */
void BossBullets::Clear() {
	for (int i = 0; i < MAX_BULLETS; i++) {
		m_bullets[i].isActive = false;
	}
}