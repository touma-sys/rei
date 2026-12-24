/**
 * @file   PlayerTechnique.h
 *
 * @brief  プレイヤーの技（霊力ダッシュ）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Game/Game/Common/GameMath.h"
#include<vector>
#include "Game/System/Manager/InputManager.h"
#include "Game/System/Gameplay/SpiritGauge.h"
// クラスの定義 ===========================================================
/**
 * @brief プレイヤーの霊力ダッシュ（8方向）
 */
class PlayerTechnique
{
public:
	PlayerTechnique();
	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(bool canControl, SpiritGauge& spirit, float timeScale);

	// 描画処理
	void Render();float DASH_TIME=0.3f;
    int GetDashCount();
	// 終了処理
	void Finalize();
	bool IsDashing();
	Vector2D GetDashVelocity();
private:
	bool m_isDashing;//移動中か
	float m_dashTimer;//残り時間（ダッシュ）
	int m_dashnumber;
	Vector2D m_dashDirection;//ダッシュの方向
	static constexpr float DASH_COST = 20.0f;   // ダッシュ1回で使う霊力
	float DASH_SPEED =800;;//ダッシュの速さ
	//ダッシュが続く秒数１秒＝１．０ｆ
	
};

