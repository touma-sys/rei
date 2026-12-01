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
	
	for (int i = 0; i < BLOCK_COUNT; i++) {
		int x = START_X + i * (BLOCK_WIDTH + GAP);
		DrawBox((int)x, (int)GROUND_Y, (int)BLOCK_WIDTH+x, (int)BLOCK_HEIGHT+GROUND_Y, GetColor(100, 100, 100), TRUE);
		//DrawBox((int)m_ground.x, (int)m_ground.y, (int)m_ground.x + 400, (int)m_ground.y + 40, GetColor(100,100,100), TRUE);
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
	return  m_ground.y;
	
}
