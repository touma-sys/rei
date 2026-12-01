#include "pch.h"
#include "SpecialOfuda.h"

 SpecialOfuda::SpecialOfuda() {

}
// 描画処理
void SpecialOfuda::Render()  {
	if (m_isActive) {
		DrawCircle((int)m_position.x, (int)m_position.y, (int)RADIUS, GetColor(255,255,255), TRUE);
	}
}
int SpecialOfuda::GetDamage() {
	return DAMAGE;
}

