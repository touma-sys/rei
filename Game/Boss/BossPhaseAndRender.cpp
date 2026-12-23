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
#include <cwchar>               // 文字の長さ（wcslen）
#include "Game/System/FontManager.h"   // 大技の文字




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
	/*if (m_isAlive && !m_clones.IsActive()) {
		if (IsFlinching()) {
			DrawString((int)m_Bossposition.x - 70, (int)m_Bossposition.y - 90, L"怯み中", GetColor(255, 255, 0));
		}
	}*/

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

	// 形態の切りかわり：力をためている間は、小きざみに震えて白く点滅する
	bool  isGathering = m_phase.IsChanging() && m_phase.GetChangeProgress() < BURST_PROGRESS;
	float gather = 0.0f;   // ためている進み具合（0.0 → 1.0）
	if (isGathering) {
		gather = m_phase.GetChangeProgress() / BURST_PROGRESS;
		drawX += (int)(std::sin(gather * 90.0f) * (2.0f + 4.0f * gather));   // だんだん強く震える
	}
	int drawY = (int)(m_Bossposition.y + m_radius - footY * scale);
	int isTurn = (m_playerPosition.x < m_Bossposition.x) ? TRUE : FALSE;   // 元の絵は右向きなので、プレイヤーが左にいるときだけ反転

	// ワープ：消えるときは細く・透明に、出てくるときはその逆
	float bodyScaleX = 1.0f;   // 横の倍率
	float bodyScaleY = 1.0f;   // 縦の倍率
	float bodyAlpha  = 1.0f;   // 濃さ（1.0＝ふつう、0.0＝見えない）
	if (m_isSign) {
		float p = m_warpTimer / WARP_VANISH_TIME;   // 0.0 → 1.0（消える進み具合）
		if (p > 1.0f) p = 1.0f;
		float e = p * p;                            // 最初はゆっくり、最後に一気に
		bodyScaleX = 1.0f - 0.9f * e;               // 細くなる
		bodyScaleY = 1.0f + 0.3f * e;               // 縦に伸びる
		bodyAlpha  = 1.0f - e;                      // 透けていく
	}
	else if (m_appearTimer > 0.0f) {
		float p = 1.0f - m_appearTimer / m_appearDuration;   // 0.0 → 1.0（出てくる進み具合）
		float e = 1.0f - (1.0f - p) * (1.0f - p);           // 最初に一気に、最後はゆっくり
		bodyScaleX = 0.1f + 0.9f * e;
		bodyScaleY = 1.3f - 0.3f * e;
		bodyAlpha  = e;
	}

	if (bodyScaleX == 1.0f && bodyScaleY == 1.0f) {
		// ふだん
		DrawRectRotaGraph(drawX, drawY,
			frameX * frameW, frameY * frameH, frameW, frameH,
			scale, 0.0, handle, TRUE, isTurn);

		// 力をためている間：同じ絵を加算でもう1回重ねて、白く光らせる（点滅）
		if (isGathering) {
			int flash = (int)((0.5f + 0.5f * std::sin(gather * 40.0f)) * (80.0f + 120.0f * gather));
			SetDrawBlendMode(DX_BLENDMODE_ADD, flash);
			DrawRectRotaGraph(drawX, drawY,
				frameX * frameW, frameY * frameH, frameW, frameH,
				scale, 0.0, handle, TRUE, isTurn);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}
	else {
		// ワープ中：横と縦を別々の倍率で描く。足元の位置が動かないように、縦に伸びた分だけ上にずらす
		int warpDrawY = drawY - (int)(footY * scale * (bodyScaleY - 1.0f));
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * bodyAlpha));
		DrawRectRotaGraph3(drawX, warpDrawY,
			frameX * frameW, frameY * frameH, frameW, frameH,
			frameW / 2, frameH / 2, scale * bodyScaleX, scale * bodyScaleY, 0.0, handle, TRUE, isTurn);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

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

	//// デバッグ表示：当たり判定の枠
	//Rect hit = GetRect();
	//DrawBox((int)hit.x, (int)hit.y, (int)(hit.x + hit.width), (int)(hit.y + hit.height), GetColor(255, 0, 0), FALSE);

	// ワープの光（消える柱・行き先の魔法陣・出てきたときの輪）
	RenderWarpEffect();

	// 形態の切りかわりの演出（集まる光・弾ける輪・白い光・新しい二つ名）
	RenderPhaseChangeEffect();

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
		RenderUltimateText();   // 技名・警告・「ここへ！」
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

	// ===== 大技の衝撃波：ボスから黒紫の輪が、画面の外まで一気に広がる =====
	if (m_shockTimer > 0.0f) {
		float p = 1.0f - m_shockTimer / SHOCK_TIME;   // 0.0（放った瞬間）→ 1.0（画面の外）
		p = 1.0f - (1.0f - p) * (1.0f - p);          // 最初に一気に広がって、だんだんゆっくり
		float radius = 40.0f + 1500.0f * p;           // 1500：画面の対角線（約1470）より大きく
		float width  = 70.0f * (1.0f - p) + 8.0f;     // 輪の太さ（広がるほど細くなる）
		int   alpha  = (int)(255.0f * (1.0f - p));
		float cx = m_Bossposition.x;
		float cy = m_Bossposition.y;
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha * 2 / 3);
		DrawCircleAA(cx, cy, radius - width * 0.5f, 96, GetColor(40, 0, 60), FALSE, width);         // 内側の黒紫の帯
		SetDrawBlendMode(DX_BLENDMODE_ADD, alpha);
		DrawCircleAA(cx, cy, radius, 96, GetColor(190, 110, 255), FALSE, width * 0.4f);             // 光る紫
		DrawCircleAA(cx, cy, radius + width * 0.3f, 96, GetColor(255, 240, 255), FALSE, 3.0f);      // いちばん外の白いふち
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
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
		state = ANIM_SUMMON;   // 形態の切りかわり中：杖を掲げて力をためる（倒れる絵は、負けたように見えるので使わない）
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
	// 最後に倒されたとき：重力で地面まで落ちる（形態の切りかわりでは落ちずに、その場で力をためる）
	if (!m_isAlive) {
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
	m_shockTimer = SHOCK_TIME;   // 衝撃波を広げ始める
}



