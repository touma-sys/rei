/**
 * @file   PlayerDefeat.cpp
 *
 * @brief  プレイヤーがやられたときの演出（止まる → スローで倒れる → 霊力が抜ける → 暗転）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/23
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/Direction/PlayerDefeat.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/ImageManager.h"
#include <cmath>   // sin・fmod




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
PlayerDefeat::PlayerDefeat()
	: m_timer{ 0.0f }
{
}



/**
 * @brief 演出を最初から始める（やられた瞬間に呼ぶ）
 *
 * @param なし
 *
 * @return なし
 */
void PlayerDefeat::Start() {
	m_timer = 0.0f;
}



/**
 * @brief 更新処理（時間を進める）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void PlayerDefeat::Update(float elapsedTime) {
	m_timer += elapsedTime;
}



/**
 * @brief 体から抜けていく霊力の光を描く（加算。倒れたあと、青い光の粒がゆらゆら昇っていく）
 *
 * @param[in] bodyCenter 巫女の体の中心
 *
 * @return なし
 */
void PlayerDefeat::RenderGlow(Vector2D bodyCenter) {
	float soul = Rate(m_timer, SOUL_START, 0.3f) * (1.0f - Rate(m_timer, 2.3f, 0.5f));   // ふわっと出て、ふわっと消える
	if (soul <= 0.0f) {
		return;
	}
	const unsigned int blue  = GetColor(70, 140, 255);
	const unsigned int white = GetColor(200, 235, 255);
	float t = m_timer - SOUL_START;   // 抜け始めてからの時間

	// 体のまわりの、消えていく霊力の光（だんだん小さくなる）
	float aura = 1.0f - Rate(m_timer, SOUL_START, 1.4f);
	SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(60.0f * soul));
	for (int i = 0; i < 6; i++) {
		DrawCircleAA(bodyCenter.x, bodyCenter.y, (20.0f + 50.0f * aura) * (1.0f - i / 6.0f), 32, blue, TRUE);
	}

	// 抜けていく光の粒（時間で位置を計算するので、粒を覚えておく変数はいらない）
	for (int i = 0; i < 20; i++) {
		float rise = std::fmod(t * 0.7f + i / 20.0f, 1.0f);                         // 0.0（体）→ 1.0（上）をくり返す
		float x = bodyCenter.x + std::sin(i * 1.7f + t * 2.0f) * (10.0f + 40.0f * rise);   // 昇るほど広がる
		float y = bodyCenter.y - rise * 220.0f;
		float fade = (1.0f - rise) * soul;                                            // 上に行くほど消える
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(90.0f * fade));
		DrawCircleAA(x, y, 9.0f, 16, blue, TRUE);     // ぼんやりした光
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(230.0f * fade));
		DrawCircleAA(x, y, 2.5f, 12, white, TRUE);    // 芯
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief 一番手前に描くもの（やられた瞬間の赤い光・ふちの赤黒さ・最後の暗転）
 *
 * @param なし
 *
 * @return なし
 */
void PlayerDefeat::RenderFront() {
	float t = m_timer;

	// ===== やられた瞬間の赤い光（画面全体。すぐ消える） =====
	float flash = 1.0f - Rate(t, 0.0f, 0.4f);
	if (flash > 0.0f) {
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(130.0f * flash));
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(200, 20, 30), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== 画面のふちが赤黒くなる（ピンチのときの赤い画面端を、濃く出す） =====
	float edge = Rate(t, 0.0f, 0.2f);
	if (edge > 0.0f) {
		int handle = ImageManager::GetInstance().Get(L"danger_vignette");
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(230.0f * edge));
		DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT, handle, TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== 最後：画面全体がゆっくり暗くなる =====
	float dark = Rate(t, DARK_START, TOTAL_TIME - 0.2f - DARK_START);   // 終わる0.2秒前に真っ暗になる
	if (dark > 0.0f) {
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * dark));
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}



/**
 * @brief プレイヤーの時間の速さを取得する（プレイヤーの更新に渡す時間にかける）
 *
 * @param なし
 *
 * @return 0.0（止まる）／SLOW_SCALE（スロー）／1.0（ふつう）
 */
float PlayerDefeat::GetTimeScale() const {
	if (m_timer < FREEZE_TIME) {
		return 0.0f;
	}
	if (m_timer < SLOW_END) {
		return SLOW_SCALE;
	}
	return 1.0f;
}



/**
 * @brief 倒れるアニメの進み具合を取得する（止まっている間は1コマ目、そのあと1.6秒かけて16コマ進む）
 *
 * @param なし
 *
 * @return 0.0（立っている）→ 1.0（倒れきった）
 */
float PlayerDefeat::GetFallRate() const {
	return Rate(m_timer, FREEZE_TIME, FALL_TIME);
}



/**
 * @brief 巫女の絵の明るさを取得する（霊力が抜けるにつれて暗くなる）
 *
 * @param なし
 *
 * @return 1.0（ふつう）→ 0.35（暗い）
 */
float PlayerDefeat::GetBrightness() const {
	return 1.0f - 0.65f * Rate(m_timer, SOUL_START, 1.2f);
}



/**
 * @brief 演出が終わったかを取得する
 *
 * @param なし
 *
 * @return true：終わった（リザルトへ進んでいい） / false：まだ途中
 */
bool PlayerDefeat::IsFinished() const {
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
float PlayerDefeat::Rate(float time, float start, float length) {
	float rate = (time - start) / length;
	if (rate < 0.0f) {
		return 0.0f;
	}
	if (rate > 1.0f) {
		return 1.0f;
	}
	return rate;
}
