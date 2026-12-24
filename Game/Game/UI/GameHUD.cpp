/**
 * @file   GameHUD.cpp
 *
 * @brief  ボス戦の画面に出しておく表示（体力・ボスの体力バー・必殺技・タイム）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/UI/GameHUD.h"
#include "Game/Game/Common/Screen.h"
#include "Game/Player/Player.h"
#include "Game/Boss/Boss.h"
#include "Game/Player/Attack/SpecialAttack.h"
#include "Game/System/Manager/FontManager.h"
#include "Game/System/Manager/ImageManager.h"
#include "Game/System/Manager/InputManager.h"
#include <cmath>
#include <cwchar>




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ（ボスの体力バーは満タンから）
 *
 * @param なし
 */
GameHUD::GameHUD()
	: m_barRate{ 1.0f }
	, m_lagRate{ 1.0f }
	, m_blinkTimer{ 0.0f }
{
}



/**
 * @brief ボスの体力バーを空にする（登場演出で、左から伸ばすため。Update で満タンまで伸びていく）
 *
 * @param なし
 *
 * @return なし
 */
void GameHUD::ResetBossBar() {
	m_barRate = 0.0f;
	m_lagRate = 0.0f;
}



/**
 * @brief 更新処理（ボスの体力バーを、今の体力に向かってなめらかに動かす）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 * @param[in] boss        ボス
 *
 * @return なし
 */
void GameHUD::Update(float elapsedTime, Boss& boss) {
	m_blinkTimer += elapsedTime;

	// 目標の割合（今の体力 ÷ 最大の体力）
	float target = 0.0f;
	if (boss.IsAlive()) {
		target = (float)boss.GetHP() / boss.GetMaxHP();
	}
	if (target < 0.0f) {
		target = 0.0f;
	}

	// 赤いバー：減るときはすぐ、増えるとき（復活）は少しずつ
	if (m_barRate < target) {
		m_barRate += BAR_FILL_SPEED * elapsedTime;
		if (m_barRate > target) {
			m_barRate = target;
		}
	}
	else {
		m_barRate = target;
	}

	// 白いバー：赤いバーより多いときは、少し遅れて減っていく（どれだけ削ったか見える）
	if (m_lagRate > m_barRate) {
		m_lagRate -= BAR_LAG_SPEED * elapsedTime;
		if (m_lagRate < m_barRate) {
			m_lagRate = m_barRate;
		}
	}
	else {
		m_lagRate = m_barRate;
	}
}



/**
 * @brief 描画処理（HUD を全部描く）
 *
 * @param[in] player   プレイヤー
 * @param[in] boss     ボス
 * @param[in] special  必殺技
 * @param[in] playTime 経過時間[秒]
 *
 * @return なし
 */
void GameHUD::Render(Player& player, Boss& boss, SpecialAttack& special, float playTime) {
	RenderDanger(player);           // ピンチの赤い画面端（ハートなどより下に描く）
	RenderHearts(player);
	RenderSpirit(player, 20, 66);   // ハートの下
	RenderBossBar(boss);
	RenderTime(playTime);
	RenderSpecial(special, player);
	m_controlGuide.Render(250);   // 一番下の操作説明（必殺技の箱の右から）
}



/**
 * @brief ハートを1つ描く（円2つと三角形1つで作る）
 *
 * @param[in] centerX ハートの真ん中X
 * @param[in] centerY ハートの真ん中Y
 * @param[in] size    大きさ（半分の幅くらい）
 * @param[in] color   色
 *
 * @return なし
 */
void GameHUD::DrawHeart(float centerX, float centerY, float size, unsigned int color) {
	float radius = size * 0.55f;
	// 上の丸2つ
	DrawCircleAA(centerX - size * 0.48f, centerY - size * 0.25f, radius, 24, color, TRUE);
	DrawCircleAA(centerX + size * 0.48f, centerY - size * 0.25f, radius, 24, color, TRUE);
	// 下のとがった三角形
	DrawTriangleAA(
		centerX - size * 1.02f, centerY - size * 0.05f,
		centerX + size * 1.02f, centerY - size * 0.05f,
		centerX, centerY + size * 1.05f,
		color, TRUE);
}



