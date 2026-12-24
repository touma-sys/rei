/**
 * @file   BossBullets.h
 *
 * @brief  ボスの弾の管理に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Common/GameMath.h"


// クラスの定義 ===========================================================
/**
 * @brief ボスの弾をまとめて管理する（撃つ・動かす・描く・当たり判定）
 */
class BossBullets
{
public:
	BossBullets();
	void Fire(Vector2D position, Vector2D velocity);  // 弾を1発撃つ
	void Update(float elapsedTime);                   // 全部の弾を動かす
	void Render() const;                              // 全部の弾を描く
	bool CheckHit(Rect target);  
	void Clear();// 当たったら true（当たった弾は消える）
private:
	struct Bullet {
		Vector2D position;
		Vector2D velocity;
		bool isActive;
	};
	static constexpr int MAX_BULLETS = 400;   // 同時に出せる弾の数（第3形態は弾が倍になるので多め）
	static constexpr float RADIUS = 10.0f;     // 弾の大きさ
	Bullet m_bullets[MAX_BULLETS];
};