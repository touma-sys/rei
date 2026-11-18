#pragma once
#include"GameMath.h"

class Boss
{
public:
	Boss();
	void Initialize();

	// 更新処理
	void Update(float elapsedTime, Vector2D BossPosition);

	// 描画処理
	void Render()const;

	int m_attackIndex;
	static constexpr float BOSS_ABILITY = 1.0f;
	int m_previousAttack;
	float m_bossTimer;
private:

};