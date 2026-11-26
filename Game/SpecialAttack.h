#pragma once
#include"GameMath.h"
#include"SpecialOfuda.h"
#include"Ofuda.h"
#include "Enemy.h"
#include"Boss.h"
class SpecialAttack
{
public:
	SpecialAttack();
	

	// 更新処理
	void Update(int key, int oldKey, float timeScale, Vector2D playerPosition, float facing);

	// 描画処理
	void Render();
	void CheckHit(Enemy& enemy,Boss& boss);
	
private:
	bool m_directing;//必殺技が使用中か
	static constexpr float ANIM = 5;
	static constexpr int OFUDA_COUNT = 5;   // お札の枚数
	SpecialOfuda m_ofudas[OFUDA_COUNT];   // 必殺技用のお札
	float m_eventtimer;   // 演出の残り時間
};