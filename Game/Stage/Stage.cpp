/**
 * @file   Stage.cpp
 *
 * @brief  ステージ（地面）に関するソースファイル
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
	:m_ground()
{

}



/**
 * @brief 初期化処理
 *
 * @param なし
 *
 * @return なし
 */
void Stage::Initialize() {
	m_ground.x = 0.0f;
	m_ground.width = Screen::WIDTH;
	m_ground.height = 30;
	m_ground.y = Screen::HEIGHT-m_ground.height-100;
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
 * @brief 描画処理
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
		//DrawBox((int)m_ground.x, (int)m_ground.y, (int)m_ground.x + 400, (int)m_ground.y + 40, GetColor(100,100,100), TRUE);
	}

	// ブロックの下から画面の下までを、地面の一番下と同じ暗い色で埋める
	DrawBox(START_X, GROUND_Y + (int)BLOCK_HEIGHT, STAGE_WIDTH, Screen::HEIGHT, GetColor(21, 19, 40), TRUE);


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
