#pragma once
#include"Game/Game/GameMath.h"
#include"Game/Player/Player.h"
class Enemy

{
public:
	Enemy();
	// 初期化処理
	void Initialize(Vector2D startPositio);

	// 更新処理
	void Update(float elapsedTime, Vector2D playerPosition);

	// 描画処理
	void Render()const;

	// 終了処理
	void Finalize();
	Rect GetRect();
	void TakeDamage(int damage);
	bool IsAlive();
	void Deactivate();
	Vector2D GetPosition();
	 void OnHitDash(int dashNumber);
	 int GetLastHitDash();
	 bool IsAlive() const;
private:
	static constexpr float RADIUS = 20.0f;//エネミーの大きさ
	static constexpr float MOVE_SPEED =0.0f;   //敵の移動速度
	int m_enemyHP;
	Vector2D m_enemyposition;
	Vector2D m_enemyvelocity;
	bool m_isAlive;
	int m_lastHitDash;   // 最後に当たったダッシュの番号
};

