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
#include "Game/System/Manager/ImageManager.h"



// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Enemy::Enemy()
	: m_radius{ 40.0f }
	, m_moveSpeed{ 0.0f }
	, m_maxHP{ 2 }
	, m_colorR{ 255 }
	, m_colorG{ 0 }
	, m_colorB{ 0 }
	, m_enemyHP{}
	, m_enemyposition{}
	, m_enemyvelocity{}
	, m_isAlive{}
	, m_lastHitDash{ 0 }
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
	m_enemyHP = m_maxHP;
	m_enemyvelocity = Vector2D{ 0.0f, 0.0f };   // 前の動きを持ちこさない
	m_isAlive = true;
	m_deathTimer = 0.0f;
	m_animation.Play(0, 4, 0.15f, true);   // 1段目：歩き（くり返す）
}



/**
 * @brief 更新処理（地面を歩いてプレイヤーを追いかける・重力・着地）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 * @param[in] playerPosition プレイヤーの位置
 * @param[in] groundY 地面の高さ
 *
 * @return なし
 */
void Enemy::Update(float elapsedTime, Vector2D playerPosition, float groundY) {
	// 祓われたあと：祓われる絵を出している間だけ、アニメーションを進める
	if (!m_isAlive) {
		if (m_deathTimer > 0.0f) {
			m_deathTimer -= elapsedTime;
			m_animation.Update(elapsedTime);
		}
		return;
	}

	// 横：プレイヤーのいる方へ歩く（近すぎるときは止まって、ガタガタしないようにする）
	float dx = playerPosition.x - m_enemyposition.x;
	if (dx > 5.0f) {
		m_enemyvelocity.x = m_moveSpeed;
	}
	else if (dx < -5.0f) {
		m_enemyvelocity.x = -m_moveSpeed;
	}
	else {
		m_enemyvelocity.x = 0.0f;
	}

	// 縦：重力で落ちる
	m_enemyvelocity.y += GRAVITY * elapsedTime;
	if (m_enemyvelocity.y > MAX_FALL_SPEED) {
		m_enemyvelocity.y = MAX_FALL_SPEED;
	}

	m_enemyposition.x += m_enemyvelocity.x * elapsedTime;
	m_enemyposition.y += m_enemyvelocity.y * elapsedTime;

	// 地面との当たり判定（足元が地面より下に行ったら、地面の上に戻す）
	if (m_enemyposition.y + m_radius > groundY) {
		m_enemyposition.y = groundY - m_radius;
		m_enemyvelocity.y = 0.0f;
	}

	// 歩いているときだけ、歩きのアニメーションを進める（止まっているときは足も止める）
	if (m_enemyvelocity.x != 0.0f) {
		m_animation.Update(elapsedTime);
	}
}



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void Enemy::Render() {
	// 倒れていて、祓われる絵も出し終わったら、何も描かない
	if (!m_isAlive && m_deathTimer <= 0.0f) return;

	// 体力（生きている間だけ）
	if (m_isAlive) {
		DrawFormatString((int)m_enemyposition.x - 50, (int)m_enemyposition.y - 50, GetColor(255, 255, 255), L"%d", m_enemyHP);
	}
	{
		// ===== 画像の描画 =====
		// chara.png（ガイコツ）/ chara2.png（ゾンビ）は横4コマ×縦3段（1段目＝歩き、3段目＝祓われる）
		constexpr int   FRAME_W = 704;        // 1コマの幅
		constexpr int   FRAME_H = 512;        // 1コマの高さ
		constexpr float SCALE = 0.25f;      // 縮小率（ガイコツの背が約100pxになる）
		constexpr float FOOT_Y = 228.0f;     // コマの中心から足元までの距離（元の画像で）

		int frameX = m_animation.GetFrame();   // 何コマ目か（横）
		int frameY = m_animation.GetRow();     // 何段目か（縦）

		// 描く場所（画像の中心）：横は今の丸の中心、縦は足元が地面に付くように
		int drawX = (int)m_enemyposition.x;
		int drawY = (int)(m_enemyposition.y + m_radius - FOOT_Y * SCALE);

		// 元の絵は右向きなので、左に歩いているときだけ左右反転する
		int isTurn = (m_enemyvelocity.x < 0.0f) ? TRUE : FALSE;

		int handle = ImageManager::GetInstance().Get(m_imageName);
		DrawRectRotaGraph(drawX, drawY,
			frameX * FRAME_W, frameY * FRAME_H, FRAME_W, FRAME_H,
			SCALE, 0.0, handle, TRUE, isTurn);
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

	return Rect{ m_enemyposition.x - m_radius,m_enemyposition.y - m_radius,
		m_radius * 2,m_radius * 2 };

}



/**
 * @brief ダメージを受ける（体力が0以下で倒れる）
 *
 * @param[in] damage 受けるダメージ
 *
 * @return なし
 */
void Enemy::TakeDamage(int damage) {
	if (!m_isAlive) return;       // もう祓われていたら何もしない

	m_enemyHP -= damage;          // 体力を減らす
	if (m_enemyHP <= 0) {         // 体力が0以下になったら
		m_isAlive = false;       // 祓われた
		m_deathTimer = DEATH_TIME;                         // しばらく祓われる絵を出す
		m_animation.Play(2, 4, DEATH_FRAME_TIME, false);   // 3段目：祓われる（1回だけ）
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
	m_deathTimer = 0.0f;   // 祓われる絵も出さずに、すぐ消す（ボスが倒れたときなど）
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
int Enemy::GetLastHitDash() {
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



/**
 * @brief 使う画像を変える
 *
 * @param[in] imageName ImageManagerに登録した画像の名前
 *
 * @return なし
 */
void Enemy::SetImage(const std::wstring& imageName) {
	m_imageName = imageName;
}



/**
 * @brief 生きている敵どうしが重ならないように、横に押し合う（全員を Update したあとに呼ぶ）
 *
 * 2体の距離が「2体の半径を足した長さ」より近いとき、足りない分を半分ずつ反対の向きに押す。
 * 地面を歩く雑魚用なので、横（X）だけ押す。高さが大きくちがうときは押さない。
 *
 * @param[in,out] enemies 調べる敵の一覧
 * @param[in]     count   敵の数
 *
 * @return なし
 */
void Enemy::SeparateEach(Enemy* enemies[], int count) {
	for (int i = 0; i < count; i++) {
		for (int j = i + 1; j < count; j++) {   // 同じ組み合わせを2回調べないように、j は i の次から
			Enemy* a = enemies[i];
			Enemy* b = enemies[j];
			if (!a->m_isAlive || !b->m_isAlive) {
				continue;
			}
			float minDistance = a->m_radius + b->m_radius;   // これより近いと重なっている
			float dx = b->m_enemyposition.x - a->m_enemyposition.x;
			float dy = b->m_enemyposition.y - a->m_enemyposition.y;
			if (std::fabs(dy) >= minDistance) {
				continue;   // 高さがちがう（片方が落ちている途中など）
			}
			float distance = std::fabs(dx);
			if (distance >= minDistance) {
				continue;   // 重なっていない
			}
			float overlap = minDistance - distance;          // 重なっている長さ
			float dir = (dx >= 0.0f) ? 1.0f : -1.0f;         // b が a の右にいたら 1
			if (dx == 0.0f) {
				dir = (j % 2 == 0) ? 1.0f : -1.0f;           // ぴったり同じ位置なら、番号で左右に分ける
			}
			a->m_enemyposition.x -= dir * overlap / 2.0f;    // a は左へ
			b->m_enemyposition.x += dir * overlap / 2.0f;    // b は右へ
		}
	}
}
