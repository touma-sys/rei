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

	
	static constexpr float BOSS_ABILITY = 0.01f;//ボスの技の変わる速さ
	int m_previousAttack;//ボスの前の技
	float m_bossTimer;//ボスにの技のタイマ－
	SkillSelector m_skillSelector;
private:
	int m_selectCount;   // 技を選んだ回数
	int m_sameCount;     // 前と同じ技だった回数
    int m_attackIndex;//ボスの今の技
};