/**
 * @file   Boss.cpp
 *
 * @brief  ボス本体（位置・体力・描画・窓口の関数）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Boss.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Boss::Boss()
	: m_BossHP{}
	, m_isAlive{}
	, m_isSign{}
	, m_warpTarget{}
	, m_Bossposition{}
	, m_playerPosition{}
	, m_ai{ *this }
	, m_isCharging{ false }
	, m_isSummonCircle{ false }
	, m_lastHitDash{ 0 }
{
}

/**
 * @brief 初期化処理（位置・体力の設定とAIの組み立て）
 *
 * @param[in] startPositio 最初の位置
 *
 * @return なし
 */
void Boss::Initialize(Vector2D startPositio) {
	m_Bossposition = startPositio;
	m_isSign = false;
	m_isAlive = true;
	m_BossHP = 10;
	m_ai.Initialize();

}
/**
 * @brief 更新処理（AI・弾・雑魚を動かす）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 * @param[in] playerPosition プレイヤーの位置
 * @param[in] groundY 地面の高さ（雑魚が使う）
 *
 * @return なし
 */
void Boss::Update(float elapsedTime, Vector2D playerPosition, float groundY) {
	m_playerPosition = playerPosition;
	if(m_isAlive){
	m_ai.Update(elapsedTime);
}
	m_bullets.Update(elapsedTime);
	m_minions.Update(elapsedTime, m_playerPosition, groundY);
}
/**
 * @brief 描画処理（弾・雑魚・体力・召喚陣・本体・ワープの予兆）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::Render() const {
	// 弾と雑魚（ボスが倒れても残るので、先に描く）
	m_bullets.Render();
	m_minions.Render();

	// 体力
	DrawFormatString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 70, GetColor(255, 255, 255), L"%d", m_BossHP);

	if (!m_isAlive) return;

	// 召喚陣（本体の後ろに、紫の輪っか）
	if (m_isSummonCircle) {
		DrawCircle((int)m_Bossposition.x, (int)m_Bossposition.y + 80, (int)RADIUS + 60,
			GetColor(180, 80, 255), FALSE, 4);
	}

	// 本体（弾幕の予兆中は青く光る）
	unsigned int bodyColor = GetColor(255, 255, 255);
	if (m_isCharging) {
		bodyColor = GetColor(100, 180, 255);
	}
	DrawCircle((int)m_Bossposition.x, (int)m_Bossposition.y, (int)RADIUS + 20, bodyColor, TRUE);

	// ワープの予兆
	if (m_isSign) {
		DrawCircle((int)m_warpTarget.x, (int)m_warpTarget.y, (int)RADIUS + 20, GetColor(255, 255, 0), TRUE);
	}
}
/**
 * @brief 当たり判定用の四角形を取得する
 *
 * @param なし
 *
 * @return 当たり判定用の四角形
 */
Rect Boss::GetRect() {
	return Rect{ m_Bossposition.x - RADIUS, m_Bossposition.y - RADIUS,
		RADIUS * 2, RADIUS * 2 };
}
/**
 * @brief ダメージを受ける（体力が0以下で倒れる）
 *
 * @param[in] damage 受けるダメージ
 *
 * @return なし
 */
void Boss::TakeDamage(int damage) {
	m_BossHP -= damage;          // 体力を減らす
	if (m_BossHP <= 0) {         // 体力が0以下になったら
		m_isAlive = false;       // 祓われた
		m_bullets.Clear();       // 弾を全部消す
		m_minions.Clear();       // 雑魚を全部消す
	}
}
/**
 * @brief 生きているかを取得する
 *
 * @param なし
 *
 * @return true：生きている / false：倒れている
 */
bool Boss::IsAlive() {
	return m_isAlive;
}
/**
 * @brief 倒れた状態（非アクティブ）にする
 *
 * @param なし
 *
 * @return なし
 */
void Boss::Deactivate() {
	m_isAlive = false;
}
/**
 * @brief 位置を取得する
 *
 * @param なし
 *
 * @return 位置
 */
Vector2D Boss::GetPosition() {
	return m_Bossposition;
}
/**
 * @brief 位置を変更する
 *
 * @param[in] target 移動先の位置
 *
 * @return なし
 */
void Boss::SetPosition(Vector2D target) {
	m_Bossposition = target;
}
/**
 * @brief ワープ先を覚える
 *
 * @param[in] target ワープ先の位置
 *
 * @return なし
 */
void Boss::SetWarpTarget(Vector2D target) {
	m_warpTarget = target;
}
/**
 * @brief 覚えているワープ先を取得する
 *
 * @param なし
 *
 * @return ワープ先の位置
 */
Vector2D Boss::GetWarpTarget() {
	return m_warpTarget;
}
/**
 * @brief ワープの予兆を表示する
 *
 * @param なし
 *
 * @return なし
 */
void Boss::ShowSign() {
	m_isSign = true;
}
/**
 * @brief ワープの予兆を消す
 *
 * @param なし
 *
 * @return なし
 */
void Boss::HideSign() {
	m_isSign = false;
}
/**
 * @brief 覚えているプレイヤーの位置を取得する
 *
 * @param なし
 *
 * @return プレイヤーの位置
 */
Vector2D Boss::GetPlayerPosition() {
	return m_playerPosition;

}
/**
 * @brief 弾幕の予兆（光る）を切りかえる
 *
 * @param[in] isCharging true：光らせる / false：やめる
 *
 * @return なし
 */
void Boss::SetCharging(bool isCharging) {
	m_isCharging = isCharging;
}
/**
 * @brief 弾を1発撃つ
 *
 * @param[in] position 撃つ位置
 * @param[in] velocity 速度
 *
 * @return なし
 */
void Boss::FireBullet(Vector2D position, Vector2D velocity) {
	m_bullets.Fire(position, velocity);
}
/**
 * @brief ボスの弾が相手に当たったか調べる（当たった弾は消える）
 *
 * @param[in] target 当たり判定をする相手の四角形
 *
 * @return true：当たった / false：当たっていない
 */
bool Boss::HitBullet(Rect target) {
	return m_bullets.CheckHit(target);
}
/**
 * @brief 召喚陣の表示を切りかえる
 *
 * @param[in] isShow true：表示する / false：消す
 *
 * @return なし
 */
void Boss::SetSummonCircle(bool isShow) {
	m_isSummonCircle = isShow;
}
/**
 * @brief 雑魚を召喚する
 *
 * @param[in] position 召喚する位置
 *
 * @return なし
 */
void Boss::SummonMinion(Vector2D position) {
	m_minions.Spawn(position);
}
/**
 * @brief 生きている雑魚がいるかを取得する
 *
 * @param なし
 *
 * @return true：いる / false：いない
 */
bool Boss::HasMinion() const {
	return m_minions.HasAlive();
}
/**
 * @brief 雑魚を1体取得する（当たり判定用）
 *
 * @param[in] index 何番目か
 *
 * @return 雑魚
 */
Enemy& Boss::GetMinion(int index) {
	return m_minions.Get(index);
}
void Boss::OnHitDash(int dashNumber) {
	m_lastHitDash = dashNumber;
}
int Boss::GetLastHitDash() {
	return m_lastHitDash;
}