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
	m_isRushing = false;
	m_animState = -1;   // 次の Update() で待機のアニメーションから始まる
	m_ai.Initialize();
	m_fallSpeed = 0.0f;
	m_isRising = false;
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

	// 怯み中・倒れたあと・形態の切りかわり中は、技の途中で出していた表示を全部消す
	if (IsFlinching() || !m_isAlive || IsChangingPhase()) {
		HideSign();               // ワープの予兆（黄色い丸）
		SetCharging(false);       // 弾幕の予兆（青く光る）
		SetSummonCircle(false);   // 召喚陣
		SetRushing(false);        // 突撃
	}

	// 形態のタイマーを進める
	m_phase.Update(elapsedTime);
	if (m_phase.IsJustChanged()) {   // 今ちょうど次の形態になったら
		m_BossHP = MAX_HP;           // 体力を戻す
		m_isRising = true;           // 元の高さまで浮き上がり始める
	}

	// 倒れた・崩れている間は地面に落ちる／復活したら元の高さまで浮き上がる
	UpdateFallAndRise(elapsedTime, groundY);

	// アニメーション：今の状態を調べて、変わったら再生し直す → 時間を進める
	UpdateAnimationState();
	m_Animation.Update(elapsedTime);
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

	// 体力とデバッグ表示（生きている間だけ）
	if (m_isAlive) {
		if (IsFlinching()) {
			DrawString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 90, L"怯み中", GetColor(255, 255, 0));
		}
		DrawFormatString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 70, GetColor(255, 255, 255), L"%d", m_BossHP);
	}

	// 召喚陣（本体の後ろ、ボスの足元に描く）
	if (m_isSummonCircle) {
		constexpr double SUMMON_SCALE = 0.07;   // summon.png（2932x766）を横約235pxにする
		//int footY = (int)(m_Bossposition.y + m_radius);   // ボスの足元の高さ
		int summonHandle = ImageManager::GetInstance().Get(L"summon");
		DrawRotaGraph((int)m_Bossposition.x, 600, SUMMON_SCALE, 0.0, summonHandle, TRUE);
	}

	// ===== 画像の描画 =====
	// boss.png（攻撃のシート）横4コマ×縦4段：1段目＝待機、2段目＝召喚、3段目＝弾幕、4段目＝突撃
	// boss2.png（状態のシート）横4コマ×縦3段：1段目＝怯み、2段目＝ワープ、3段目＝撃破
	// boss.png も boss2.png も、1コマ256x256・足元の位置もそろえてある
	const int   frameW = 256;        // 1コマの幅
	const int   frameH = 256;        // 1コマの高さ
	const float scale = 0.93f;       // 縮小率（コマの中のリッチの背は約166px → 約155pxにする）
	const float footY = 130.0f;      // コマの中心から足元までの距離（足元はコマの上から244px）

	// 怯み・ワープ・撃破は boss2.png、それ以外は boss.png
	const wchar_t* imageName = L"boss";
	if (m_animState == ANIM_FLINCH || m_animState == ANIM_WARP || m_animState == ANIM_DEFEAT) {
		imageName = L"boss2";
	}
	int frameX = m_Animation.GetFrame();   // 何コマ目か（横）
	int frameY = m_Animation.GetRow();     // 何段目か（縦）

	// 描く場所（画像の中心）：横は今の丸の中心、縦は足元が地面に付くように
	int drawX = (int)m_Bossposition.x;
	int drawY = (int)(m_Bossposition.y + m_radius - footY * scale);

	// 元の絵は右向きなので、プレイヤーが左にいるときだけ左右反転する
	int isTurn = (m_playerPosition.x < m_Bossposition.x) ? TRUE : FALSE;

	int handle = ImageManager::GetInstance().Get(imageName);
	DrawRectRotaGraph(drawX, drawY,
		frameX * frameW, frameY * frameH, frameW, frameH,
		scale, 0.0, handle, TRUE, isTurn);
	// デバッグ表示：当たり判定の枠
	Rect hit = GetRect();
	DrawBox((int)hit.x, (int)hit.y, (int)(hit.x + hit.width), (int)(hit.y + hit.height), GetColor(255, 0, 0), FALSE);	// ワープの予兆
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

	m_BossHP -= damage;          // 体力を減らす
	if (m_BossHP <= 0) {         // 体力が0以下になったら
		m_BossHP = 0;
		m_bullets.Clear();       // 弾を全部消す
		m_minions.Clear();       // 雑魚を全部消す

		if (m_phase.IsLastPhase()) {
			m_isAlive = false;   // 最後の形態 → 本当に祓われた
		}
		else {
			m_floatY = m_Bossposition.y;   // 浮き上がって戻る高さをメモしておく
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
 * @brief 今の状態を調べて、変わったらアニメーションを再生し直す
 *
 * @param なし
 *
 * @return なし
 */
void Boss::UpdateAnimationState() {
	// 今の状態を決める（上ほど優先）
	int state = ANIM_IDLE;
	if (!m_isAlive || m_phase.IsChanging()) {
		state = ANIM_DEFEAT;   // 倒れた・形態の切りかわり中（崩れる）
	}
	else if (IsFlinching()) {
		state = ANIM_FLINCH;
	}
	else if (m_isSign) {
		state = ANIM_WARP;
	}
	else if (m_isSummonCircle) {
		state = ANIM_SUMMON;
	}
	else if (m_isCharging) {
		state = ANIM_BARRAGE;
	}
	else if (m_isRushing) {
		state = ANIM_RUSH;
	}

	// 状態が変わったときだけ、最初から再生する
	// （毎フレーム Play() すると、ずっと1コマ目から進まなくなる）
	if (state == m_animState) {
		return;
	}
	m_animState = state;

	switch (state) {
	case ANIM_IDLE:    m_Animation.Play(0, 4, 0.20f, true);  break;   // boss.png  1段目：待機（くり返す）
	case ANIM_SUMMON:  m_Animation.Play(1, 4, 0.25f, false); break;   // boss.png  2段目：召喚（1回だけ・約1秒）
	case ANIM_BARRAGE: m_Animation.Play(2, 4, 0.25f, false); break;   // boss.png  3段目：弾幕（1回だけ・予兆の1秒）
	case ANIM_RUSH:    m_Animation.Play(3, 4, 0.10f, true);  break;   // boss.png  4段目：突撃（くり返す）
	case ANIM_FLINCH:  m_Animation.Play(0, 4, 0.15f, false); break;   // boss2.png 1段目：怯み（1回だけ）
	case ANIM_WARP:    m_Animation.Play(1, 4, 0.20f, false); break;   // boss2.png 2段目：ワープ（1回だけ・予兆の0.8秒）
	case ANIM_DEFEAT:  m_Animation.Play(2, 4, 0.20f, false); break;   // boss2.png 3段目：撃破（1回だけ）
	}
}
/**
 * @brief 今、形態が切りかわっている途中かを取得する（ツリーのノードが聞く窓口）
 *
 * @param なし
 *
 * @return true：切りかわり中 / false：切りかわり中ではない
 */
bool Boss::IsChangingPhase() {
	return m_phase.IsChanging()||m_isRising;
}
/**
 * @brief 今何形態目かを取得する（ツリーのノードが聞く窓口）
 *
 * @param なし
 *
 * @return 形態の番号（1〜3）
 */
int Boss::GetPhase() {
	return m_phase.GetPhase();
}
/**
 * @brief 倒れた・崩れている間は地面まで落ちる／復活したら元の高さまで浮き上がる
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 * @param[in] groundY     地面の高さ
 *
 * @return なし
 */
void Boss::UpdateFallAndRise(float elapsedTime, float groundY) {
	// 倒れた・崩れている間：重力で地面まで落ちる
	if (!m_isAlive || m_phase.IsChanging()) {
		m_fallSpeed += FALL_GRAVITY * elapsedTime;       // だんだん速くなる
		m_Bossposition.y += m_fallSpeed * elapsedTime;

		float footY = m_Bossposition.y + m_radius;       // 足元の高さ
		if (footY > groundY) {                           // 地面より下に行ったら
			m_Bossposition.y = groundY - m_radius;       // 地面の上に止める
			m_fallSpeed = 0.0f;
		}
		return;
	}

	// 復活したあと：元の高さまで浮き上がる
	if (m_isRising) {
		m_Bossposition.y -= RISE_SPEED * elapsedTime;
		if (m_Bossposition.y <= m_floatY) {              // 元の高さに着いたら
			m_Bossposition.y = m_floatY;
			m_isRising = false;
		}
	}
}