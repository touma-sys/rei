/**
 * @file   ResultScene.cpp
 *
 * @brief  結果（ゲームクリア・ゲームオーバー）の場面に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/Scene/ResultScene.h"
#include "Game/Game/Common/ResultData.h"
#include "Game/System/Manager/ImageManager.h"
#include "Game/System/Manager/FontManager.h"
#include "Game/System/Manager/InputManager.h"
#include <cmath>
#include <cwchar>




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in] isClear true：ゲームクリア / false：ゲームオーバー
 */
ResultScreen::ResultScreen(bool isClear)
	: m_isClear{ isClear }
	, m_select{ 0 }
	, m_time{ 0.0f }
	, m_menu{}
	, m_menuCount{ 0 }
{
}



/**
 * @brief 初期化処理（出すメニューを決める）
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::Initialize() {
	// 第2形態から上でやられたときだけ、一番上に「この形態から再挑戦」を出す
	m_menuCount = 0;
	if (!m_isClear && ResultData::GetInstance().GetReachedPhase() >= 2) {
		m_menu[m_menuCount++] = MENU_CONTINUE;
	}
	m_menu[m_menuCount++] = MENU_RETRY;
	m_menu[m_menuCount++] = MENU_TITLE;
	m_select = 0;   // 一番上を選んでおく
}



/**
 * @brief 更新処理（演出を進める・メニューを選ぶ）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void ResultScreen::Update(float elapsedTime) {
	m_time += elapsedTime;

	InputManager& input = InputManager::GetInstance();
	bool isDecide = input.IsPressed(InputManager::ACTION_DECIDE);   // 決定（スペース／A）を押した瞬間

	// 演出の途中：決定ボタンでとばす
	if (m_time < MENU_TIME) {
		if (isDecide) {
			m_time = MENU_TIME;
		}
		return;
	}

	// メニュー：↑↓で選んで、決定ボタンで決定
	if (input.IsPressed(InputManager::ACTION_UP)) {
		m_select = (m_select + m_menuCount - 1) % m_menuCount;
	}
	if (input.IsPressed(InputManager::ACTION_DOWN)) {
		m_select = (m_select + 1) % m_menuCount;
	}
	if (isDecide) {
		int menu = m_menu[m_select];   // 選んでいるのは何のメニューか
		if (menu == MENU_CONTINUE) {
			ResultData::GetInstance().RequestContinue();   // 次の GameScene に「続きから」と伝える
			m_nextScene = SceneType::Game;
		}
		else if (menu == MENU_RETRY) {
			m_nextScene = SceneType::Game;   // 最初から
		}
		else {
			m_nextScene = SceneType::Title;
		}
	}
}



/**
 * @brief その行の透明度を取得する（index 番目の行は、LINE_START + LINE_INTERVAL × index 秒から出てくる）
 *
 * @param[in] index 何行目か（0から）
 *
 * @return 透明度（0 〜 255）
 */
int ResultScreen::GetLineAlpha(int index) {
	float start = LINE_START + LINE_INTERVAL * index;
	float rate = (m_time - start) / 0.25f;   // 0.25秒でふわっと出る
	if (rate < 0.0f) {
		rate = 0.0f;
	}
	if (rate > 1.0f) {
		rate = 1.0f;
	}
	return (int)(255.0f * rate);
}



/**
 * @brief 1行描く（左に項目、右に値。順番にふわっと出てくる）
 *
 * @param[in] index 何行目か（0から）
 * @param[in] y     描く高さ
 * @param[in] label 項目（「クリアタイム」など）
 * @param[in] value 値
 *
 * @return なし
 */
void ResultScreen::RenderLine(int index, int y, const wchar_t* label, const wchar_t* value) {
	int alpha = GetLineAlpha(index);
	if (alpha <= 0) {
		return;
	}
	int font = FontManager::GetInstance().Get(30, 4);
	int slide = (255 - alpha) / 10;   // 出てくるとき、少し右から

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	DrawStringToHandle(140 + slide, y, label, GetColor(200, 200, 220), font);
	DrawStringToHandle(470 + slide, y, value, GetColor(255, 255, 255), font);
	// 下の線
	DrawLine(140, y + 42, 700, y + 42, GetColor(120, 100, 160));
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief 描画処理（背景 → クリアかゲームオーバーの中身 → メニュー）
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::Render() {
	// 背景（クリアは紺色、ゲームオーバーは赤黒く暗くする）
	int bgImage = ImageManager::GetInstance().Get(L"bg");
	DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT, bgImage, FALSE);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_isClear ? 170 : 200);
	DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, m_isClear ? GetColor(10, 10, 40) : GetColor(40, 0, 10), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	if (m_isClear) {
		RenderClear();
	}
	else {
		RenderGameOver();
	}

	if (m_time >= MENU_TIME) {
		RenderMenu();
	}
}



