/**
 * @file   ControlGuide.h
 *
 * @brief  画面の一番下に出す操作説明（キーボードとコントローラーで表示を切りかえる）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/21
 */

// 多重インクルードの防止 =================================================
#pragma once




// クラスの定義 ===========================================================
/**
 * @brief 画面の一番下に出す操作説明
 *
 * InputManager::IsUsingPad() を見て、
 *   キーボード     → キーの形（角の丸い四角＋文字）
 *   コントローラー → Xbox と同じ色の丸ボタン（A＝緑・B＝赤・X＝青・Y＝黄）とスティックの絵
 * で描く。DrawKey() などは static なので、ほかの場所（チュートリアルやポーズ）からも使える。
 */
class ControlGuide
{
public:
	void Render(int left);   // 画面の一番下に、操作の一覧を描く（left：帯の左端X）

	static int DrawKey(int x, int centerY, const wchar_t* text);         // キーを1つ描く（戻り値：右端X）
	static int DrawPadButton(int x, int centerY, wchar_t button);        // 丸ボタンを1つ描く（戻り値：右端X）
	static int DrawStick(int x, int centerY);                            // スティックの絵を描く（戻り値：右端X）
	static int DrawLabel(int x, int centerY, const wchar_t* text);       // 説明の文字を描く（戻り値：右端X）

private:
	static constexpr int BAR_HEIGHT = 34;   // 帯の高さ
	static constexpr int ICON_SIZE  = 22;   // キー・ボタンの大きさ
	static constexpr int ICON_GAP   = 6;    // キーと文字のすき間
	static constexpr int ITEM_GAP   = 22;   // 項目と項目のすき間
};
