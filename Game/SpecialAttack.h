#pragma once
#include"GameMath.h"
//#include"SpecialOfuda.h"
#include"Ofuda.h"
class SpecialAttack
{
public:
	SpecialAttack();
	void Initialize();

	// 更新処理
	void Update(int key, int oldKey, float timeScale, Vector2D playerPosition, float facing);

	// 描画処理
	void Render();

	// 終了処理
	void Fire();
private:
	bool m_directing;//必殺技が使用中か
	static constexpr float ANIM = 5;
	static constexpr int DAMAGE= 10;
	static constexpr int OFUDA_COUNT = 5;   // お札の枚数
	Ofuda m_ofudas[OFUDA_COUNT];   // 必殺技用のお札
	float m_eventtimer;   // 演出の残り時間
};

