#pragma once
#include "Game/Game/GameMath.h"

class BossBullets
{
public:
	BossBullets();
	void Fire(Vector2D position, Vector2D velocity);  // 弾を1発撃つ
	void Update(float elapsedTime);                   // 全部の弾を動かす
	void Render() const;                              // 全部の弾を描く
	bool CheckHit(Rect target);                       // 当たったら true（当たった弾は消える）
private:
	struct Bullet {
		Vector2D position;
		Vector2D velocity;
		bool isActive;
	};
	static constexpr int MAX_BULLETS = 200;   // 同時に出せる弾の数
	static constexpr float RADIUS = 10.0f;     // 弾の大きさ
	Bullet m_bullets[MAX_BULLETS];
};