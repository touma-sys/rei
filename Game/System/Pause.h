/**
 * @file   Pause.h
 *
 * @brief  ポーズ画面（メニュー・操作説明）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

// 多重インクルードの防止 =================================================
#pragma once




// クラスの定義 ===========================================================
/**
 * @brief ポーズ画面
 *
 * P キーで開いて、↑↓で選んでスペースで決定する。
 * 「ゲームにもどる」「操作説明」はこのクラスの中で片づける。
 * 「やり直す」「タイトルへ」は場面を切りかえる必要があるので、GetAction() で場面に知らせる。
 */
class Pause
{
public:
	// 場面にやってほしいこと（GetAction() で返す）
	static constexpr int ACTION_NONE  = 0;   // なし
	static constexpr int ACTION_RETRY = 1;   // 最初からやり直す
	static constexpr int ACTION_TITLE = 2;   // タイトルにもどる

	Pause();

	void Update(float elapsedTime);   // P で開く・閉じる、メニューを選ぶ
	bool IsPaused();                  // ポーズ中か
	int  GetAction();                 // 場面にやってほしいこと（1回読んだら ACTION_NONE に戻る）
	void Render();                    // ポーズ画面を描く（場面の一番最後に呼ぶ）
	void Finalize();                  // 作ったフォントを消す

private:
	void Open();             // ポーズ画面を開く
	void Close();            // ポーズ画面を閉じる（ゲームにもどる）
	void Decide();           // 選んでいるメニューを決定する
	void RenderMenu(int alpha);
	void RenderHowTo();
	bool IsPressed(int key, int keyBit);   // そのボタンを押した瞬間か

	// メニューの番号
	static constexpr int MENU_RESUME = 0;   // ゲームにもどる
	static constexpr int MENU_RETRY  = 1;   // 最初からやり直す
	static constexpr int MENU_HOWTO  = 2;   // 操作説明
	static constexpr int MENU_TITLE  = 3;   // タイトルにもどる
	static constexpr int MENU_COUNT  = 4;

	static constexpr float OPEN_TIME = 0.15f;   // 開くときに、ふわっと出てくる時間[秒]

	bool  m_isPaused;    // ポーズ中かどうか
	bool  m_isHowTo;     // 操作説明を見ているか
	int   m_select;      // 選んでいるメニュー
	int   m_action;      // 場面にやってほしいこと
	float m_openTimer;   // 開いてからの時間[秒]（ふわっと出す演出用）
	int   m_oldPKey;     // 前のフレームで P を押していたか
	int   m_oldKey;      // 前のフレームのキー情報（↑↓・スペース）
	int   m_titleFont;   // 「PAUSE」のフォント
	int   m_menuFont;    // メニューのフォント
};
