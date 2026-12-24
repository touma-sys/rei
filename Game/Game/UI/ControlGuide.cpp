/**
 * @file   ControlGuide.cpp
 *
 * @brief  画面の一番下に出す操作説明（キーボードとコントローラーで表示を切りかえる）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/21
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/UI/ControlGuide.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/InputManager.h"
#include "Game/System/Manager/FontManager.h"
#include <cwchar>




// メンバ関数の定義 =======================================================
/**
 * @brief 画面の一番下に、操作の一覧を描く（最後に触ったほうの操作を出す）
 *
 * @param[in] left 帯の左端X（左下に必殺技の箱などがあるので、そのとなりから）
 *
 * @return なし
 */
void ControlGuide::Render(int left) {
	int top = Screen::HEIGHT - BAR_HEIGHT - 24;   // 帯の上端（必殺技の箱の下の端とそろえる）
	int centerY = top + BAR_HEIGHT / 2;

	// うしろの半透明の帯（背景が明るくても読めるように）
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
	DrawBox(left, top, Screen::WIDTH - 20, top + BAR_HEIGHT, GetColor(10, 8, 25), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	int x = left + 14;
	if (InputManager::GetInstance().IsUsingPad()) {
		// コントローラー
		x = DrawStick(x, centerY);
		x = DrawLabel(x + ICON_GAP, centerY, L"左スティック：移動") + ITEM_GAP;
		x = DrawPadButton(x, centerY, L'A');
		x = DrawLabel(x + ICON_GAP, centerY, L"ジャンプ") + ITEM_GAP;
		x = DrawPadButton(x, centerY, L'B');
		x = DrawLabel(x + ICON_GAP, centerY, L"ダッシュ") + ITEM_GAP;
		x = DrawPadButton(x, centerY, L'X');
		x = DrawLabel(x + ICON_GAP, centerY, L"お札") + ITEM_GAP;
		x = DrawPadButton(x, centerY, L'Y');
		x = DrawLabel(x + ICON_GAP, centerY, L"必殺技") + ITEM_GAP;
		x = DrawKey(x, centerY, L"START");
		x = DrawLabel(x + ICON_GAP, centerY, L"ポーズ");
	}
	else {
		// キーボード
		x = DrawKey(x, centerY, L"←");
		x = DrawKey(x + 4, centerY, L"→");
		x = DrawLabel(x + ICON_GAP, centerY, L"移動") + ITEM_GAP;
		x = DrawKey(x, centerY, L"↑");
		x = DrawLabel(x + ICON_GAP, centerY, L"ジャンプ") + ITEM_GAP;
		x = DrawKey(x, centerY, L"Z");
		x = DrawLabel(x + ICON_GAP, centerY, L"ダッシュ") + ITEM_GAP;
		x = DrawKey(x, centerY, L"C");
		x = DrawLabel(x + ICON_GAP, centerY, L"お札") + ITEM_GAP;
		x = DrawKey(x, centerY, L"X");
		x = DrawLabel(x + ICON_GAP, centerY, L"必殺技") + ITEM_GAP;
		x = DrawKey(x, centerY, L"P");
		x = DrawLabel(x + ICON_GAP, centerY, L"ポーズ");
	}
}



/**
 * @brief キーを1つ描く（角の丸い四角の中に文字。下のふちを太くして、キーっぽく見せる）
 *
 * @param[in] x       左端X
 * @param[in] centerY 真ん中のY
 * @param[in] text    キーの文字（「Z」「START」など）
 *
 * @return キーの右端X（次のものを描く位置に使う）
 */
int ControlGuide::DrawKey(int x, int centerY, const wchar_t* text) {
	int font = FontManager::GetInstance().Get(14, 3);
	int textW = GetDrawStringWidthToHandle(text, (int)wcslen(text), font);
	int width = textW + 12;
	if (width < ICON_SIZE) {
		width = ICON_SIZE;   // 1文字のキーも、四角くなるように
	}
	int top = centerY - ICON_SIZE / 2;
	int bottom = centerY + ICON_SIZE / 2;

	DrawRoundRect(x, top, x + width, bottom + 3, 5, 5, GetColor(157, 151, 201), TRUE);    // 下のふち（太い）
	DrawRoundRect(x, top, x + width, bottom, 5, 5, GetColor(38, 33, 74), TRUE);           // キーの面
	DrawRoundRect(x, top, x + width, bottom, 5, 5, GetColor(157, 151, 201), FALSE);       // ふち
	DrawStringToHandle(x + (width - textW) / 2, centerY - GetFontSizeToHandle(font) / 2, text, GetColor(255, 255, 255), font);
	return x + width;
}



/**
 * @brief コントローラーの丸ボタンを1つ描く（Xbox と同じ色：A＝緑・B＝赤・X＝青・Y＝黄）
 *
 * @param[in] x       左端X
 * @param[in] centerY 真ん中のY
 * @param[in] button  ボタンの文字（L'A' / L'B' / L'X' / L'Y'）
 *
 * @return ボタンの右端X
 */
int ControlGuide::DrawPadButton(int x, int centerY, wchar_t button) {
	unsigned int color = GetColor(201, 154, 28);              // Y：黄
	if (button == L'A') color = GetColor(60, 154, 60);       // A：緑
	if (button == L'B') color = GetColor(196, 60, 60);       // B：赤
	if (button == L'X') color = GetColor(47, 111, 208);      // X：青

	float radius = ICON_SIZE / 2.0f;
	float centerX = x + radius;
	DrawCircleAA(centerX, (float)centerY, radius, 32, color, TRUE);

	wchar_t text[2] = { button, L'\0' };
	int font = FontManager::GetInstance().Get(14, 4);
	int textW = GetDrawStringWidthToHandle(text, 1, font);
	DrawStringToHandle((int)centerX - textW / 2, centerY - GetFontSizeToHandle(font) / 2, text, GetColor(255, 255, 255), font);
	return x + ICON_SIZE;
}



/**
 * @brief スティックの絵を描く（外側の輪と、真ん中の小さい丸）
 *
 * @param[in] x       左端X
 * @param[in] centerY 真ん中のY
 *
 * @return 絵の右端X
 */
int ControlGuide::DrawStick(int x, int centerY) {
	float radius = ICON_SIZE / 2.0f;
	float centerX = x + radius;
	DrawCircleAA(centerX, (float)centerY, radius, 32, GetColor(38, 33, 74), TRUE);                // 中
	DrawCircleAA(centerX, (float)centerY, radius, 32, GetColor(157, 151, 201), FALSE, 2.0f);      // 外側の輪
	DrawCircleAA(centerX, (float)centerY, radius * 0.4f, 16, GetColor(232, 228, 255), TRUE);       // 真ん中の丸（つまみ）
	return x + ICON_SIZE;
}



/**
 * @brief 説明の文字を描く（縦は真ん中にそろえる）
 *
 * @param[in] x       左端X
 * @param[in] centerY 真ん中のY
 * @param[in] text    文字
 *
 * @return 文字の右端X
 */
int ControlGuide::DrawLabel(int x, int centerY, const wchar_t* text) {
	int font = FontManager::GetInstance().Get(18, 3);
	DrawStringToHandle(x, centerY - GetFontSizeToHandle(font) / 2, text, GetColor(232, 228, 255), font);
	return x + GetDrawStringWidthToHandle(text, (int)wcslen(text), font);
}