/**
 * @brief クリアの中身（見出し・タイム・被ダメージ・必殺技の回数・ランク・巫女の絵）
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::RenderClear() {
	ResultData& result = ResultData::GetInstance();

	// 巫女の絵（右側にふわっと）
	int artAlpha = (int)(255.0f * (m_time / 0.8f > 1.0f ? 1.0f : m_time / 0.8f));
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, artAlpha);
	DrawRotaGraph(1010, 420, 0.85, 0.0, ImageManager::GetInstance().Get(L"player_waza"), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// 見出し
	int bigFont = FontManager::GetInstance().Get(72, 8);
	DrawStringToHandle(134, 76, L"討伐成功！", GetColor(0, 0, 0), bigFont);
	DrawStringToHandle(130, 72, L"討伐成功！", GetColor(255, 225, 140), bigFont);

	// 1行ずつ（タイムは数字がカウントアップする）
	wchar_t text[64];
	float countRate = (m_time - LINE_START) / 0.5f;
	if (countRate < 0.0f) countRate = 0.0f;
	if (countRate > 1.0f) countRate = 1.0f;
	float shownTime = result.GetPlayTime() * countRate;
	int minutes = (int)shownTime / 60;
	swprintf(text, 64, L"%02d:%04.1f", minutes, shownTime - minutes * 60);
	RenderLine(0, 210, L"クリアタイム", text);

	swprintf(text, 64, L"%d", result.GetDamageTaken());
	RenderLine(1, 270, L"受けたダメージ", text);

	swprintf(text, 64, L"%d 回", result.GetSpecialCount());
	RenderLine(2, 330, L"必殺技", text);

	// ランク：大きいところから、ドンと縮んで出てくる
	if (m_time >= RANK_TIME) {
		float rate = (m_time - RANK_TIME) / 0.25f;
		if (rate > 1.0f) {
			rate = 1.0f;
		}
		double scale = 3.0 - 2.0 * rate;   // 3倍 → 1倍
		const wchar_t* rank = result.GetRank();
		unsigned int rankColor = GetColor(170, 170, 170);                 // C：灰色
		if (rank[0] == L'S') rankColor = GetColor(255, 215, 80);         // S：金色
		if (rank[0] == L'A') rankColor = GetColor(255, 90, 110);         // A：赤
		if (rank[0] == L'B') rankColor = GetColor(100, 170, 255);        // B：青

		int labelFont = FontManager::GetInstance().Get(30, 4);
		DrawStringToHandle(140, 410, L"ランク", GetColor(200, 200, 220), labelFont);
		// 再挑戦したときは、その回数を小さく出す（ランクは変えない）
		if (result.GetContinueCount() > 0) {
			wchar_t continueText[32];
			swprintf(continueText, 32, L"再挑戦 %d 回", result.GetContinueCount());
			DrawStringToHandle(140, 456, continueText, GetColor(170, 170, 190), FontManager::GetInstance().Get(22, 4));
		}

		int rankFont = FontManager::GetInstance().Get(120, 9);
		int width = GetDrawStringWidthToHandle(rank, (int)wcslen(rank), rankFont);
		int centerX = 520;
		int centerY = 450;
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * rate));
		DrawExtendStringToHandle(
			centerX - (int)(width / 2 * scale), centerY - (int)(60 * scale),
			scale, scale, rank, rankColor, rankFont);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		// 出た瞬間に、白く光る
		if (rate >= 1.0f && m_time - RANK_TIME < 0.5f) {
			float flash = 1.0f - (m_time - RANK_TIME - 0.25f) / 0.25f;
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(200.0f * flash));
			DrawCircleAA((float)centerX, (float)centerY, 90.0f, 32, GetColor(255, 255, 255), TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}
}



/**
 * @brief ゲームオーバーの中身（見出し・どこまで行ったか・タイム）
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::RenderGameOver() {
	ResultData& result = ResultData::GetInstance();

	// 見出し（ゆっくり出てくる）
	int alpha = (int)(255.0f * (m_time / 0.8f > 1.0f ? 1.0f : m_time / 0.8f));
	int bigFont = FontManager::GetInstance().Get(80, 8);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	DrawStringToHandle(134, 86, L"GAME OVER", GetColor(0, 0, 0), bigFont);
	DrawStringToHandle(130, 82, L"GAME OVER", GetColor(230, 60, 70), bigFont);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	wchar_t text[64];
	swprintf(text, 64, L"第%d形態", result.GetReachedPhase());
	RenderLine(0, 230, L"たどり着いた所", text);

	float playTime = result.GetPlayTime();
	int minutes = (int)playTime / 60;
	swprintf(text, 64, L"%02d:%04.1f", minutes, playTime - minutes * 60);
	RenderLine(1, 290, L"タイム", text);

	if (result.GetContinueCount() > 0) {
		swprintf(text, 64, L"%d 回", result.GetContinueCount());
		RenderLine(2, 350, L"再挑戦", text);
	}
}



/**
 * @brief メニューを描く（もう一度／タイトルへ）
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::RenderMenu() {
	// メニューの文字（番号は MENU_RETRY / MENU_TITLE / MENU_CONTINUE の順）
	wchar_t continueText[32];
	swprintf(continueText, 32, L"第%d形態から再挑戦", ResultData::GetInstance().GetReachedPhase());
	bool hasContinue = (m_menu[0] == MENU_CONTINUE);
	const wchar_t* const MENU_TEXT[MAX_MENU] = {
		hasContinue ? L"最初からやり直す" : L"もう一度ボス戦",
		L"タイトルへ",
		continueText,
	};
	constexpr int MENU_X = 160;
	constexpr int MENU_Y = 540;
	constexpr int MENU_SPACE = 52;
	int font = FontManager::GetInstance().Get(30, 4);
	unsigned int yellow = GetColor(255, 230, 80);

	for (int i = 0; i < m_menuCount; i++) {
		int y = MENU_Y + i * MENU_SPACE;
		const wchar_t* menuText = MENU_TEXT[m_menu[i]];   // i 番目に出すメニューの文字
		if (i == m_select) {
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 70);
			DrawBox(MENU_X - 30, y - 6, MENU_X + 330, y + 38, yellow, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			DrawStringToHandle(MENU_X - 24, y, L"▶", yellow, font);
			DrawStringToHandle(MENU_X + 12, y, menuText, yellow, font);
		}
		else {
			DrawStringToHandle(MENU_X + 12, y, menuText, GetColor(170, 170, 190), font);
		}
	}
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void ResultScreen::Finalize() {
}
