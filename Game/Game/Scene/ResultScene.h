/**
 * @file   ResultScene.h
 *
 * @brief  結果（ゲームクリア・ゲームオーバー）の場面に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

// 多重インクルードの防止 =================================================
#pragma once




// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Scene/Scene.h"
#include "Game/Game/Common/Screen.h"




// クラスの定義 ===========================================================
/**
 * @brief 結果の場面
 *
 * ResultData に書かれた結果を、1行ずつ順番に出していく。
 * クリアなら最後にランクがドンと出る。そのあとメニュー（もう一度／タイトルへ）を選べる。
 * 第2形態から上でやられたときは、メニューの一番上に「この形態から再挑戦」が出る。
 * 途中でスペースを押すと、演出をとばして全部出す。
 */
class ResultScreen : public Scene
{
public:
	ResultScreen(bool isClear);   // true：クリア / false：ゲームオーバー

	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() override;
	void Finalize() override;

private:
	void RenderClear();      // クリアの中身
	void RenderGameOver();   // ゲームオーバーの中身
	void RenderMenu();       // メニュー
	void RenderLine(int index, int y, const wchar_t* label, const wchar_t* value);   // 1行（左：項目 / 右：値）
	int  GetLineAlpha(int index);   // その行の透明度（順番に出てくる）

	// メニューの番号
	static constexpr int MENU_RETRY    = 0;   // もう一度（最初から）
	static constexpr int MENU_TITLE    = 1;   // タイトルへ
	static constexpr int MENU_CONTINUE = 2;   // この形態から再挑戦
	static constexpr int MAX_MENU      = 3;   // メニューの数の最大

	// 演出のタイミング[秒]
	static constexpr float LINE_START    = 0.6f;   // 1行目が出る時間
	static constexpr float LINE_INTERVAL = 0.4f;   // 行と行の間
	static constexpr float RANK_TIME     = 2.2f;   // ランクが出る時間
	static constexpr float MENU_TIME     = 2.9f;   // メニューが出る時間（これより前は選べない）

	bool  m_isClear;   // クリアしたか
	int   m_select;    // 選んでいるメニュー
	float m_time;      // リザルトが始まってからの時間[秒]
	int   m_menu[MAX_MENU];   // 上から順に、何のメニューか（MENU_RETRY など）
	int   m_menuCount;   // 今出しているメニューの数（2か3）
};
