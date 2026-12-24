/**
 * @file   BossClones.h
 *
 * @brief  ボスの分身（偽物）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Common/GameMath.h"

// クラスの定義 ===========================================================
/**
 * @brief ボスの分身（偽物）の位置を管理する
 */
class BossClones
{
public:
	static constexpr int MAX_CLONES = 2;   // 偽物の数

	BossClones();

	void     Spawn(Vector2D realPosition);   // 偽物を出す（本物から離れた場所に）
	void     Clear();                        // 偽物を全部消す
	bool     IsActive() const;               // 偽物が出ているか
	int      GetCount() const;               // 偽物の数
	Vector2D GetPosition(int index) const;   // index 番目の偽物の位置

private:
	static constexpr int   MARGIN_X = 100;          // 画面の端から、これより内側に出す
	static constexpr float MIN_DISTANCE = 200.0f;   // 本物・ほかの偽物から、これ以上はなす

	Vector2D m_positions[MAX_CLONES];   // 偽物の位置
	bool     m_isActive;                // 偽物が出ているか
};
