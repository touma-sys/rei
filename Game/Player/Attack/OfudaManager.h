/**
 * @file   OfudaManager.h
 *
 * @brief  お札をまとめて管理するに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include "Ofuda.h"

class OfudaManager
{
public:
	static constexpr int MAX_OFUDA = 10;   // 最大何枚
	void Render();           // 全部描く
	Ofuda &GetOfuda(int index);   // i 番目のお札を取り出す
	void Update(float timeScale, Vector2D targetPosition, bool toTarge);
	void Fire(Vector2D startPosition, Vector2D direction);
private:
	Ofuda m_ofuda[MAX_OFUDA];
};