/**
 * @brief プレイヤーの体力をハートで描く（残り1のときは、最後のハートが点滅する）
 *
 * @param[in] player プレイヤー
 *
 * @return なし
 */
void GameHUD::RenderHearts(Player& player) {
	constexpr float START_X = 36.0f;    // 1つ目のハートの真ん中X
	constexpr float START_Y = 36.0f;    // ハートの真ん中Y
	constexpr float SPACE   = 40.0f;    // ハートの間隔
	constexpr float SIZE    = 13.0f;    // ハートの大きさ

	int hp = player.GetHP();
	for (int i = 0; i < player.GetMaxHP(); i++) {
		float x = START_X + SPACE * i;

		// ふち（黒）→ 中身
		DrawHeart(x, START_Y, SIZE + 3.0f, GetColor(20, 10, 20));
		if (i < hp) {
			unsigned int color = GetColor(235, 60, 90);
			// 残り1：どきどき点滅
			if (hp == 1 && (int)(m_blinkTimer * 4.0f) % 2 == 0) {
				color = GetColor(255, 160, 170);
			}
			DrawHeart(x, START_Y, SIZE, color);
		}
		else {
			DrawHeart(x, START_Y, SIZE, GetColor(70, 60, 80));   // なくなったハート
		}
	}
}



/**
 * @brief ボスの名前・形態・体力バーを、画面の上の真ん中に描く
 *
 * @param[in] boss ボス
 *
 * @return なし
 */