/**
 * @brief 大技の溜め中の文字を描く（画面の上に技名と警告、安全地帯の上に「ここへ！」と矢印）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::RenderUltimateText() {
	const wchar_t* name    = L"冥府の門";
	const wchar_t* warning = L"安全地帯へ逃げろ！";
	const wchar_t* here    = L"ここへ！";
	const wchar_t* arrow   = L"▼";
	int nameFont = FontManager::GetInstance().Get(72, 8);
	int subFont  = FontManager::GetInstance().Get(30, 4);

	// ふわっと出てくる（0.4秒で濃くなる）
	float fade = m_ultTime / 0.4f;
	if (fade > 1.0f) {
		fade = 1.0f;
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * fade));

	// 技名（画面の真ん中・影つき）
	int nameW = GetDrawStringWidthToHandle(name, (int)wcslen(name), nameFont);
	int nameX = Screen::CENTER_X - nameW / 2;
	DrawStringToHandle(nameX + 4, 154, name, GetColor(0, 0, 0), nameFont);
	DrawStringToHandle(nameX, 150, name, GetColor(200, 120, 255), nameFont);

	// 警告（赤と白で点滅）
	bool isRed = ((int)(m_ultTime * 4.0f) % 2 == 0);
	int warningW = GetDrawStringWidthToHandle(warning, (int)wcslen(warning), subFont);
	DrawStringToHandle(Screen::CENTER_X - warningW / 2, 240, warning,
		isRed ? GetColor(255, 80, 80) : GetColor(255, 255, 255), subFont);

	// 安全地帯の上に「ここへ！」と矢印（上下にゆれる）
	int bob = (int)(std::sin(m_ultTime * 8.0f) * 8.0f);
	int hereW  = GetDrawStringWidthToHandle(here, (int)wcslen(here), subFont);
	int arrowW = GetDrawStringWidthToHandle(arrow, (int)wcslen(arrow), subFont);
	int hereY  = (int)(SAFE_Y - SAFE_RADIUS) - 80 + bob;
	DrawStringToHandle((int)SAFE_X - hereW / 2, hereY, here, GetColor(150, 230, 255), subFont);
	DrawStringToHandle((int)SAFE_X - arrowW / 2, hereY + 36, arrow, GetColor(150, 230, 255), subFont);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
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



/**
 * @brief ワープの光を描く（加算で光らせる）
 *
 *   消える途中：ボスの位置に紫の光の柱が立ち、光の粒が上へ昇っていく
 *   行き先：回る魔法陣（プレイヤーへの予兆。だんだん明るくなる）
 *   出てきたとき：広がって消える光の輪
 *
 * @param なし
 *
 * @return なし
 */
