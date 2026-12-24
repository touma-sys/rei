/**
 * @file   Boss.cpp
 *
 * @brief  ボス本体（初期化・更新・体力・行動の窓口）に関するソースファイル
 *         見た目・形態・分身・大技は BossPhaseAndRender.cpp にある
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Boss.h"
#include <cmath>   // 弾を回す（第3形態）
#include "Game/Game/Common/Screen.h"   // 画面の外に出ない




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
	m_BossHP = GetMaxHP();
	m_isRushing = false;
	m_animState = -1;   // 次の Update() で待機のアニメーションから始まる
	m_ai.Initialize();
	m_fallSpeed = 0.0f;
	m_clones.Clear();
	m_ultState = ULT_NONE;
	m_ultTime = 0.0f;
	m_ultHitPending = false;
	m_warpTimer = 0.0f;
	m_appearTimer = 0.0f;
	m_shockTimer = 0.0f;
	m_hasBurst = false;
	m_phaseBurstPending = false;
	m_burstTimer = 0.0f;
	m_nameTimer = 0.0f;
	m_nextTitleName = nullptr;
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
	m_fakeBullets.Update(elapsedTime);   // 偽物の弾
	m_minions.Update(elapsedTime, m_playerPosition, groundY);

	// 怯み中・倒れたあと・形態の切りかわり中は、技の途中で出していた表示を全部消す
	if (IsFlinching() || !m_isAlive || IsChangingPhase()) {
		HideSign();               // ワープの予兆（黄色い丸）
		SetCharging(false);       // 弾幕の予兆（青く光る）
		SetSummonCircle(false);   // 召喚陣
		SetRushing(false);        // 突撃
	}

	// 倒れた・形態の切りかわり中は、分身と大技を消す
	if (!m_isAlive || IsChangingPhase()) {
		m_clones.Clear();
		m_fakeBullets.Clear();
		if (m_ultState != ULT_NONE) {
			SetUltimateState(ULT_NONE);
		}
	}

	m_ultTime += elapsedTime;   // 大技の演出の時間
	if (m_shockTimer > 0.0f) {
		m_shockTimer -= elapsedTime;   // 衝撃波が広がっていく
	}

	// ワープの見た目のタイマー
	if (m_isSign) {
		m_warpTimer += elapsedTime;     // 消えていく
	}
	if (m_appearTimer > 0.0f) {
		m_appearTimer -= elapsedTime;   // 出てくる
	}

	// 形態のタイマーを進める
	m_phase.Update(elapsedTime);
	if (m_phase.IsJustChanged()) {   // 今ちょうど次の形態になったら
		m_BossHP = GetMaxHP();          // 体力を戻す
	}

	// 形態の切りかわり：進み具合が BURST_PROGRESS をこえた瞬間に、ためた力が弾ける
	if (m_phase.IsChanging()) {
		if (!m_hasBurst && m_phase.GetChangeProgress() >= BURST_PROGRESS) {
			m_hasBurst          = true;
			m_phaseBurstPending = true;                          // GameScene に知らせる（画面を揺らす）
			m_burstTimer        = BURST_TIME;
			m_nameTimer         = NAME_TIME;
			m_nextTitleName     = GetTitleNameOf(GetPhase() + 1);   // まだ前の形態なので、次の形態の名前を出す
		}
	}
	else {
		m_hasBurst = false;   // 次の切りかわりのために戻す
	}
	if (m_burstTimer > 0.0f) {
		m_burstTimer -= elapsedTime;
	}
	if (m_nameTimer > 0.0f) {
		m_nameTimer -= elapsedTime;
	}

	// 最後に倒されたら、地面まで落ちる
	UpdateFall(elapsedTime, groundY);

	// アニメーション：今の状態を調べて、変わったら再生し直す → 時間を進める
	UpdateAnimationState();
	m_Animation.Update(elapsedTime);
}



/**　
 * @brief 当たり判定用の四角形を取得する
 *
 * @param なし
 *
 * @return 当たり判定用の四角形
 */
Rect Boss::GetRect() {
	//ボスの当たり判定
	return Rect{ m_Bossposition.x - RADIUS, m_Bossposition.y - RADIUS*2,
		RADIUS * 3, RADIUS * 4 };
}



/**
 * @brief ダメージを受ける（体力が0以下で倒れる）
 *
 * @param[in] damage 受けるダメージ
 *
 * @return なし
 */
