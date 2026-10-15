#pragma once
#include"GameMath.h"
class Enemy

{
public:
	Enemy();
	// 初期化処理
	void Initialize(Vector2D startPositio);

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render()const;

	// 終了処理
	void Finalize();
private:
	static constexpr float RADIUS = 20.0f;//エネミーの大きさ
	static constexpr float MOVE_SPEED = 420.0f;   //移動速度

	int m_enemyHP;
	Vector2D m_enemyposition;
	Vector2D m_enemyvelocity;
	bool m_isAlive;
};

