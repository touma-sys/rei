/**
 * @file   Stage.cpp
 *
 * @brief  ステージ（地面・足場）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

 // ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Stage.h"
#include"Game/Game/Common/Screen.h"
#include"Game/System/Manager/ImageManager.h"
#include <cmath>   // 背景の呼吸（sin・fmod）

namespace
{
	// 形態ごとの空気の色（下からの光・霧・光の粒に使う）
	constexpr float TINT_COLOR[3][3] = {
		{  70.0f, 110.0f, 220.0f },   // 第1形態：青白い霊気
		{ 140.0f,  70.0f, 230.0f },   // 第2形態：紫
		{ 230.0f,  50.0f,  70.0f },   // 第3形態：赤
	};
}




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Stage::Stage()
	:m_ground{}
	, m_platforms{ PLATFORM_COUNT }
{

}



/**
 * @brief 初期化処理（地面と足場の位置を決める）
 *
 * @param なし
 *
 * @return なし
 */
void Stage::Initialize() {
	// 足場（x, 上の面のy, 幅, 高さ）。高さ（見た目の厚さ）は、幅 × 77 ÷ 560
	m_platforms[0] = Rect{ 150.0f, 470.0f, 250.0f, 250.0f * 77.0f / 560.0f };   // 左
	m_platforms[1] = Rect{ 880.0f, 470.0f, 250.0f, 250.0f * 77.0f / 560.0f };   // 右
	m_platforms[2] = Rect{ 500.0f, 360.0f, 280.0f, 280.0f * 77.0f / 560.0f };   // 真ん中（高め）

	m_ground.x = 0.0f;
	m_ground.width = Screen::WIDTH;
	m_ground.height = 30;
	m_ground.y = Screen::HEIGHT - m_ground.height - 100;
}



/**
 * @brief 更新処理
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void Stage::Update(float elapsedTime) {

}



/**
 * @brief 描画処理（地面と足場）
 *
 * @param なし
 *
 * @return なし
 */
