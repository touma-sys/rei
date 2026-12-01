/**
 * @file   Stage.h
 *
 * @brief  ステージ（地面）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Game/Game/GameMath.h"
#include"Game/Enemy/Enemy.h"
#include"pch.h"

// クラスの定義 ===========================================================
/**
 * @brief ステージ（地面のブロック）
 */
class Stage
	
{
public:
	const int   BLOCK_COUNT = 20;     // 並べるブロックの個数
	const int BLOCK_WIDTH = 300;  // ブロック1枚の横幅
	const float BLOCK_HEIGHT = 128.0f;   // ブロック1枚の高さ（地面の厚み）
	const int GAP = 0;   // ブロック同士の間隔（0なら隙間なく連続）
	const int START_X = 0;    // 敷き始めのX座標
	const int GROUND_Y = 600;  // 地面の上面のY座標（この高さに乗る）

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

