/**
 * @file   BossDefeat.cpp
 *
 * @brief  ボスを倒したときの演出（止まる → スロー → 弾ける → 光の柱 →「祓い完了」）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/23
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/Direction/BossDefeat.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/FontManager.h"
#include <cmath>    // sin・fmod
#include <cwchar>   // wcslen




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
BossDefeat::BossDefeat()
	: m_timer{ 0.0f }
	, m_hasBurst{ false }
	, m_burstPending{ false }
{
}



/**
 * @brief 演出を最初から始める（ボスを倒した瞬間に呼ぶ）
 *
 * @param なし
 *
 * @return なし
 */
void BossDefeat::Start() {
	m_timer = 0.0f;
	m_hasBurst = false;
	m_burstPending = false;
}



/**
 * @brief 更新処理（時間を進めて、弾ける瞬間に合図を出す）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void BossDefeat::Update(float elapsedTime) {
	m_timer += elapsedTime;

	// 弾ける瞬間
	if (!m_hasBurst && m_timer >= BURST_TIME) {
		m_hasBurst = true;
		m_burstPending = true;
	}
}



/**
 * @brief ボスの後ろに描くもの（止まっている・スローの間だけ、画面を少し暗くする）
 *
 * @param なし
 *
 * @return なし
 */
void BossDefeat::RenderBack() {
	float dark = Rate(m_timer, 0.0f, 0.1f) * (1.0f - Rate(m_timer, BURST_TIME, 0.4f));
	if (dark > 0.0f) {
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(110.0f * dark));
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}



/**
 * @brief ボスの上に加算で重ねるもの（弾けたときの光の輪・浄化の光の柱と光の粒）
 *
 * @param[in] bossPosition ボスの位置
 * @param[in] groundY      地面の高さ（光の柱の根元）
 *
 * @return なし
 */
