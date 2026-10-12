#pragma once
#include"GameMath.h"
struct Rect
{
	float x;
	float y;
	float width;
	float height;
};
class Stage
	
{
public:
	const int   BLOCK_COUNT = 20;     // 並べるブロックの個数
	const float BLOCK_WIDTH = 300.0f;  // ブロック1枚の横幅
	const float BLOCK_HEIGHT = 128.0f;   // ブロック1枚の高さ（地面の厚み）
	const float GAP = 0.0f;    // ブロック同士の間隔（0なら隙間なく連続）
	const float START_X = 0.0f;    // 敷き始めのX座標
	const float GROUND_Y = 600.0f;  // 地面の上面のY座標（この高さに乗る）

	float GetGroundY();
	Stage();
	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
private:
	Rect m_ground;//左の位置
	
};

