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
#include"Game/Game/Screen.h"
#include"Game/System/ImageManager.h"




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