void Stage::Render() {

	int groundImage = ImageManager::GetInstance().Get(L"ground");  // 地面ブロックの画像

	// ブロック1個ぶんの間隔（幅＋すき間）
	int step = BLOCK_WIDTH + GAP;

	// ステージの端まで足りる個数を計算する（割り算の切り上げ）
	int blockCount = (STAGE_WIDTH - START_X + step - 1) / step;

	for (int i = 0; i < blockCount; i++) {
		int x = START_X + i * step;
		DrawGraph(x, GROUND_Y, groundImage, TRUE);
	}

	// ブロックの下から画面の下までを、地面の一番下と同じ暗い色で埋める
	DrawBox(START_X, GROUND_Y + (int)BLOCK_HEIGHT, STAGE_WIDTH, Screen::HEIGHT, GetColor(21, 19, 40), TRUE);

	// 足場（同じ画像を、それぞれの位置と大きさに引き伸ばして描く）
	int handle = ImageManager::GetInstance().Get(L"platform");
	for (int i = 0; i < PLATFORM_COUNT; i++) {
		Rect p = m_platforms[i];
		// 左上が (p.x, p.y)、右下は (p.x + 幅, p.y + 高さ)
		DrawExtendGraph((int)p.x, (int)p.y, (int)(p.x + p.width), (int)(p.y + p.height), handle, TRUE);
	}
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void Stage::Finalize() {

}



/**
 * @brief 地面の高さを取得する
 *
 * @param なし
 *
 * @return 地面の高さ
 */
float Stage::GetGroundY() {
	return  (float)GROUND_Y;  // 描いている地面の上面と同じ値を返す
}



/**
 * @brief 足場が何枚あるかを取得する
 *
 * @param なし
 *
 * @return 足場の数
 */
int Stage::GetPlatformCount() {
	return PLATFORM_COUNT;
}



/**
 * @brief index 枚目の足場を取得する
 *
 * @param[in] index 何枚目か（0 〜 PLATFORM_COUNT - 1）
 *
 * @return 足場（x, y＝上の面, width, height）
 */
Rect Stage::GetPlatform(int index) {
	return m_platforms[index];
}



/**
 * @brief 背景の時間を進める（ヒットストップや登場演出の間も、本当の時間で動かす）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 * @param[in] phase       ボスの形態（1〜3。空気の色が、その形態の色へ少しずつ変わる）
 *
 * @return なし
 */
void Stage::UpdateBackground(float elapsedTime, int phase) {
	m_bgTime += elapsedTime;

	// 形態の色へ、少しずつ近づける（いきなり変わらないように）
	if (phase < 1) {
		phase = 1;
	}
	if (phase > 3) {
		phase = 3;
	}
	float rate = TINT_CHANGE_SPEED * elapsedTime;
	if (rate > 1.0f) {
		rate = 1.0f;
	}
	for (int i = 0; i < 3; i++) {
		m_tint[i] += (TINT_COLOR[phase - 1][i] - m_tint[i]) * rate;   // 今の色と目標の色の差を、少しずつ縮める
	}
}



/**
 * @brief 背景を描く（ゆっくり呼吸するように大きく・小さくなり、左右にほんの少し流れる）
 *
 * @param なし
 *
 * @return なし
 */
void Stage::RenderBackground() {
	// 呼吸：BREATH_MIN 倍 〜 BREATH_MAX 倍を、ゆっくり行き来する
	float breath = 0.5f + 0.5f * std::sin(m_bgTime * BREATH_SPEED);   // 0.0 〜 1.0
	float scale  = BREATH_MIN + (BREATH_MAX - BREATH_MIN) * breath;

	// 左右にほんの少し流れる（呼吸と速さをずらすと、同じ動きのくり返しに見えにくい）
	float driftX = std::sin(m_bgTime * DRIFT_SPEED) * DRIFT_X;

	// 画面の真ん中を中心に広げる
	float w = Screen::WIDTH * scale;
	float h = Screen::HEIGHT * scale;
	float x = (Screen::WIDTH - w) * 0.5f + driftX;
	float y = (Screen::HEIGHT - h) * 0.5f;

	// DrawExtendGraphF：小数の位置で描けるので、1ピクセルずつカクカク動かない
	int bgImage = ImageManager::GetInstance().Get(L"bg");
	DrawExtendGraphF(x, y, x + w, y + h, bgImage, FALSE);

	// 背景の空気（どれも加算で重ねる）
	RenderAmbient();   // 下から立ちのぼる光
	RenderFog();       // 地面の近くを流れる霧
	RenderMotes();     // 漂って昇っていく光の粒
}



/**
 * @brief 下から立ちのぼる光を描く（加算。1行ずつ強さを変えるので、帯の線が出ない）
 *
 * @param なし
 *
 * @return なし
 */
void Stage::RenderAmbient() {
	constexpr int   AMBIENT_HEIGHT = 320;     // 光がとどく高さ[ピクセル]
	constexpr float AMBIENT_MAX    = 70.0f;   // 一番下の行の強さ（0〜255）
	unsigned int color = GetColor((int)m_tint[0], (int)m_tint[1], (int)m_tint[2]);

	for (int i = 0; i < AMBIENT_HEIGHT; i++) {
		float t = (float)i / AMBIENT_HEIGHT;   // 0.0（光の上の端）→ 1.0（画面の一番下）
		int alpha = (int)(AMBIENT_MAX * t * t);   // 上の端はほぼ0から、ゆっくり始まる
		if (alpha <= 0) {
			continue;
		}
		int y = Screen::HEIGHT - AMBIENT_HEIGHT + i;
		SetDrawBlendMode(DX_BLENDMODE_ADD, alpha);
		DrawLine(0, y, Screen::WIDTH, y, color);
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief 地面の近くを流れる霧を描く（加算。うすい楕円を小さくしながら重ねて、ふちのない霧にする）
 *
 * @param なし
 *
 * @return なし
 */
void Stage::RenderFog() {
	constexpr int FOG_COUNT  = 6;   // 霧のかたまりの数
	constexpr int FOG_LAYERS = 6;   // 1つの霧に重ねる楕円の数（多いほどなめらか）
	unsigned int color = GetColor((int)(m_tint[0] * 0.7f), (int)(m_tint[1] * 0.7f), (int)(m_tint[2] * 0.7f));

	SetDrawBlendMode(DX_BLENDMODE_ADD, 14);   // 1枚ずつは、とてもうすく
	for (int i = 0; i < FOG_COUNT; i++) {
		float rx    = 260.0f + 40.0f * (i % 3);   // 横の大きさ（かたまりごとに少し変える）
		float ry    = 40.0f + 8.0f * (i % 2);     // 縦の大きさ
		float speed = 15.0f + 6.0f * i;           // 流れる速さ[1秒あたり]（かたまりごとに変える）

		// 右へ流れて、画面の右の外まで行ったら、左の外から出直す（fmod で 0〜range をくり返す）
		float range = Screen::WIDTH + rx * 2.0f;
		float x = std::fmod(i * 310.0f + m_bgTime * speed, range) - rx;
		float y = 500.0f + 22.0f * (i % 3) + 6.0f * std::sin(m_bgTime * 0.5f + i);   // ゆっくり上下にゆれる

		for (int k = 0; k < FOG_LAYERS; k++) {
			float s = 1.0f - (float)k / FOG_LAYERS;   // 外側から順に小さくしていく
			DrawOvalAA(x, y, rx * s, ry * s, 40, color, TRUE);
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief 漂って昇っていく光の粒を描く（加算。時間から位置を計算するので、粒を覚えておく配列はいらない）
 *
 * @param なし
 *
 * @return なし
 */
void Stage::RenderMotes() {
	constexpr int MOTE_COUNT = 30;   // 粒の数
	unsigned int glow = GetColor((int)m_tint[0], (int)m_tint[1], (int)m_tint[2]);
	auto lighten = [](float c) { return (c + 130.0f > 255.0f) ? 255 : (int)(c + 130.0f); };   // 芯は明るい色にする
	unsigned int core = GetColor(lighten(m_tint[0]), lighten(m_tint[1]), lighten(m_tint[2]));

	for (int i = 0; i < MOTE_COUNT; i++) {
		// 粒ごとにばらばらの値（番号から決めるので、毎フレーム同じ粒は同じ動きになる）
		float speed = 18.0f + std::fmod(i * 37.0f, 30.0f);              // 昇る速さ[1秒あたり]
		float baseX = std::fmod(i * 173.7f, (float)Screen::WIDTH);      // 横の位置
		float size  = 1.5f + std::fmod(i * 0.37f, 1.5f);                // 大きさ

		// 下から上へ昇って、上の外まで行ったら下から出直す
		float range = Screen::HEIGHT + 40.0f;
		float y = Screen::HEIGHT + 20.0f - std::fmod(i * 97.0f + m_bgTime * speed, range);
		float x = baseX + 14.0f * std::sin(m_bgTime * 1.1f + i * 0.9f);   // 左右にゆらゆら

		float twinkle = 0.5f + 0.5f * std::sin(m_bgTime * 2.5f + i * 1.3f);   // またたき（0.0〜1.0）
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(40.0f + 50.0f * twinkle));
		DrawCircleAA(x, y, size * 4.0f, 16, glow, TRUE);    // ぼんやりした光
		SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(140.0f + 100.0f * twinkle));
		DrawCircleAA(x, y, size, 12, core, TRUE);           // 芯
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}