void Boss::TakeDamage(int damage) {
	// 形態の切りかわり中（崩れて復活する間・変身する間）は、ダメージを受けない
	if (IsChangingPhase()) {   // 切りかわり中・浮き上がっている途中は、ダメージを受けない
		return;
	}

	m_clones.Clear();   // 本物に当たったら、偽物は全部消える

	m_BossHP -= damage;          // 体力を減らす
	if (m_BossHP <= 0) {         // 体力が0以下になったら
		m_BossHP = 0;
		m_bullets.Clear();       // 弾を全部消す
		m_minions.Clear();       // 雑魚を全部消す

		if (m_phase.IsLastPhase()) {
			m_isAlive = false;   // 最後の形態 → 本当に祓われた
		}
		else {
			m_phase.OnHPZero();  // まだ次の形態がある → 切りかわりを始める
		}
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
	m_Bossposition = ClampToScreen(target);   // 突撃・後ろに下がる・ワープで、画面の外に出ない
}



/**
 * @brief ワープ先を覚える
 *
 * @param[in] target ワープ先の位置
 *
 * @return なし
 */
void Boss::SetWarpTarget(Vector2D target) {
	m_warpTarget = ClampToScreen(target);   // 行き先の魔法陣も、画面の中に出す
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
	m_warpTimer = 0.0f;   // 消える演出を最初から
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
 * @brief 弾を1発撃つ（分身中は偽物からも撃つ。弾の数は、形態ごとのツリーで決める）
 *
 * @param[in] position 撃つ位置
 * @param[in] velocity 速度
 *
 * @return なし
 */
void Boss::FireBullet(Vector2D position, Vector2D velocity) {
	m_bullets.Fire(position, velocity);

	// 分身：偽物の位置からも同じ弾を撃つ（偽物用の入れ物に入れるので、当たっても平気）
	for (int i = 0; i < m_clones.GetCount(); i++) {
		Vector2D clone = m_clones.GetPosition(i);
		Vector2D clonePosition{ position.x + (clone.x - m_Bossposition.x), position.y + (clone.y - m_Bossposition.y) };
		m_fakeBullets.Fire(clonePosition, velocity);
	}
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



/**
 * @brief ダッシュが当たったときの処理（ダッシュの番号を覚えて、怯ませる）
 *
 * @param[in] dashNumber 当たったダッシュの番号
 *
 * @return なし
 */
void Boss::OnHitDash(int dashNumber) {
	m_lastHitDash = dashNumber;
	m_bssFlinching.Start();   // ダッシュが当たったら怯ませる（怯みのアニメーションは UpdateAnimationState() が始める）
}



/**
 * @brief 最後に当たったダッシュの番号を取得する
 *
 * @param なし
 *
 * @return ダッシュの番号
 */
int Boss::GetLastHitDash() {
	return m_lastHitDash;
}



/**
 * @brief 今怯んでいるかを取得する（ツリーのノードが聞く窓口）
 *
 * @param なし
 *
 * @return true：怯み中 / false：怯んでいない
 */
bool Boss::IsFlinching() {
	return m_bssFlinching.IsStaggering();
}



/**
 * @brief 突撃中かを切りかえる（BTRush が呼ぶ）
 *
 * @param[in] isRushing true：突撃中 / false：突撃していない
 *
 * @return なし
 */
void Boss::SetRushing(bool isRushing) {
	m_isRushing = isRushing;
}



/**
 * @brief 弾（偽物の弾も）を全部消す（プレイヤーの必殺技の演出中に GameScene が呼ぶ）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::ClearBullets() {
	m_bullets.Clear();
	m_fakeBullets.Clear();
}



/**
 * @brief 今の体力を取得する
 *
 * @param なし
 *
 * @return 今の体力
 */
int Boss::GetHP() {
	return m_BossHP;
}



/**
 * @brief 1つの形態の体力を取得する
 *
 * @param なし
 *
 * @return 1つの形態の体力
 */
int Boss::GetMaxHP() {
	return MAX_HP_BY_PHASE[GetPhase()-1];
}



/**
 * @brief その形態の始まりから戦う（「この形態から再挑戦」で使う。Initialize のあとに呼ぶ）
 *
 * @param[in] phase 始める形態（1〜3）
 *
 * @return なし
 */
void Boss::StartFromPhase(int phase) {
	m_phase.StartFrom(phase);   // 形態を決める（切りかわりの途中ではない状態）
	m_BossHP = GetMaxHP();          // その形態の体力は満タン
}



/**
 * @brief 出てくる演出を始める（BTWarp が位置を変えたあと・登場演出で呼ぶ）
 *
 * @param[in] time 出てくるのにかかる時間[秒]（省略するとワープの速さ）
 *
 * @return なし
 */
void Boss::StartWarpAppear(float time) {
	m_appearDuration = time;
	m_appearTimer = time;
}



/**
 * @brief 登場演出の間の更新（出てくる演出とアニメーションだけ進める。AI・弾・雑魚は動かさない）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void Boss::UpdateIntro(float elapsedTime) {
	if (m_appearTimer > 0.0f) {
		m_appearTimer -= elapsedTime;   // 出てくる
	}
	UpdateAnimationState();
	m_Animation.Update(elapsedTime);
}



/**
 * @brief 今の形態の二つ名を取得する（HUD に出す。形態が進むと変わる）
 *
 * @param なし
 *
 * @return 二つ名つきの名前
 */
const wchar_t* Boss::GetTitleName() {
	return GetTitleNameOf(GetPhase());
}



/**
 * @brief その形態の二つ名を取得する（切りかわりの演出では、次の形態の名前を出すのに使う）
 *
 * @param[in] phase 形態（1〜3）
 *
 * @return 二つ名つきの名前
 */
const wchar_t* Boss::GetTitleNameOf(int phase) {
	switch (phase) {
	case 1:  return L"屍術師 リッチ";
	case 2:  return L"冥府の屍術師 リッチ";
	default: return L"冥府の王 リッチ";
	}
}



/**
 * @brief 画面の中におさめた位置を返す（左右と上。下は地面に落ちる処理があるのでいらない）
 *
 * @param[in] position おさめたい位置
 *
 * @return 画面の中におさめた位置
 */
Vector2D Boss::ClampToScreen(Vector2D position) {
	if (position.x < SCREEN_MARGIN_X) {
		position.x = SCREEN_MARGIN_X;
	}
	if (position.x > Screen::WIDTH - SCREEN_MARGIN_X) {
		position.x = Screen::WIDTH - SCREEN_MARGIN_X;
	}
	if (position.y < SCREEN_MARGIN_TOP) {
		position.y = SCREEN_MARGIN_TOP;
	}
	return position;
}
