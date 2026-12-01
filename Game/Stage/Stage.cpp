#include "pch.h"
#include "Stage.h"
#include"Game/Game/Screen.h"
Stage::Stage() 
	:m_ground()
{

}
	// 初期化処理
void Stage::Initialize() {
	m_ground.x = 0.0f;
	m_ground.width = Screen::WIDTH;
	m_ground.height = 30;
	m_ground.y = Screen::HEIGHT-m_ground.height-100;
	}

// 更新処理
void Stage::Update(float elapsedTime) {

}

// 描画処理
void Stage::Render() {
	
	for (int i = 0; i < BLOCK_COUNT; i++) {
		int x = START_X + i * (BLOCK_WIDTH + GAP);
		DrawBox((int)x, (int)GROUND_Y, (int)BLOCK_WIDTH+x, (int)BLOCK_HEIGHT+GROUND_Y, GetColor(100, 100, 100), TRUE);
		//DrawBox((int)m_ground.x, (int)m_ground.y, (int)m_ground.x + 400, (int)m_ground.y + 40, GetColor(100,100,100), TRUE);
	}


}

// 終了処理
void Stage::Finalize() {

}
float Stage::GetGroundY() {
	return  m_ground.y;
	
}
