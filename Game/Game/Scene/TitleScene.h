/**
 * @file   TitleScene.h
 *
 * @brief  タイトルの場面に関するヘッダファイル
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
 * @brief タイトルの場面
 *
 * 黒からふわっと明るくなって、ゲーム名・巫女の絵・メニューを出す。
 * 決定したら暗くなってから、次の場面へ切りかえる。
 */
class TitleScene : public Scene
{
public:
	TitleScene();

	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() override;
	void Finalize() override;

private:
	void RenderSpirits();   // 背景で浮かんでいく光の粒
	void RenderMenu();      // メニュー

	// メニューの番号
	static constexpr int MENU_BOSS     = 0;   // ボス戦
	static constexpr int MENU_TUTORIAL = 1;   // チュートリアル
	static constexpr int MENU_EXIT     = 2;   // ゲーム終了
	static constexpr int MENU_COUNT    = 3;   // メニューの数

	static constexpr float FADE_IN_TIME  = 0.6f;   // 黒から明るくなる時間[秒]
	static constexpr float FADE_OUT_TIME = 0.4f;   // 決定してから暗くなる時間[秒]

	// 背景で浮かんでいく光の粒（霊魂のイメージ）
	struct Spirit
	{
		float x, y;    // 位置
		float speed;   // 上がる速さ
		float size;    // 大きさ
		float phase;   // ゆらゆらの始まり方（粒ごとにずらす）
	};
	static constexpr int SPIRIT_COUNT = 40;
	Spirit m_spirits[SPIRIT_COUNT];

	int       m_select;      // 選んでいるメニュー
	float     m_time;        // タイトルが始まってからの時間[秒]
	bool      m_isDecided;   // 決定したか（暗くなっている途中）
	float     m_fadeOut;     // 決定してからの時間[秒]
	SceneType m_decided;     // 決定した行き先
};
