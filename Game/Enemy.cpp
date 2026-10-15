#include "pch.h"
#include "Enemy.h"
Enemy::Enemy() 
	:m_enemyHP{}
	,m_enemyposition{}
	, m_enemyvelocity{}
	,m_isAlive{}
{

}
// 初期化処理
void Enemy::Initialize(Vector2D startPositio) {
	m_enemyposition = startPositio;
	m_enemyHP = 1;
	m_isAlive = true;
}

// 更新処理
void Enemy::Update(float elapsedTime) {

}

// 描画処理
void Enemy::Render()const {
	if (m_isAlive) {
		DrawCircle((float)m_enemyposition.x, (float)m_enemyposition.y, (float)RADIUS, GetColor(255, 0, 0), TRUE);
	}
}

// 終了処理
void Enemy::Finalize() {

}