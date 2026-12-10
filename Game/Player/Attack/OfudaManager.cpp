/**
 * @file   OfudaManager.cpp
 *
 * @brief  お札をまとめて管理するに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "OfudaManager.h"

/**
 * @brief i 番目のお札を取得する
 *
 * @param[in] index 何番目か
 *
 * @return お札
 */
Ofuda& OfudaManager::GetOfuda(int index)
{
	return  m_ofuda[index];
}

/**
 * @brief 全部のお札を動かす
 *
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 * @param[in] targetPosition 狙う相手の位置
 * @param[in] toTarge true：相手を狙う / false：狙わない
 *
 * @return なし
 */
void OfudaManager::Update(float timeScale, Vector2D targetPosition, bool toTarge)
{
	for (int i = 0; i < MAX_OFUDA; i++) {
		m_ofuda[i].Update(timeScale, targetPosition, toTarge);
	}
}

/**
 * @brief 全部のお札を描く
 *
 * @param なし
 *
 * @return なし
 */
void OfudaManager::Render()
{
	for (int i = 0; i < MAX_OFUDA; i++) {
		m_ofuda[i].Render();
	}
}

/**
 * @brief 空いている1枚を探して投げる
 *
 * @param[in] startPosition 投げ始める位置
 * @param[in] direction 投げる向き
 *
 * @return なし
 */
void OfudaManager::Fire(Vector2D startPosition, Vector2D direction)
{
	for (int i = 0; i < MAX_OFUDA; i++) {
		if (!m_ofuda[i].IsActive()) {
			m_ofuda[i].Fire(startPosition, direction);
			break;
		}
	}
}