void GameHUD::RenderBossBar(Boss& boss) {
	constexpr int BAR_W = 600;
	constexpr int BAR_H = 16;
	constexpr int BAR_X = Screen::CENTER_X - BAR_W / 2;
	constexpr int BAR_Y = 52;
	int font = FontManager::GetInstance().Get(22, 4);
	unsigned int white = GetColor(255, 255, 255);

	// 名前（左）と形態（右）
	DrawStringToHandle(BAR_X, BAR_Y - 30, boss.GetTitleName(), white, font);   // 形態ごとに変わる二つ名
	DrawFormatStringToHandle(BAR_X + BAR_W - 110, BAR_Y - 30, GetColor(200, 170, 255), font,
		L"第%d形態", boss.GetPhase());

	// 枠と、空っぽの部分
	DrawBox(BAR_X - 3, BAR_Y - 3, BAR_X + BAR_W + 3, BAR_Y + BAR_H + 3, GetColor(20, 10, 20), TRUE);
	DrawBox(BAR_X, BAR_Y, BAR_X + BAR_W, BAR_Y + BAR_H, GetColor(60, 40, 60), TRUE);

	// 白いバー（遅れてついてくる）→ 赤いバー（今の体力）
	DrawBox(BAR_X, BAR_Y, BAR_X + (int)(BAR_W * m_lagRate), BAR_Y + BAR_H, GetColor(255, 240, 220), TRUE);
	unsigned int barColor = GetColor(170, 80, 230);   // 第1・第2形態：紫
	if (boss.GetPhase() >= BossPhase::LAST_PHASE) {
		barColor = GetColor(220, 40, 60);              // 最後の形態：赤
	}
	DrawBox(BAR_X, BAR_Y, BAR_X + (int)(BAR_W * m_barRate), BAR_Y + BAR_H, barColor, TRUE);

	// 上半分を少し明るくして、つやを出す
	SetDrawBlendMode(DX_BLENDMODE_ADD, 50);
	DrawBox(BAR_X, BAR_Y, BAR_X + (int)(BAR_W * m_barRate), BAR_Y + BAR_H / 2, white, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	DrawBox(BAR_X - 3, BAR_Y - 3, BAR_X + BAR_W + 3, BAR_Y + BAR_H + 3, GetColor(200, 170, 255), FALSE);
}



/**
 * @brief 経過時間を右上に描く（分:秒.1桁）
 *
 * @param[in] playTime 経過時間[秒]
 *
 * @return なし
 */
void GameHUD::RenderTime(float playTime) {
	int font = FontManager::GetInstance().Get(26, 4);
	int minutes = (int)playTime / 60;
	float seconds = playTime - minutes * 60;
	DrawFormatStringToHandle(Screen::WIDTH - 210, 22, GetColor(255, 255, 255), font,
		L"TIME %02d:%04.1f", minutes, seconds);
}



/**
 * @brief 必殺技が使えるかを左下に描く（使えるときは光る）
 *
 * @param[in] special 必殺技
 * @param[in] player  プレイヤー（霊力が足りるかを見る）
 *
 * @return なし
 */
void GameHUD::RenderSpecial(SpecialAttack& special, Player& player) {
	constexpr int BOX_X = 20;
	constexpr int BOX_Y = Screen::HEIGHT - 76;
	constexpr int BOX_W = 210;
	constexpr int BOX_H = 52;
	int font = FontManager::GetInstance().Get(22, 4);
	bool isPad = InputManager::GetInstance().IsUsingPad();   // 必殺技のボタンは、キーボードなら X、コントローラーなら Y
	bool isReady = special.IsReady() && player.GetSpirit() >= SpecialAttack::SPIRIT_COST;   // 霊力も足りているか

	// 箱
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 170);
	DrawBox(BOX_X, BOX_Y, BOX_X + BOX_W, BOX_Y + BOX_H, GetColor(20, 10, 30), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	if (isReady) {
		// 使える：ピンクに光って、ゆっくり明るさが変わる
		int glow = 90 + (int)(60.0f * std::sin(m_blinkTimer * 4.0f));
		SetDrawBlendMode(DX_BLENDMODE_ADD, glow);
		DrawBox(BOX_X, BOX_Y, BOX_X + BOX_W, BOX_Y + BOX_H, GetColor(255, 80, 200), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		DrawBox(BOX_X, BOX_Y, BOX_X + BOX_W, BOX_Y + BOX_H, GetColor(255, 150, 230), FALSE);
		DrawStringToHandle(BOX_X + 14, BOX_Y + 14, isPad ? L"Y  必殺技  OK!" : L"X  必殺技  OK!", GetColor(255, 255, 255), font);
	}
	else {
		// 使えない（演出中・お札が飛んでいる途中・霊力が足りない）：暗く
		DrawBox(BOX_X, BOX_Y, BOX_X + BOX_W, BOX_Y + BOX_H, GetColor(90, 80, 100), FALSE);
		DrawStringToHandle(BOX_X + 14, BOX_Y + 14, isPad ? L"Y  必殺技  ..." : L"X  必殺技  ...", GetColor(120, 110, 130), font);
	}
}



/**
 * @brief 画面の真ん中に大きく文字を出す（ボスを倒した・やられたとき）
 *
 * @param[in] text  文字
 * @param[in] color 色
 *
 * @return なし
 */
void GameHUD::RenderCenterMessage(const wchar_t* text, unsigned int color) {
	int font = FontManager::GetInstance().Get(80, 8);
	int width = GetDrawStringWidthToHandle(text, (int)wcslen(text), font);
	int x = Screen::CENTER_X - width / 2;
	int y = Screen::CENTER_Y - 60;
	DrawStringToHandle(x + 4, y + 4, text, GetColor(0, 0, 0), font);   // 影
	DrawStringToHandle(x, y, text, color, font);
}



/**
 * @brief 霊力ゲージを描く（少ないときは赤く点滅する＝受けるダメージが増えている合図）
 *
 * @param[in] player プレイヤー
 * @param[in] left   左端X（「霊力」の文字の位置）
 * @param[in] top    バーの上端Y
 *
 * @return なし
 */
void GameHUD::RenderSpirit(Player& player, int left, int top) {
	constexpr int   LABEL_W = 52;      // 「霊力」の文字の分の幅
	constexpr int   BAR_W   = 200;     // バーの長さ
	constexpr int   BAR_H   = 14;      // バーの太さ
	constexpr float STEP    = 10.0f;   // 目盛りの間隔（お札1枚分）

	int font = FontManager::GetInstance().Get(20, 4);
	float rate = player.GetSpirit() / player.GetMaxSpirit();   // 0.0 ～ 1.0
	int barX = left + LABEL_W;

	// 色：ふだんは霊の青白い光。少ないときは赤く点滅（0.25秒ごと）
	bool isLow = player.IsSpiritLow();
	unsigned int barColor = GetColor(120, 210, 255);
	unsigned int textColor = GetColor(200, 235, 255);
	if (isLow) {
		bool isBlink = (GetNowCount() / 250) % 2 == 0;
		barColor = isBlink ? GetColor(255, 120, 90) : GetColor(200, 70, 60);
		textColor = GetColor(255, 150, 120);
	}

	DrawStringToHandle(left, top - 3, L"霊力", textColor, font);
	DrawBox(barX - 2, top - 2, barX + BAR_W + 2, top + BAR_H + 2, GetColor(20, 10, 20), TRUE);   // ふち
	DrawBox(barX, top, barX + BAR_W, top + BAR_H, GetColor(50, 50, 70), TRUE);                  // 空の部分
	DrawBox(barX, top, barX + (int)(BAR_W * rate), top + BAR_H, barColor, TRUE);               // 今の霊力

	// 目盛り（お札1枚分ごとに線を引く。ダッシュは2目盛り分）
	int count = (int)(player.GetMaxSpirit() / STEP);
	for (int i = 1; i < count; i++) {
		int x = barX + BAR_W * i / count;
		DrawLine(x, top, x, top + BAR_H, GetColor(20, 10, 20));
	}

	// 必殺技に必要な量のところに、金色の線（ここをこえたら必殺技が使える）
	int specialX = barX + (int)(BAR_W * SpecialAttack::SPIRIT_COST / player.GetMaxSpirit());
	DrawBox(specialX - 1, top - 4, specialX + 1, top + BAR_H + 4, GetColor(255, 215, 120), TRUE);
}



/**
 * @brief 体力が少ないとき、画面の端を赤くする
 *
 *   体力2：うっすら赤い（ずっと同じ濃さ）
 *   体力1：心臓の鼓動のように「ドクン、ドクン」と2回強く光って、少し休むのをくり返す
 *
 * @param[in] player プレイヤー
 *
 * @return なし
 */
void GameHUD::RenderDanger(Player& player) {
	int hp = player.GetHP();
	if (hp <= 0 || hp > 2) {
		return;   // ピンチではない（やられたときも出さない）
	}

	int alpha = 110;   // 体力2：うっすら
	if (hp == 1) {
		// 体力1：0.9秒で1回の鼓動。1回目の「ドクン」と、0.22秒後の小さい「ドクン」
		constexpr float BEAT_TIME = 0.9f;
		float t = std::fmod(m_blinkTimer, BEAT_TIME);
		float beat1 = std::exp(-((t - 0.05f) / 0.07f) * ((t - 0.05f) / 0.07f));          // 山の形（ガウス関数）
		float beat2 = 0.6f * std::exp(-((t - 0.27f) / 0.07f) * ((t - 0.27f) / 0.07f));
		alpha = 150 + (int)(105.0f * (beat1 + beat2));
		if (alpha > 255) {
			alpha = 255;
		}
	}

	int handle = ImageManager::GetInstance().Get(L"danger_vignette");
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT, handle, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}
