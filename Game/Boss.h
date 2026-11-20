#pragma once
#include"GameMath.h"
#include"SkillSelector.h"
class Boss
{
public:
	Boss();
	void Initialize();

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render()const;

	
	static constexpr float BOSS_ABILITY = 5.0f;//ボスの技の変わる速さ
	int m_previousAttack;//ボスの前の技
	float m_bossTimer;//ボスにの技のタイマ－
	SkillSelector m_skillSelector;
private:
    int m_attackIndex;//ボスの今の技
};