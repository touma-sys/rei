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
#include"Game/Game/Common/GameMath.h"
#include"Game/Enemy/Enemy.h"
#include"Game/Game/Common/Screen.h"
#include"Game/System/Manager/ImageManager.h"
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

	// 背景（ゆっくり呼吸するように、大きく・小さくなる）
	void UpdateBackground(float elapsedTime, int phase = 1);   // 背景の時間を進める（phase：ボスの形態。空気の色が変わる）
	void RenderBackground();                    // 背景を描く（一番最初に描く。下からの光・霧・光の粒も）

	// 終了処理
	void Finalize();
	int  GetPlatformCount();          // 足場が何枚あるか
	Rect GetPlatform(int index);      // index 枚目の足場（x, y=上の面, width, height）

private:
	Rect m_ground;//左の位置
	Rect m_platforms[PLATFORM_COUNT];            // 足場（何枚ぶんの箱が要る？）

	// ===== 背景の呼吸 =====
	static constexpr float BREATH_MIN   = 1.02f;   // 一番小さいときの倍率（1.0より大きくして、画面の端を見せない）
	static constexpr float BREATH_MAX   = 1.05f;   // 一番大きいときの倍率
	static constexpr float BREATH_SPEED = 0.8f;    // 呼吸の速さ（約8秒で1回）
	static constexpr float DRIFT_X      = 8.0f;    // 左右に流れる幅[ピクセル]（倍率で広げた分より小さく）
	static constexpr float DRIFT_SPEED  = 0.3f;    // 左右に流れる速さ（約20秒で1往復）
	float m_bgTime = 0.0f;                         // 背景の時間[秒]

	// ===== 背景の空気（下からの光・流れる霧・漂う光の粒。形態で色が変わる） =====
	static constexpr float TINT_CHANGE_SPEED = 1.5f;   // 形態が変わったとき、色が移っていく速さ（約1秒で切りかわる）
	float m_tint[3] = { 70.0f, 110.0f, 220.0f };      // 今の空気の色（赤・緑・青）。最初は第1形態の青白い色
	void RenderAmbient();   // 下から立ちのぼる光（加算）
	void RenderFog();       // 地面の近くを流れる霧（加算）
	void RenderMotes();     // 漂って昇っていく光の粒（加算）
};