void Boss::RenderWarpEffect() {
	const unsigned int purple = GetColor(190, 110, 255);
	const unsigned int white  = GetColor(255, 240, 255);

	if (m_isSign) {
		float p = m_warpTimer / WARP_VANISH_TIME;   // 0.0 → 1.0
		if (p > 1.0f) p = 1.0f;
		float cx = m_Bossposition.x;
		float cy = m_Bossposition.y;

		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(200.0f * p));
		// 光の柱（だんだん細く明るくなる）
		DrawOvalAA(cx, cy, 50.0f * (1.0f - p) + 8.0f, 120.0f, 32, purple, TRUE);
		DrawOvalAA(cx, cy, 20.0f * (1.0f - p) + 3.0f, 100.0f, 32, white, TRUE);
		// 昇っていく光の粒（時間で位置を計算するので、粒を覚えておく変数はいらない）
		for (int i = 0; i < 12; i++) {
			float t = std::fmod(m_warpTimer * 1.5f + i * 0.083f, 1.0f);   // 0.0 → 1.0 をくり返す
			float x = cx + std::sin(i * 2.1f) * 45.0f * (1.0f - p);
			float y = cy + 60.0f - t * 170.0f;
			DrawCircleAA(x, y, 3.0f, 12, white, TRUE);
		}

		// 行き先の魔法陣（回る点の輪＋真ん中の光。プレイヤーが逃げる場所を決められるように、はっきり出す）
		float tx = m_warpTarget.x;
		float ty = m_warpTarget.y;
		float ring = RADIUS + 20.0f;
		SetDrawBlendMode(DX_BLENDMODE_ADD, 120 + (int)(135.0f * p));
		DrawCircleAA(tx, ty, ring, 48, purple, FALSE, 3.0f);
		DrawCircleAA(tx, ty, ring * 0.6f, 48, purple, FALSE, 2.0f);
		for (int i = 0; i < 8; i++) {
			float angle = m_warpTimer * 3.0f + i * DX_PI_F / 4.0f;   // 回る
			DrawCircleAA(tx + std::cos(angle) * ring, ty + std::sin(angle) * ring, 5.0f, 12, white, TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(160.0f * p));
		DrawCircleAA(tx, ty, ring * 0.6f * p, 32, purple, TRUE);   // 真ん中の光がふくらむ
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	if (m_appearTimer > 0.0f) {
		float p = 1.0f - m_appearTimer / m_appearDuration;   // 0.0 → 1.0
		float cx = m_Bossposition.x;
		float cy = m_Bossposition.y;
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * (1.0f - p)));
		DrawCircleAA(cx, cy, 30.0f + 110.0f * p, 48, purple, FALSE, 6.0f * (1.0f - p) + 1.0f);   // 広がる輪
		DrawCircleAA(cx, cy, 60.0f * (1.0f - p), 32, white, TRUE);                                 // 真ん中の光
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}



/**
 * @brief 形態の切りかわりで力が弾けたかを取得する（1回受け取ったら消える）
 *
 * @param なし
 *
 * @return true：今弾けた / false：弾けていない
 */
bool Boss::ConsumePhaseBurst() {
	bool result = m_phaseBurstPending;
	m_phaseBurstPending = false;
	return result;
}



