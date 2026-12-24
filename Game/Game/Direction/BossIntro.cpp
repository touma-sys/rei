/**
 * @file   BossIntro.cpp
 *
 * @brief  ボスの登場演出（召喚陣 → 光の柱 → 出現 → 名前）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/23
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/Direction/BossIntro.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/ImageManager.h"
#include "Game/System/Manager/FontManager.h"
#include "Game/System/Manager/InputManager.h"
#include <cmath>    // sin・fmod
#include <cwchar>   // wcslen




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
BossIntro::BossIntro()
	: m_timer{ 0.0f }
	, m_isPlaying{ false }
	, m_hasAppeared{ false }
	, m_hasImpacted{ false }
	, m_appearPending{ false }
	, m_impactPending{ false }
{
}



/**
 * @brief 登場演出を最初から始める
 *
 * @param なし
 *
 * @return なし
 */
void BossIntro::Start() {
	m_timer = 0.0f;
	m_isPlaying = true;
	m_hasAppeared = false;
	m_hasImpacted = false;
	m_appearPending = false;
	m_impactPending = false;
}



/**
 * @brief 更新処理（時間を進めて、決まった時間に合図を出す。決定ボタンで飛ばす）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void BossIntro::Update(float elapsedTime) {
	if (!m_isPlaying) {
		return;
	}

	// 決定ボタン（A／スペース）で飛ばす
	if (InputManager::GetInstance().IsPressed(InputManager::ACTION_DECIDE)) {
		m_isPlaying = false;
		return;
	}

	m_timer += elapsedTime;

	// ボスが出てき始める瞬間
	if (!m_hasAppeared && m_timer >= APPEAR_START) {
		m_hasAppeared = true;
		m_appearPending = true;
	}

	// 光の輪が広がる瞬間
	if (!m_hasImpacted && m_timer >= IMPACT_TIME) {
		m_hasImpacted = true;
		m_impactPending = true;
	}

	if (m_timer >= TOTAL_TIME) {
		m_isPlaying = false;   // 戦闘開始
	}
}



/**
 * @brief ボスの後ろに描くもの（暗さ・召喚陣・光の柱・光の輪）
 *
 * @param[in] bossPosition ボスの位置
 * @param[in] groundY      地面の高さ（召喚陣を置く）
 *
 * @return なし
 */
void BossIntro::RenderBack(Vector2D bossPosition, float groundY) {
	const unsigned int purple = GetColor(190, 110, 255);
	const unsigned int white  = GetColor(255, 240, 255);
	float t  = m_timer;
	float cx = bossPosition.x;

	// ===== 1. 画面を暗くする（0.4秒で暗くなり、光の輪のあと明るく戻る） =====
	float dark = Rate(t, 0.0f, 0.4f) * (1.0f - Rate(t, IMPACT_TIME, 0.6f));
	if (dark > 0.0f) {
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(150.0f * dark));
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== 2. 地面の召喚陣（広がって、光りながら脈打つ） =====
	float grow = Rate(t, 0.2f, 0.6f);
	float circleFade = 1.0f - Rate(t, 1.8f, 0.6f);
	if (grow > 0.0f && circleFade > 0.0f) {
		float e = 1.0f - (1.0f - grow) * (1.0f - grow);       // 最初に一気に広がって、だんだんゆっくり
		float pulse = 0.8f + 0.2f * std::sin(t * 8.0f);       // 脈打つ
		int handle = ImageManager::GetInstance().Get(L"summon");
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * circleFade * pulse));
		DrawRotaGraph((int)cx, (int)groundY, 0.10 * e, 0.0, handle, TRUE);   // summon.png（2932x766）を横約290pxまで
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== 3. 召喚陣から立つ光の柱と、昇っていく光の粒 =====
	float pillar = Rate(t, 0.6f, 0.5f) * (1.0f - Rate(t, 1.4f, 0.4f));
	if (pillar > 0.0f) {
		float top    = bossPosition.y - 160.0f;   // 柱のてっぺん（ボスの頭より上）
		float height = groundY - top;
		float cy     = (groundY + top) * 0.5f;
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(200.0f * pillar));
		DrawOvalAA(cx, cy, 60.0f * pillar, height * 0.5f, 48, purple, TRUE);
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * pillar));
		DrawOvalAA(cx, cy, 18.0f * pillar, height * 0.5f, 32, white, TRUE);
		// 光の粒（時間で位置を計算するので、粒を覚えておく変数はいらない）
		for (int i = 0; i < 16; i++) {
			float rise = std::fmod(t * 1.2f + i / 16.0f, 1.0f);   // 0.0（地面）→ 1.0（てっぺん）をくり返す
			float x = cx + std::sin(i * 2.1f) * 50.0f;
			float y = groundY - rise * height;
			DrawCircleAA(x, y, 3.0f, 12, white, TRUE);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== 4. 光の輪（ボスが出きったところで、一気に広がる） =====
	float ring = Rate(t, IMPACT_TIME, 0.6f);
	if (ring > 0.0f && ring < 1.0f) {
		float e = 1.0f - (1.0f - ring) * (1.0f - ring);
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * (1.0f - ring)));
		DrawCircleAA(cx, bossPosition.y, 40.0f + 600.0f * e, 96, purple, FALSE, 12.0f * (1.0f - ring) + 2.0f);
		DrawCircleAA(cx, bossPosition.y, 30.0f + 560.0f * e, 96, white, FALSE, 3.0f);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}