void BossDefeat::RenderGlow(Vector2D bossPosition, float groundY) {
	const unsigned int gold   = GetColor(255, 200, 120);
	const unsigned int purple = GetColor(190, 110, 255);
	const unsigned int white  = GetColor(255, 245, 230);
	float t  = m_timer;
	float cx = bossPosition.x;

	// ===== 1. 弾けたときの光の輪（2重。金と白） =====
	float ring = Rate(t, BURST_TIME, 0.7f);
	if (ring > 0.0f && ring < 1.0f) {
		float e = 1.0f - (1.0f - ring) * (1.0f - ring);   // 最初に一気に広がって、だんだんゆっくり
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * (1.0f - ring)));
		DrawCircleAA(cx, bossPosition.y, 40.0f + 700.0f * e, 96, gold, FALSE, 14.0f * (1.0f - ring) + 2.0f);
		DrawCircleAA(cx, bossPosition.y, 20.0f + 520.0f * e, 96, white, FALSE, 4.0f);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== 2. 浄化の光の柱（地面から画面の上まで。ゆっくり太くなって、細くなって消える） =====
	float pillar = Rate(t, BURST_TIME, 0.3f) * (1.0f - Rate(t, 2.0f, 0.6f));
	if (pillar > 0.0f) {
		float top    = -40.0f;                          // 柱のてっぺん（画面の上の外）
		float height = groundY - top;
		float cy     = (groundY + top) * 0.5f;
		float sway   = 1.0f + 0.08f * std::sin(t * 12.0f);   // 少しゆらめく

		// やわらかい柱：うすい楕円を、細くしながら何枚も重ねる（真ん中ほど明るくなる）
		constexpr int PILLAR_STEPS = 8;
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(45.0f * pillar));
		for (int i = 0; i < PILLAR_STEPS; i++) {
			float w = 90.0f * pillar * sway * (1.0f - (float)i / PILLAR_STEPS);
			DrawOvalAA(cx, cy, w, height * 0.5f, 48, purple, TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(220.0f * pillar));
		DrawOvalAA(cx, cy, 10.0f * pillar * sway, height * 0.5f, 32, white, TRUE);   // 白い芯

		// 昇っていく光の粒（時間で位置を計算するので、粒を覚えておく変数はいらない）
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * pillar));
		for (int i = 0; i < 28; i++) {
			float rise = std::fmod(t * 0.9f + i / 28.0f, 1.0f);   // 0.0（地面）→ 1.0（てっぺん）をくり返す
			float x = cx + std::sin(i * 2.3f + t * 3.0f) * (30.0f + 50.0f * rise);   // 昇るほど広がる
			float y = groundY - rise * height;
			DrawCircleAA(x, y, 3.5f * (1.0f - rise) + 1.0f, 12, (i % 3 == 0) ? gold : white, TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}



/**
 * @brief 一番手前に描くもの（弾けたときの白い光・「祓い完了」）
 *
 * @param なし
 *
 * @return なし
 */
void BossDefeat::RenderFront() {
	float t = m_timer;

	// ===== 弾けたときの白い光（画面全体） =====
	if (t >= BURST_TIME) {
		float flash = 1.0f - Rate(t, BURST_TIME, 0.4f);
		if (flash > 0.0f) {
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(230.0f * flash));
			DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(255, 255, 255), TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}

	// ===== 「祓い完了」（金のふちの帯の上に、ふわっと大きく出る） =====
	float textIn  = Rate(t, TEXT_START, 0.4f);
	float textOut = 1.0f - Rate(t, TOTAL_TIME - 0.4f, 0.4f);
	float alpha   = textIn * textOut;
	if (alpha > 0.0f) {
		constexpr int BAND_Y = 280;   // 帯の上端
		constexpr int BAND_H = 120;   // 帯の高さ
		const unsigned int gold = GetColor(255, 225, 140);

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(150.0f * alpha));
		DrawBox(0, BAND_Y, Screen::WIDTH, BAND_Y + BAND_H, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * alpha));
		DrawLine(0, BAND_Y, Screen::WIDTH, BAND_Y, gold, 2);                     // 帯の上のふち
		DrawLine(0, BAND_Y + BAND_H, Screen::WIDTH, BAND_Y + BAND_H, gold, 2);   // 帯の下のふち

		const wchar_t* text = L"祓い完了";
		int font  = FontManager::GetInstance().Get(80, 8);
		int textW = GetDrawStringWidthToHandle(text, (int)wcslen(text), font);
		int textX = Screen::CENTER_X - textW / 2;
		int textY = BAND_Y + 18 + (int)((1.0f - textIn) * 20.0f);   // 少し下から浮かび上がる
		DrawStringToHandle(textX + 4, textY + 4, text, GetColor(0, 0, 0), font);   // 影
		DrawStringToHandle(textX, textY, text, gold, font);                       // 文字

		// 文字のうしろを、加算でぼんやり光らせる
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(70.0f * alpha));
		DrawStringToHandle(textX, textY, text, GetColor(255, 180, 80), font);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}



/**
 * @brief ボスの時間の速さを取得する（ボスの Update に渡す時間にかける）
 *
 * @param なし
 *
 * @return 0.0（止まる）／SLOW_SCALE（スロー）／1.0（ふつう）
 */
float BossDefeat::GetTimeScale() const {
	if (m_timer < FREEZE_TIME) {
		return 0.0f;          // とどめの一撃：止まる
	}
	if (m_timer < BURST_TIME) {
		return SLOW_SCALE;    // スロー
	}
	return 1.0f;
}



/**
 * @brief 弾けたかを取得する（1回受け取ったら消える）
 *
 * @param なし
 *
 * @return true：今弾けた / false：そうではない
 */
bool BossDefeat::ConsumeBurst() {
	bool result = m_burstPending;
	m_burstPending = false;
	return result;
}



/**
 * @brief 演出が終わったかを取得する
 *
 * @param なし
 *
 * @return true：終わった（リザルトへ進んでいい） / false：まだ途中
 */
bool BossDefeat::IsFinished() const {
	return m_timer >= TOTAL_TIME;
}



/**
 * @brief start 秒から length 秒かけて、0.0 → 1.0 に進む割合を求める（前は 0.0、あとは 1.0）
 *
 * @param[in] time   今の時間[秒]
 * @param[in] start  始まる時間[秒]
 * @param[in] length かかる時間[秒]
 *
 * @return 0.0 〜 1.0
 */
float BossDefeat::Rate(float time, float start, float length) {
	float rate = (time - start) / length;
	if (rate < 0.0f) {
		return 0.0f;
	}
	if (rate > 1.0f) {
		return 1.0f;
	}
	return rate;
}
