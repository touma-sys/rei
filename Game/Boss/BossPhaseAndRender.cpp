/**
 * @file   BossPhaseAndRender.cpp
 *
 * @brief  ボス本体の続き（見た目・アニメーション・形態の切りかわり・分身・大技）に関するソースファイル
 *         Boss クラスの関数を、Boss.cpp と2つのファイルに分けて書いている
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Boss.h"
#include "Game/Game/Screen.h"   // 大技で画面全体を暗くする
#include <cmath>                // 点滅




// メンバ関数の定義 =======================================================
/**
 * @brief 描画処理（弾・雑魚・体力・召喚陣・本体・分身・ワープの予兆・大技の演出）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::Render() {
	// 弾と雑魚（ボスが倒れても残るので、先に描く）
	m_bullets.Render();
	m_minions.Render();

	// 偽物の弾（少し透けて描く。当たり判定はない）
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 100);
	m_fakeBullets.Render();
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// デバッグ表示（生きている間だけ。分身中は本物が分かってしまうので出さない）
	// 体力は、画面の上の体力バー（GameHUD）に出すようにした
	if (m_isAlive && !m_clones.IsActive()) {
		if (IsFlinching()) {
			DrawString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 90, L"怯み中", GetColor(255, 255, 0));
		}
	}

	// 召喚陣（地面に描く）
	if (m_isSummonCircle) {
		constexpr double SUMMON_SCALE = 0.07;   // summon.png（2932x766）を横約205pxにする
		int summonHandle = ImageManager::GetInstance().Get(L"summon");
		DrawRotaGraph((int)m_Bossposition.x, 600, SUMMON_SCALE, 0.0, summonHandle, TRUE);
	}

	// ===== 画像の描画 =====
	// boss_8x4.png（攻撃のシート）横8コマ×縦4段：1段目＝待機、2段目＝召喚、3段目＝弾幕、4段目＝突撃
	// boss2_8x3.png（状態のシート）横8コマ×縦3段：1段目＝怯み、2段目＝ワープ、3段目＝撃破
	// どちらも、前の4コマの間に中割りのコマを足したもの。1コマ256x256・足元の位置もそろえてある
	const int   frameW = 256;        // 1コマの幅
	const int   frameH = 256;        // 1コマの高さ
	const float scale = 0.93f;       // 縮小率（コマの中のリッチの背は約166px → 約155pxにする）
	const float footY = 130.0f;      // コマの中心から足元までの距離

	// 怯み・ワープ・撃破は boss2.png、それ以外は boss.png
	const wchar_t* imageName = L"boss";
	if (m_animState == ANIM_FLINCH || m_animState == ANIM_WARP || m_animState == ANIM_DEFEAT) {
		imageName = L"boss2";
	}
	if (m_animState == ANIM_PURIFY) {
		imageName = L"boss_purify";   // 最後に倒されたとき：浄化されて消える（横16コマ・1段だけ）
	}
	int frameX = m_Animation.GetFrame();   // 何コマ目か（横）
	int frameY = m_Animation.GetRow();     // 何段目か（縦）
	int handle = ImageManager::GetInstance().Get(imageName);

	// 最後の形態は、赤っぽく光る（本体も分身も）
	if (GetPhase() >= BossPhase::LAST_PHASE && m_animState != ANIM_PURIFY) {   // 浄化の光は赤くしない
		SetDrawBright(255, 110, 110);
	}

	// 本体：横は今の位置、縦は足元が m_radius の下に来るように
	int drawX = (int)m_Bossposition.x;
	int drawY = (int)(m_Bossposition.y + m_radius - footY * scale);
	int isTurn = (m_playerPosition.x < m_Bossposition.x) ? TRUE : FALSE;   // 元の絵は右向きなので、プレイヤーが左にいるときだけ反転
	DrawRectRotaGraph(drawX, drawY,
		frameX * frameW, frameY * frameH, frameW, frameH,
		scale, 0.0, handle, TRUE, isTurn);

	// 分身（偽物）：本物と同じ絵を、少し透けて描く
	if (m_clones.IsActive()) {
		SetDrawBlendMode(DX_BLENDMODE_ALPHA,255);
		for (int i = 0; i < m_clones.GetCount(); i++) {
			Vector2D clone = m_clones.GetPosition(i);
			int cloneDrawY = (int)(clone.y + m_radius - footY * scale);
			int cloneTurn = (m_playerPosition.x < clone.x) ? TRUE : FALSE;
			DrawRectRotaGraph((int)clone.x, cloneDrawY,
				frameX * frameW, frameY * frameH, frameW, frameH,
				scale, 0.0, handle, TRUE, cloneTurn);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	SetDrawBright(255, 255, 255);   // 色を元に戻す

	// デバッグ表示：当たり判定の枠
	Rect hit = GetRect();
	DrawBox((int)hit.x, (int)hit.y, (int)(hit.x + hit.width), (int)(hit.y + hit.height), GetColor(255, 0, 0), FALSE);

	// ワープの予兆
	if (m_isSign) {
		DrawCircle((int)m_warpTarget.x, (int)m_warpTarget.y, (int)RADIUS + 20, GetColor(255, 255, 0), TRUE);
	}

	// ===== 大技の演出（画面全体） =====
	if (m_ultState == ULT_CHARGE) {
		// 画面を暗くして、安全地帯を点滅させる
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 120);
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(0, 0, 0), TRUE);
		int pulse = 80 + (int)(60.0f * std::sin(m_ultTime * 10.0f));
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, pulse);
		DrawCircle((int)SAFE_X, (int)SAFE_Y, (int)SAFE_RADIUS, GetColor(120, 220, 255), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		DrawCircle((int)SAFE_X, (int)SAFE_Y, (int)SAFE_RADIUS, GetColor(120, 220, 255), FALSE, 3);
	}
	else if (m_ultState == ULT_FLASH) {
		// 画面が真っ白に光って、だんだん消える
		float rate = 1.0f - m_ultTime / ULT_FLASH_TIME;
		if (rate < 0.0f) {
			rate = 0.0f;
		}
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * rate));
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(255, 255, 255), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		DrawCircle((int)SAFE_X, (int)SAFE_Y, (int)SAFE_RADIUS, GetColor(120, 220, 255), FALSE, 3);
	}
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
	if (!m_isAlive) {
		state = ANIM_PURIFY;   // 最後に倒された：浄化されて消える
	}
	else if (m_phase.IsChanging()) {
		state = ANIM_DEFEAT;   // 形態の切りかわり中（崩れる → あとで復活する）
	}
	else if (m_ultState == ULT_CHARGE || m_ultState == ULT_FLASH) {
		state = ANIM_SUMMON;   // 大技の溜め：杖を掲げる
	}
	else if (m_ultState == ULT_TIRED) {
		state = ANIM_FLINCH;   // 大技のあと：疲れて止まる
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
	// 8コマになったので、1コマの時間を前の半分にして、全体の長さは前と同じにしている
	case ANIM_IDLE:    m_Animation.Play(0, 8, 0.100f, true);  break;   // boss_8x4.png  1段目：待機（くり返す）
	case ANIM_SUMMON:  m_Animation.Play(1, 8, 0.125f, false); break;   // boss_8x4.png  2段目：召喚（1回だけ・約1秒）
	case ANIM_BARRAGE: m_Animation.Play(2, 8, 0.125f, false); break;   // boss_8x4.png  3段目：弾幕（1回だけ・予兆の1秒）
	case ANIM_RUSH:    m_Animation.Play(3, 8, 0.050f, true);  break;   // boss_8x4.png  4段目：突撃（くり返す）
	case ANIM_FLINCH:  m_Animation.Play(0, 8, 0.075f, false); break;   // boss2_8x3.png 1段目：怯み（1回だけ）
	case ANIM_WARP:    m_Animation.Play(1, 8, 0.100f, false); break;   // boss2_8x3.png 2段目：ワープ（1回だけ・予兆の0.8秒）
	case ANIM_DEFEAT:  m_Animation.Play(2, 8, 0.100f, false); break;   // boss2_8x3.png 3段目：撃破（1回だけ）
	case ANIM_PURIFY:  m_Animation.Play(0, 16, 0.100f, false); break;  // boss_purify_16x1.png：浄化（1回だけ・1.6秒）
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



/**
 * @brief 分身（偽物）を出す（第2形態からだけ。BTSpawnClones が呼ぶ）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::SpawnClones() {
	if (GetPhase() >= 2) {
		m_clones.Spawn(m_Bossposition);
	}
}



/**
 * @brief 大技を使えるかを取得する（最後の形態で、体力が ULT_HP 以下）
 *
 * @param なし
 *
 * @return true：使える / false：使えない
 */
