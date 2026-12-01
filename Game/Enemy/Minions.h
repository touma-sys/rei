#pragma once
#include "Game/Game/GameMath.h"
#include "Enemy.h"

class Minions
{
public:
	static constexpr int MAX_MINIONS = 5;   // 同時に出せる雑魚の数

	void Spawn(Vector2D position);                            // 雑魚を1体呼ぶ
	void Update(float elapsedTime, Vector2D playerPosition);  // 全部動かす
	void Render() const;                                      // 生きている雑魚を描く
	bool HasAlive() const;                                    // 1体でも生きているか
	Enemy& Get(int index);                                    // 当たり判定用
private:
	Enemy m_minions[MAX_MINIONS];
};