/**
 * @file   PlayerDefeat.h
 *
 * @brief  プレイヤーがやられたときの演出（止まる → スローで倒れる → 霊力が抜ける → 暗転）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/23
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Common/GameMath.h"




// クラスの定義 ===========================================================
/**
 * @brief プレイヤーがやられたときの演出（約3.4秒。終わったらリザルトへ。文字は出さない）
 *
 *   0.0〜0.4秒 時間が止まる。画面が赤く光り、ふちが赤黒くなる
 *   0.4〜2.0秒 巫女が、のけぞって → ひざをついて → 前に崩れて倒れる（player_defeat.png の16コマ。1.2秒まではスロー）
 *   1.2〜2.6秒 倒れた巫女の体から、青い霊力の光の粒が抜けて昇る。巫女の絵がだんだん暗くなる
 *   2.4〜3.2秒 画面全体がゆっくり暗くなる
 *
 * 使い方（GameScene の中で）
 *   Start()        …… やられた瞬間に1回
 *   Update()       …… やられている間、毎フレーム
 *   GetTimeScale() …… プレイヤーの更新に渡す時間にかける（止まる・スロー）
 *   GetFallRate() / GetBrightness() …… Player::SetDefeatLook() に渡す（倒れ具合・明るさ）
 *   RenderGlow()   …… プレイヤーのあとに描く（抜けていく霊力の光。加算）
 *   RenderFront()  …… HUD のあとに描く（赤い光・ふちの赤黒さ・暗転）
 */
class PlayerDefeat
{
public:
	PlayerDefeat();

	void Start();                     // 演出を最初から始める
	void Update(float elapsedTime);   // 時間を進める

	void RenderGlow(Vector2D bodyCenter);   // 体から抜けていく霊力の光（加算）
	void RenderFront();                     // 赤い光・ふちの赤黒さ・暗転

	float GetTimeScale() const;    // プレイヤーの時間の速さ（0.0＝止まる、スロー、1.0＝ふつう）
	float GetFallRate() const;     // 倒れるアニメの進み具合（0.0＝1コマ目 → 1.0＝最後のコマ）
	float GetBrightness() const;   // 巫女の絵の明るさ（1.0＝ふつう → だんだん暗く）
	bool  IsFinished() const;      // 演出が終わったか（リザルトへ進んでいい）

private:
	static float Rate(float time, float start, float length);   // start から length 秒かけて 0.0 → 1.0

	static constexpr float FREEZE_TIME = 0.4f;    // 止まっている時間[秒]
	static constexpr float SLOW_END    = 1.2f;    // スローが終わる時間[秒]
	static constexpr float SLOW_SCALE  = 0.35f;   // スローの速さ
	static constexpr float FALL_TIME   = 1.6f;    // 倒れるアニメ（16コマ）にかける時間[秒]
	static constexpr float SOUL_START  = 1.2f;    // 霊力が抜け始める時間[秒]
	static constexpr float DARK_START  = 2.4f;    // 画面が暗くなり始める時間[秒]
	static constexpr float TOTAL_TIME  = 3.4f;    // 演出の長さ[秒]

	float m_timer;   // 始まってからの時間[秒]
};
