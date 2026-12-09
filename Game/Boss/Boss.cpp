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
	, m_radius{ 80 }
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
	if (m_isAlive) {
		m_ai.Update(elapsedTime);
	}
	m_bssFlinching.Update(elapsedTime);
	m_bullets.Update(elapsedTime);
	m_minions.Update(elapsedTime, m_playerPosition, groundY);

	// 怯み中は、技の途中で出していた表示を全部消す
	if (IsFlinching()) {
		HideSign();               // ワープの予兆（黄色い丸）
		SetCharging(false);       // 弾幕の予兆（青く光る）
		SetSummonCircle(false);   // 召喚陣
	}
}
/**
 * @brief 描画処理（弾・雑魚・体力・召喚陣・本体・ワープの予兆）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::Render() {
	// 弾と雑魚（ボスが倒れても残るので、先に描く）
	m_bullets.Render();
	m_minions.Render();
	if (IsFlinching()) {
		DrawString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 90, L"怯み中", GetColor(255, 255, 0));
	}
	// 体力
	DrawFormatString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 70, GetColor(255, 255, 255), L"%d", m_BossHP);

	if (!m_isAlive) return;

	// 召喚陣（本体の後ろ、ボスの足元に描く）
	if (m_isSummonCircle) {
		constexpr double SUMMON_SCALE = 0.08;   // summon.png（2932x766）を横約235pxにする
		int footY = (int)(m_Bossposition.y + m_radius);   // ボスの足元の高さ
		int summonHandle = ImageManager::GetInstance().Get(L"summon");
		DrawRotaGraph((int)m_Bossposition.x, footY, SUMMON_SCALE, 0.0, summonHandle, TRUE);
	}

	// 本体（弾幕の予兆中は青く光る）
	unsigned int bodyColor = GetColor(255, 255, 255);
	if (m_isCharging) {
		bodyColor = GetColor(100, 180, 255);
	}
	// ===== 画像の描画 =====
	// 普段：boss.png（攻撃のシート）は横4コマ×縦4段。今は1段目の1コマ目（待機）だけを使う
	// boss.png も boss2.png も、1コマ256x256・足元の位置もそろえてある
	int   frameW = 256;        // 1コマの幅
	int   frameH = 256;        // 1コマの高さ
	float scale = 0.93f;       // 縮小率（コマの中のリッチの背は約166px → 約155pxにする）
	float footY = 116.0f;      // コマの中心から足元までの距離（足元はコマの上から244px）
	int   frameX = 0;          // 何コマ目か（横）
	int   frameY = 0;          // 何段目か（縦）
	const wchar_t* imageName = L"boss";

	// ワープの予兆中：boss2.png（状態のシート）横4コマ×縦3段の、2段目（ワープ）の1コマ目
	// 1段目＝怯み、2段目＝ワープ、3段目＝撃破
	if (m_isSign) {
		frameX = 0;
		frameY = 1;
		imageName = L"boss2";
	}
	// 描く場所（画像の中心）：横は今の丸の中心、縦は足元が地面に付くように
	int drawX = (int)m_Bossposition.x;
	int drawY = (int)(m_Bossposition.y + m_radius - footY * scale);

	// 元の絵は右向きなので、左に歩いているときだけ左右反転する
	int isTurn = (m_playerPosition.x <m_Bossposition.x) ? TRUE : FALSE;

	int handle = ImageManager::GetInstance().Get(imageName);
	DrawRectRotaGraph(drawX, drawY,
		frameX * frameW, frameY * frameH, frameW, frameH,
		scale, 0.0, handle, TRUE, isTurn);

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
	m_bssFlinching.Start();   //ダッシュが当たったら怯ませる
    
}
int Boss::GetLastHitDash() {
	return m_lastHitDash;
}
bool Boss::IsFlinching() {
	return m_bssFlinching.IsStaggering();
}