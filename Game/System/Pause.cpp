/**
 * @file   Pause.cpp
 *
 * @brief  ポーズ画面（メニュー・操作説明）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Pause.h"
#include "Game/Game/Screen.h"
#include <cwchar>




// 定数の定義 =============================================================
namespace
{
	// メニューの文字（Pause.h の MENU_ の番号と同じ順番）
	const wchar_t* const MENU_TEXT[] = {
		L"ゲームにもどる",
		L"最初からやり直す",
		L"操作説明",
		L"タイトルにもどる",
	};

	// 操作説明（左：キー / 右：何ができるか）
	const wchar_t* const HOWTO_KEY[] = { L"← →", L"↑", L"Z", L"C", L"X", L"P" };
	const wchar_t* const HOWTO_TEXT[] = {
		L"移動",
		L"ジャンプ",
		L"霊力ダッシュ（矢印キーといっしょに押すと8方向）",
		L"お札を投げる",
		L"必殺技",
		L"ポーズ",
	};
	constexpr int HOWTO_COUNT = 6;

	// パネルの大きさ（画面の真ん中に置く）
	constexpr int PANEL_W = 560;
	constexpr int PANEL_H = 420;
}




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ（最初はポーズしていない）
 *
 * @param なし
 */
Pause::Pause()
	: m_isPaused{ false }
	, m_isHowTo{ false }
	, m_select{ MENU_RESUME }
	, m_action{ ACTION_NONE }
	, m_openTimer{ 0.0f }
	, m_oldPKey{ 0 }
	, m_oldKey{ 0 }
	, m_titleFont{ -1 }
	, m_menuFont{ -1 }
{
}



/**
 * @brief 更新処理（P で開く・閉じる、↑↓で選ぶ、スペースで決定）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void Pause::Update(float elapsedTime) {
	int key = GetJoypadInputState(DX_INPUT_KEY_PAD1);
	int nowPKey = CheckHitKey(KEY_INPUT_P);
	bool isPPressed = (nowPKey == 1 && m_oldPKey == 0);
	m_oldPKey = nowPKey;

	// ===== ポーズしていない：P で開く =====
	if (!m_isPaused) {
		if (isPPressed) {
			Open();
		}
		m_oldKey = key;
		return;
	}

	m_openTimer += elapsedTime;

	// ===== 操作説明を見ている：スペース・P でメニューにもどる =====
	if (m_isHowTo) {
		if (IsPressed(key, PAD_INPUT_10) || isPPressed) {
			m_isHowTo = false;
		}
		m_oldKey = key;
		return;
	}

	// ===== メニュー =====
	if (isPPressed) {
		Close();   // P をもう一度押したら、ゲームにもどる
	}
	else {
		// ↑↓：選ぶ（端まで行ったら反対の端へ）
		if (IsPressed(key, PAD_INPUT_UP)) {
			m_select = (m_select + MENU_COUNT - 1) % MENU_COUNT;
		}
		if (IsPressed(key, PAD_INPUT_DOWN)) {
			m_select = (m_select + 1) % MENU_COUNT;
		}
		// スペース：決定
		if (IsPressed(key, PAD_INPUT_10)) {
			Decide();
		}
	}
	m_oldKey = key;
}



/**
 * @brief そのボタンを押した瞬間かを調べる
 *
 * @param[in] key    今のキー情報
 * @param[in] keyBit 調べるボタン（PAD_INPUT_UP など）
 *
 * @return true：押した瞬間 / false：それ以外
 */
bool Pause::IsPressed(int key, int keyBit) {
	return (key & keyBit) && !(m_oldKey & keyBit);
}



/**
 * @brief ポーズ画面を開く（いつも「ゲームにもどる」を選んだ状態から）
 *
 * @param なし
 *
 * @return なし
 */
void Pause::Open() {
	m_isPaused = true;
	m_isHowTo = false;
	m_select = MENU_RESUME;
	m_openTimer = 0.0f;
}



/**
 * @brief ポーズ画面を閉じる（ゲームにもどる）
 *
 * @param なし
 *
 * @return なし
 */
void Pause::Close() {
	m_isPaused = false;
	m_isHowTo = false;
}



/**
 * @brief 選んでいるメニューを決定する
 *
 * @param なし
 *
 * @return なし
 */
void Pause::Decide() {
	switch (m_select) {
	case MENU_RESUME:
		Close();
		break;
	case MENU_RETRY:
		m_action = ACTION_RETRY;   // 場面に「やり直して」と知らせる
		break;
	case MENU_HOWTO:
		m_isHowTo = true;
		break;
	case MENU_TITLE:
		m_action = ACTION_TITLE;   // 場面に「タイトルへ」と知らせる
		break;
	}
}



/**
 * @brief ポーズ中かを取得する
 *
 * @param なし
 *
 * @return true：ポーズ中 / false：ポーズしていない
 */
bool Pause::IsPaused() {
	return m_isPaused;
}



/**
 * @brief 場面にやってほしいことを取得する（1回読んだら ACTION_NONE に戻る）
 *
 * @param なし
 *
 * @return ACTION_NONE / ACTION_RETRY / ACTION_TITLE
 */