/**
 * @brief 一番手前に描くもの（ボスの名前・「討伐開始！」・スキップの案内）
 *
 * @param[in] bossName ボスの名前（二つ名つき）
 *
 * @return なし
 */
void BossIntro::RenderFront(const wchar_t* bossName) {
	float t = m_timer;

	// ===== ボスの名前（黒い帯の上に、右から滑りこむ） =====
	float nameIn  = Rate(t, 1.7f, 0.3f);
	float nameOut = 1.0f - Rate(t, 2.6f, 0.4f);
	float nameAlpha = nameIn * nameOut;
	if (nameAlpha > 0.0f) {
		constexpr int BAND_Y = 200;   // 帯の上端
		constexpr int BAND_H = 100;   // 帯の高さ
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(140.0f * nameAlpha));
		DrawBox(0, BAND_Y, Screen::WIDTH, BAND_Y + BAND_H, GetColor(0, 0, 0), TRUE);

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * nameAlpha));
		DrawLine(0, BAND_Y, Screen::WIDTH, BAND_Y, GetColor(190, 110, 255), 2);                     // 帯の上のふち
		DrawLine(0, BAND_Y + BAND_H, Screen::WIDTH, BAND_Y + BAND_H, GetColor(190, 110, 255), 2);   // 帯の下のふち

		int font  = FontManager::GetInstance().Get(64, 8);
		int nameW = GetDrawStringWidthToHandle(bossName, (int)wcslen(bossName), font);
		int slide = (int)((1.0f - nameIn) * 60.0f);   // 右から滑りこむ
		int nameX = Screen::CENTER_X - nameW / 2 + slide;
		DrawStringToHandle(nameX + 4, BAND_Y + 22, bossName, GetColor(0, 0, 0), font);            // 影
		DrawStringToHandle(nameX, BAND_Y + 18, bossName, GetColor(220, 170, 255), font);          // 文字
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== 「討伐開始！」 =====
	float startIn  = Rate(t, 2.3f, 0.2f);
	float startOut = 1.0f - Rate(t, 2.8f, 0.2f);
	float startAlpha = startIn * startOut;
	if (startAlpha > 0.0f) {
		const wchar_t* text = L"討伐開始！";
		int font  = FontManager::GetInstance().Get(48, 8);
		int textW = GetDrawStringWidthToHandle(text, (int)wcslen(text), font);
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * startAlpha));
		DrawStringToHandle(Screen::CENTER_X - textW / 2 + 3, 333, text, GetColor(0, 0, 0), font);
		DrawStringToHandle(Screen::CENTER_X - textW / 2, 330, text, GetColor(255, 225, 140), font);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// ===== スキップの案内（右下） =====
	const wchar_t* skip = InputManager::GetInstance().IsUsingPad() ? L"A：スキップ" : L"スペース：スキップ";
	int skipFont = FontManager::GetInstance().Get(20, 4);
	int skipW = GetDrawStringWidthToHandle(skip, (int)wcslen(skip), skipFont);
	DrawStringToHandle(Screen::WIDTH - skipW - 24, Screen::HEIGHT - 40, skip, GetColor(170, 170, 190), skipFont);
}



/**
 * @brief 登場演出の途中かを取得する
 *
 * @param なし
 *
 * @return true：途中 / false：終わった（飛ばした）
 */
bool BossIntro::IsPlaying() const {
	return m_isPlaying;
}



/**
 * @brief ボスを描いていいかを取得する（出てくる前は描かない）
 *
 * @param なし
 *
 * @return true：描く / false：まだ描かない
 */
bool BossIntro::IsBossVisible() const {
	return !m_isPlaying || m_timer >= APPEAR_START;
}



/**
 * @brief HUD を描いていいかを取得する（ボスが出きるまでは、名前を見せない）
 *
 * @param なし
 *
 * @return true：描く / false：まだ描かない
 */
bool BossIntro::IsHudVisible() const {
	return !m_isPlaying || m_timer >= IMPACT_TIME;
}



/**
 * @brief ボスが出てき始めたかを取得する（1回受け取ったら消える）
 *
 * @param なし
 *
 * @return true：今出てき始めた / false：そうではない
 */
bool BossIntro::ConsumeAppearStart() {
	bool result = m_appearPending;
	m_appearPending = false;
	return result;
}



/**
 * @brief 光の輪が広がったかを取得する（1回受け取ったら消える）
 *
 * @param なし
 *
 * @return true：今広がった / false：そうではない
 */
bool BossIntro::ConsumeImpact() {
	bool result = m_impactPending;
	m_impactPending = false;
	return result;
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
float BossIntro::Rate(float time, float start, float length) {
	float rate = (time - start) / length;
	if (rate < 0.0f) {
		return 0.0f;
	}
	if (rate > 1.0f) {
		return 1.0f;
	}
	return rate;
}
