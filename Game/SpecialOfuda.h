#pragma once
#include"Ofuda.h"
class SpecialOfuda
	:public Ofuda
{
public:

	SpecialOfuda();
	void Initialize();

	// 更新処理
	void Update();

	// 描画処理
	void Render()override;

	// 終了処理
	void Fire();
	Rect GetRect();

};