int Pause::GetAction() {
	int result = m_action;
	m_action = ACTION_NONE;
	return result;
}



/**
 * @brief 描画処理（画面を暗くして、メニューか操作説明を出す）
 *
 * @param なし
 *
 * @return なし
 */
void Pause::Render() {
	if (!m_isPaused) {
		return;
	}

	// フォントは、初めて使うときに作る
	if (m_titleFont == -1) {
		m_titleFont = CreateFontToHandle(nullptr, 56, 6);
	}
	if (m_menuFont == -1) {
		m_menuFont = CreateFontToHandle(nullptr, 28, 3);
	}

	// 開いた直後は、ふわっと出てくる（0 → 255）
	float rate = m_openTimer / OPEN_TIME;
	if (rate > 1.0f) {
		rate = 1.0f;
	}
	int alpha = (int)(255.0f * rate);

	// 画面全体を暗くする
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha * 150 / 255);
	DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(0, 0, 0), TRUE);

	// 真ん中のパネル（少し上から下りてくる）
	int left = Screen::CENTER_X - PANEL_W / 2;
	int top = Screen::CENTER_Y - PANEL_H / 2 - (int)(20.0f * (1.0f - rate));
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha * 220 / 255);
	DrawBox(left, top, left + PANEL_W, top + PANEL_H, GetColor(25, 15, 40), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	DrawBox(left, top, left + PANEL_W, top + PANEL_H, GetColor(200, 170, 255), FALSE);
	DrawBox(left + 4, top + 4, left + PANEL_W - 4, top + PANEL_H - 4, GetColor(120, 90, 170), FALSE);

	if (m_isHowTo) {
		RenderHowTo();
	}
	else {
		RenderMenu(alpha);
	}

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief メニューを描く（選んでいるものは黄色の帯と ▶ で目立たせる）
 *
 * @param[in] alpha 透明度（0 〜 255）
 *
 * @return なし
 */
void Pause::RenderMenu(int alpha) {
	int left = Screen::CENTER_X - PANEL_W / 2;
	int top = Screen::CENTER_Y - PANEL_H / 2;
	unsigned int white  = GetColor(255, 255, 255);
	unsigned int yellow = GetColor(255, 230, 80);
	unsigned int gray   = GetColor(170, 170, 170);

	// 「PAUSE」（真ん中にそろえる）
	const wchar_t* title = L"PAUSE";
	int titleW = GetDrawStringWidthToHandle(title, (int)wcslen(title), m_titleFont);
	DrawStringToHandle(Screen::CENTER_X - titleW / 2, top + 30, title, white, m_titleFont);

	// メニュー
	for (int i = 0; i < MENU_COUNT; i++) {
		int y = top + 130 + i * 56;
		int textW = GetDrawStringWidthToHandle(MENU_TEXT[i], (int)wcslen(MENU_TEXT[i]), m_menuFont);
		int x = Screen::CENTER_X - textW / 2;

		if (i == m_select) {
			// 選んでいる行：うすい黄色の帯と ▶
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha * 60 / 255);
			DrawBox(left + 40, y - 8, left + PANEL_W - 40, y + 38, yellow, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
			DrawStringToHandle(x - 40, y, L"▶", yellow, m_menuFont);
			DrawStringToHandle(x, y, MENU_TEXT[i], yellow, m_menuFont);
		}
		else {
			DrawStringToHandle(x, y, MENU_TEXT[i], gray, m_menuFont);
		}
	}

	// 下の操作のヒント
	DrawString(left + 70, top + PANEL_H - 36, L"↑↓：選ぶ　スペース：決定　P：ゲームにもどる", gray);
}



/**
 * @brief 操作説明を描く
 *
 * @param なし
 *
 * @return なし
 */
void Pause::RenderHowTo() {
	int left = Screen::CENTER_X - PANEL_W / 2;
	int top = Screen::CENTER_Y - PANEL_H / 2;
	unsigned int white  = GetColor(255, 255, 255);
	unsigned int yellow = GetColor(255, 230, 80);
	unsigned int gray   = GetColor(170, 170, 170);

	const wchar_t* title = L"操作説明";
	int titleW = GetDrawStringWidthToHandle(title, (int)wcslen(title), m_menuFont);
	DrawStringToHandle(Screen::CENTER_X - titleW / 2, top + 30, title, white, m_menuFont);

	for (int i = 0; i < HOWTO_COUNT; i++) {
		int y = top + 90 + i * 44;
		DrawStringToHandle(left + 50, y, HOWTO_KEY[i], yellow, m_menuFont);    // キー
		DrawString(left + 150, y + 6, HOWTO_TEXT[i], white);                   // 何ができるか
	}

	DrawString(left + 150, top + PANEL_H - 36, L"スペース：メニューにもどる", gray);
}



/**
 * @brief 終了処理（作ったフォントを消す）
 *
 * @param なし
 *
 * @return なし
 */
void Pause::Finalize() {
	if (m_titleFont != -1) {
		DeleteFontToHandle(m_titleFont);
		m_titleFont = -1;
	}
	if (m_menuFont != -1) {
		DeleteFontToHandle(m_menuFont);
		m_menuFont = -1;
	}
}