bool Boss::CanUseUltimate() {
	return m_isAlive
		&& !IsChangingPhase()
		&& GetPhase() >= BossPhase::LAST_PHASE
		&& m_BossHP <= ULT_HP;
}



/**
 * @brief 大技の段階を切りかえる（溜めに入るときは、分身と偽物の弾を消す）
 *
 * @param[in] state ULT_NONE / ULT_CHARGE / ULT_FLASH / ULT_TIRED
 *
 * @return なし
 */
void Boss::SetUltimateState(int state) {
	m_ultState = state;
	m_ultTime = 0.0f;
	if (state == ULT_CHARGE) {
		m_clones.Clear();
		m_fakeBullets.Clear();
	}
}



/**
 * @brief 全画面攻撃を出す（GameScene が ConsumeUltimateHit() で受け取る）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::FireUltimate() {
	m_ultHitPending = true;
}



/**
 * @brief 全画面攻撃が出たかを取得する（1回受け取ったら消える）
 *
 * @param なし
 *
 * @return true：今出た / false：出ていない
 */
bool Boss::ConsumeUltimateHit() {
	bool result = m_ultHitPending;
	m_ultHitPending = false;
	return result;
}



/**
 * @brief その位置が安全地帯の中かを取得する
 *
 * @param[in] position 調べる位置
 *
 * @return true：安全地帯の中 / false：外
 */
bool Boss::IsInSafeZone(Vector2D position) {
	float dx = position.x - SAFE_X;
	float dy = position.y - SAFE_Y;
	return dx * dx + dy * dy <= SAFE_RADIUS * SAFE_RADIUS;
}
