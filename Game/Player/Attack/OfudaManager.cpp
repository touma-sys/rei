#include "pch.h"
#include "OfudaManager.h"

// i 番目のお札を返す
Ofuda& OfudaManager::GetOfuda(int index)
{
	return  m_ofuda[index];
}
// 全部動かす
void OfudaManager::Update(float timeScale, Vector2D targetPosition, bool toTarge)
{
	for (int i = 0; i < MAX_OFUDA; i++) {
		m_ofuda[i].Update(timeScale, targetPosition, toTarge);
	}
}

// 全部描く
void OfudaManager::Render()
{
	for (int i = 0; i < MAX_OFUDA; i++) {
		m_ofuda[i].Render();
	}
}
// 空いている1枚を探して投げる
void OfudaManager::Fire(Vector2D startPosition, Vector2D direction)
{
	for (int i = 0; i < MAX_OFUDA; i++) {
		if (!m_ofuda[i].IsActive()) {
			m_ofuda[i].Fire(startPosition, direction);
			break;
		}
	}
}