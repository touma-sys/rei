/**
 * @file   GameHUD.h
 *
 * @brief  ボス戦の画面に出しておく表示（体力・ボスの体力バー・必殺技・タイム）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// 多重インクルードの防止 =================================================
#pragma once




#include "Game/Game/UI/ControlGuide.h"

// 前方宣言 ===============================================================
class Player;
class Boss;
class SpecialAttack;




// クラスの定義 ===========================================================
/**
 * @brief ボス戦の HUD（ゲーム中ずっと出しておく表示）
 *
 *   左上：プレイヤーの体力（ハート）、その下に霊力ゲージ
 *   上の真ん中：ボスの名前・形態・体力バー（減ると白いバーが遅れてついてくる）
 *   右上：経過時間
 *   左下：必殺技が使えるか
 */
class GameHUD
{
public:
	GameHUD();

	void Update(float elapsedTime, Boss& boss);   // ボスの体力バーをなめらかに動かす
	void ResetBossBar();   // ボスの体力バーを空にする（登場演出で、左から伸ばすため）
	void Render(Player& player, Boss& boss, SpecialAttack& special, float playTime);
	void RenderCenterMessage(const wchar_t* text, unsigned int color);
	void RenderSpirit(Player& player, int left, int top);   // 霊力ゲージ（チュートリアルでも使うので public）   // 画面の真ん中に大きく文字を出す（撃破など）

private:
	void RenderDanger(Player& player);   // 体力が少ないとき、画面の端を赤くする
	void RenderHearts(Player& player);
	void RenderBossBar(Boss& boss);
	void RenderSpecial(SpecialAttack& special, Player& player);
	void RenderTime(float playTime);
	void DrawHeart(float centerX, float centerY, float size, unsigned int color);

	static constexpr float BAR_FILL_SPEED = 0.8f;   // 復活のとき、バーが増えていく速さ（1秒で8割）
	static constexpr float BAR_LAG_SPEED  = 0.5f;   // 白いバーが、赤いバーに追いつく速さ（1秒で5割）

	float m_barRate;     // 表示している体力の割合（赤いバー）
	float m_lagRate;     // 遅れてついてくる白いバーの割合
	ControlGuide m_controlGuide;   // 画面の一番下の操作説明
	float m_blinkTimer;  // 点滅用の時間[秒]
};