/**
 * @brief 形態の切りかわりの演出を描く（加算で光らせる）
 *
 *   ためている間：まわりから光の粒がボスに吸いこまれ、ボスのまわりの光がふくらむ
 *   弾けたとき：光の輪が広がり、画面が一瞬白く光る
 *   弾けたあと：次の形態の二つ名が、画面の真ん中に出て消える
 *
 * @param なし
 *
 * @return なし
 */
void Boss::RenderPhaseChangeEffect() {
	const unsigned int purple = GetColor(190, 110, 255);
	const unsigned int white  = GetColor(255, 240, 255);
	float cx = m_Bossposition.x;
	float cy = m_Bossposition.y;

	// ===== ためている間：光の粒が吸いこまれる =====
	if (m_phase.IsChanging()) {
		float p = m_phase.GetChangeProgress();
		if (p >= GATHER_START && p < BURST_PROGRESS) {
			float g = (p - GATHER_START) / (BURST_PROGRESS - GATHER_START);   // 0.0 → 1.0（集まる進み具合）

			SetDrawBlendMode(DX_BLENDMODE_ADD, 220);
			for (int i = 0; i < 24; i++) {
				// t：0.0（遠く）→ 1.0（ボスの真ん中）をくり返す。粒ごとにずらして、次々に吸いこまれるように見せる
				float t = std::fmod(g * 3.0f + i / 24.0f, 1.0f);
				float angle = i * 2.4f;                    // 粒ごとに方向をばらばらにする
				float r = 220.0f * (1.0f - t) + 10.0f;     // 真ん中に近づく
				float x = cx + std::cos(angle) * r;
				float y = cy + std::sin(angle) * r;
				DrawCircleAA(x, y, 2.0f + 2.5f * t, 12, (i % 3 == 0) ? white : purple, TRUE);
			}

			// ボスのまわりの光（だんだんふくらむ）
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(140.0f * g));
			DrawCircleAA(cx, cy, 30.0f + 60.0f * g, 48, purple, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(200.0f * g));
			DrawCircleAA(cx, cy, 15.0f + 25.0f * g, 32, white, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}

	// ===== 弾けたとき：光の輪が広がる・画面が一瞬白く光る =====
	if (m_burstTimer > 0.0f) {
		float q = 1.0f - m_burstTimer / BURST_TIME;   // 0.0（弾けた瞬間）→ 1.0
		float e = 1.0f - (1.0f - q) * (1.0f - q);    // 最初に一気に広がって、だんだんゆっくり

		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * (1.0f - q)));
		DrawCircleAA(cx, cy, 40.0f + 500.0f * e, 96, purple, FALSE, 10.0f * (1.0f - q) + 2.0f);
		DrawCircleAA(cx, cy, 30.0f + 460.0f * e, 96, white, FALSE, 3.0f);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		if (q < 0.4f) {   // 最初の少しだけ、画面全体が白く光る
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(200.0f * (1.0f - q / 0.4f)));
			DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(255, 255, 255), TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}

	// ===== 弾けたあと：次の形態の二つ名 =====
	if (m_nameTimer > 0.0f && m_nextTitleName != nullptr) {
		float elapsed = NAME_TIME - m_nameTimer;   // 出てからの時間
		float alpha = 1.0f;
		if (elapsed < 0.2f) {
			alpha = elapsed / 0.2f;                // 0.2秒でふわっと出る
		}
		if (m_nameTimer < 0.5f) {
			alpha = m_nameTimer / 0.5f;            // 最後の0.5秒で消える
		}

		int font = FontManager::GetInstance().Get(56, 8);
		int nameW = GetDrawStringWidthToHandle(m_nextTitleName, (int)wcslen(m_nextTitleName), font);
		int nameX = Screen::CENTER_X - nameW / 2;
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * alpha));
		DrawStringToHandle(nameX + 4, 184, m_nextTitleName, GetColor(0, 0, 0), font);          // 影
		DrawStringToHandle(nameX, 180, m_nextTitleName, GetColor(220, 170, 255), font);        // 文字
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}
