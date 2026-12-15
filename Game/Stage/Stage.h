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
#include"Game/Game/Screen.h"
#include"Game/System/ImageManager.h"
#include"pch.h"

// クラスの定義 ===========================================================
/**
 * @brief ステージ（地面のブロック）
 */
class Stage
	
{
public:
	static constexpr int PLATFORM_COUNT = 5;   // 足場の数
	const int STAGE_WIDTH = Screen::WIDTH;  // ステージの横幅（今は画面の幅と同じ）
	const int BLOCK_WIDTH = 100;  // ブロック1枚の横幅（ground_100x50.png に合わせる）
	const float BLOCK_HEIGHT = 50.0f;   // ブロック1枚の高さ（ground_100x50.png に合わせる）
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
	int  GetPlatformCount();          // 足場が何枚あるか
	Rect GetPlatform(int index);      // index 枚目の足場（x, y=上の面, width, height）

private:
	Rect m_ground;//左の位置
	Rect m_platforms[PLATFORM_COUNT];            // 足場（何枚ぶんの箱が要る？）
};

