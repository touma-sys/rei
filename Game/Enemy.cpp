#include "pch.h"
#include "Enemy.h"
Enemy::Enemy() 
	:m_enemyHP{}
	,m_enemyposition{}
	, m_enemyvelocity{}
	,m_isAlive{}
	,m_lastHitDash{0}
{

}
// 初期化処理
void Enemy::Initialize(Vector2D startPositio) {
	m_enemyposition = startPositio;
	m_enemyHP = 2;
	m_isAlive = true;
}

// 更新処理
void Enemy::Update(float elapsedTime, Vector2D playerPosition) {
	if (m_isAlive) {
		Vector2D toPlayer;
		toPlayer.x = playerPosition.x - m_enemyposition.x;
		toPlayer.y = playerPosition.y - m_enemyposition.y;
		float length = std::sqrt(toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y);
		if (length > 0.0f) {
			toPlayer.x = toPlayer.x / length;
			toPlayer.y = toPlayer.y / length;
		}
	    m_enemyvelocity.x = toPlayer.x * MOVE_SPEED;
		m_enemyvelocity.y = toPlayer.y * MOVE_SPEED;
		m_enemyposition.x += m_enemyvelocity.x * elapsedTime;
		m_enemyposition.y += m_enemyvelocity.y * elapsedTime;
	}
}
// 描画処理
void Enemy::Render()const {
	DrawFormatString(m_enemyposition.x-50, m_enemyposition.y - 50, GetColor(255, 255, 255), L"%d", m_enemyHP);

	if (!m_isAlive)return;
	{
		DrawCircle((int)m_enemyposition.x, (int)m_enemyposition.y, (int)RADIUS+20, GetColor(255, 0, 0), TRUE);
	}
}
// 終了処理
void Enemy::Finalize() {

}
Rect Enemy::GetRect() {

	return Rect{ m_enemyposition.x - RADIUS,m_enemyposition.y - RADIUS,
		RADIUS * 2,RADIUS * 2 };

}
void Enemy::TakeDamage(int damage) {
	m_enemyHP -= damage;          // 体力を減らす

	if (m_enemyHP <= 0) {         // 体力が0以下になったら
		m_isAlive = false;       // 祓われた
	}
}
bool Enemy::IsAlive() {
	return m_isAlive;
}
void Enemy::Deactivate() {
	m_isAlive = false;
}
Vector2D Enemy::GetPosition() {
	return m_enemyposition;
}
void Enemy::OnHitDash(int dashNumber) {
	m_lastHitDash = dashNumber;
}
int Enemy::GetLastHitDash(){
	return m_lastHitDash;
}
bool Enemy::IsAlive() const {
	return m_isAlive;
}