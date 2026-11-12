#pragma once
#include"Ofuda.h"
class SpecialOfuda
	:public Ofuda
{
public:

	SpecialOfuda();
	int GetDamage();

	// 描画処理
	void Render()override;
	static constexpr int DAMAGE = 10;

	
};

