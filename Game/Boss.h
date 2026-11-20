#pragma once
#include"GameMath.h"

class Boss
{
public:
	Boss();
	void Initialize();

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render()const;

	int m_attackIndex;//ボスの今の技
	static constexpr float BOSS_ABILITY = 5.0f;
	int m_previousAttack;//ボスの前の技
	float m_bossTimer;//ボスにの技のタイマ－
private:

};