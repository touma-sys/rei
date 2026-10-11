#pragma once
#include"GameMath.h"
class Enemy

{
public:


	Enemy();
	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
		private:
};

