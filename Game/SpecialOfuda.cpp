#include "pch.h"
#include "SpecialOfuda.h"

void SpecialOfuda::Initialize() {

}
// 更新処理
void SpecialOfuda::Update() {

}

// 描画処理
void SpecialOfuda::Render()  {
	if (m_isActive) {
		DrawCircle((int)m_position.x, (int)m_position.y, (int)RADIUS, GetColor(255,255,255), TRUE);
	}
}

// 終了処理
void SpecialOfuda::Fire() {

}