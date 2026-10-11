#pragma once
#include"GameMath.h"
#include"pch.h"
class Player
{
public:
	
	Player();
	// 初期化処理
	void Initialize(Vector2D startPosition);

	// 更新処理
	void Update(int key);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

private:
	static constexpr float RADIUS = 14.0f;//プレイヤーの大きさ
	static constexpr float MOVE_SPEED = 7.0f;
	static constexpr float GRAVITY = 1.0f;       ///< 重力加速度
	static constexpr float JUMP_POWER = 12.0f;   ///< ジャンプの初速
	static constexpr float MAX_FALL_SPEED = 100.0f; ///< 落下速度の上限
	int GetJoypadInputState(int InputType);

	Vector2D m_position;
	
};

