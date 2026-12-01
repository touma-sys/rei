#pragma once
#include"Game/Game/GameMath.h"
#include<vector>
class PlayerTechnique
{
public:
	PlayerTechnique();
	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(int key, int oldKey, float timeScale);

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
	float DASH_SPEED =800;;//ダッシュの速さ
	//ダッシュが続く秒数１秒＝１．０ｆ
	
};

