/**
 * @file   Enemy.cpp
 *
 * @brief  敵の幽霊に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Enemy.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Enemy::Enemy() 
	:m_enemyHP{}
	,m_enemyposition{}
	, m_enemyvelocity{}
	,m_isAlive{}
	,m_lastHitDash{0}
{

}



/**
 * @brief 初期化処理
 *
 * @param[in] startPositio 最初の位置
 *
 * @return なし
 */
void Enemy::Initialize(Vector2D startPositio) {
	m_enemyposition = startPositio;
	m_enemyHP = 2;
	m_isAlive = true;
}



/**
 * @brief 更新処理（プレイヤーを追いかける）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 * @param[in] playerPosition プレイヤーの位置
 *
 * @return なし
 */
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



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void Enemy::Render()const {
	DrawFormatString((int)m_enemyposition.x-50, (int)m_enemyposition.y - 50, GetColor(255, 255, 255), L"%d", m_enemyHP);

	if (!m_isAlive)return;
	{
		DrawCircle((int)m_enemyposition.x, (int)m_enemyposition.y, (int)RADIUS+20, GetColor(255, 0, 0), TRUE);
	}
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void Enemy::Finalize() {

}



/**
 * @brief 当たり判定用の四角形を取得する
 *
 * @param なし
 *
 * @return 当たり判定用の四角形
 */
Rect Enemy::GetRect() {

	return Rect{ m_enemyposition.x - RADIUS,m_enemyposition.y - RADIUS,
		RADIUS * 2,RADIUS * 2 };

}



/**
 * @brief ダメージを受ける（体力が0以下で倒れる）
 *
 * @param[in] damage 受けるダメージ
 *
 * @return なし
 */
void Enemy::TakeDamage(int damage) {
	m_enemyHP -= damage;          // 体力を減らす

	if (m_enemyHP <= 0) {         // 体力が0以下になったら
		m_isAlive = false;       // 祓われた
	}
}



/**
 * @brief 生きているかを取得する
 *
 * @param なし
 *
 * @return true：生きている / false：倒れている
 */
bool Enemy::IsAlive() {
	return m_isAlive;
}



/**
 * @brief 倒れた状態（非アクティブ）にする
 *
 * @param なし
 *
 * @return なし
 */
void Enemy::Deactivate() {
	m_isAlive = false;
}



/**
 * @brief 位置を取得する
 *
 * @param なし
 *
 * @return 位置
 */
Vector2D Enemy::GetPosition() {
	return m_enemyposition;
}



/**
 * @brief 当たったダッシュの番号を覚える（多段ヒット防止）
 *
 * @param[in] dashNumber 当たったダッシュの番号
 *
 * @return なし
 */
void Enemy::OnHitDash(int dashNumber) {
	m_lastHitDash = dashNumber;
}



/**
 * @brief 最後に当たったダッシュの番号を取得する
 *
 * @param なし
 *
 * @return 最後に当たったダッシュの番号
 */
int Enemy::GetLastHitDash(){
	return m_lastHitDash;
}



/**
 * @brief 生きているかを取得する
 *
 * @param なし
 *
 * @return true：生きている / false：倒れている
 */
bool Enemy::IsAlive() const {
	return m_isAlive;
}