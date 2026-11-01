#pragma once
#include"GameMath.h"
#include"Ofuda.h"
class SpecialAttack
{
public:
	SpecialAttack();
	void Initialize();

	// 更新処理
	void Update();

	// 描画処理
	void Render();

	// 終了処理
	void Fire();
private:
	bool m_directing;
	static constexpr float ANIM = 10;
	static constexpr int DAMAGE= 10;
	static constexpr int OFUDA_COUNT = 5;   // お札の枚数
	Ofuda m_ofudas[OFUDA_COUNT];   // 必殺技用のお札
};

