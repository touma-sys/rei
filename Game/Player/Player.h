/**
 * @file   Player.h
 *
 * @brief  プレイヤー（移動・ジャンプ・重力）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Game/Game/GameMath.h"
#include"pch.h"
#include"Game/Stage/Stage.h"
#include"Game/Player/Attack/PlayerTechnique.h"

// クラスの定義 ===========================================================
/**
 * @brief プレイヤー（移動・ジャンプ・重力・ダッシュ）
 */
class Player
{
public:
	
	Player();
	// 初期化処理
	void Initialize(Vector2D startPositio);

	// 更新処理
	void Update(int key, int oldKey, float timeScale, float groundY);
	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
	Vector2D GetPosition();
    Rect GetRect();
    bool IsDashing();
    float GetFacing();
    int  GetDashCount();

	// 体力
	void TakeDamage(int damage);   // ダメージを受ける（無敵中は受けない）
	bool IsAlive();                // 生きているか
	bool IsInvincible();           // 無敵中か
	int  GetHP();                  // 今の体力
private:
	static constexpr float RADIUS = 14.0f;//プレイヤーの大きさ
	static constexpr float MOVE_SPEED = 420.0f;  //移動速度
	static constexpr float GRAVITY = 3600.0f;       ///< 重力加速度
	static constexpr float JUMP_POWER = 1000.0f;   ///< ジャンプの初速
	static constexpr float MAX_FALL_SPEED = 720.0f; ///< 落下速度の上限
	static constexpr int MAX_HP = 5;                ///< 最大体力
	static constexpr float INVINCIBLE_TIME = 1.0f;  ///< ダメージ後の無敵時間[秒]

	int GetJoypadInputState(int InputType);
	bool m_isGrounded = false;
	Vector2D m_position;
	Vector2D m_velocity;
	PlayerTechnique m_technique;
	float m_facing;   // 向き（右なら1、左なら-1）
	int m_hp;                 // 今の体力
	float m_invincibleTimer;  // 無敵の残り時間[秒]
};

