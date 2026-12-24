/**
 * @file   BossClones.cpp
 *
 * @brief  ボスの分身（偽物）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BossClones.h"
#include "Game/Game/Common/Screen.h"
#include <cmath>



// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ（最初は偽物は出ていない）
 *
 * @param なし
 */
BossClones::BossClones()
	: m_positions{}
	, m_isActive{ false }
{
}



/**
 * @brief 偽物を出す（本物やほかの偽物から離れた場所を探して、本物と同じ高さに並べる）
 *
 * @param[in] realPosition 本物のボスの位置
 *
 * @return なし
 */
void BossClones::Spawn(Vector2D realPosition) {
	for (int i = 0; i < MAX_CLONES; i++) {
		float x = realPosition.x;

		// 離れた場所が見つかるまで、何回か試す
		for (int tryCount = 0; tryCount < 20; tryCount++) {
			x = (float)(MARGIN_X + GetRand(Screen::WIDTH - MARGIN_X * 2));

			bool isFar = std::fabs(x - realPosition.x) >= MIN_DISTANCE;   // 本物から離れているか
			for (int j = 0; j < i; j++) {
				if (std::fabs(x - m_positions[j].x) < MIN_DISTANCE) {      // 先に出した偽物から離れているか
					isFar = false;
				}
			}
			if (isFar) {
				break;
			}
		}
		m_positions[i] = Vector2D{ x, realPosition.y };
	}
	m_isActive = true;
}



/**
 * @brief 偽物を全部消す
 *
 * @param なし
 *
 * @return なし
 */
void BossClones::Clear() {
	m_isActive = false;
}



/**
 * @brief 偽物が出ているかを取得する
 *
 * @param なし
 *
 * @return true：出ている / false：出ていない
 */
bool BossClones::IsActive() const {
	return m_isActive;
}



/**
 * @brief 偽物の数を取得する
 *
 * @param なし
 *
 * @return 偽物の数（出ていなければ 0）
 */
int BossClones::GetCount() const {
	return m_isActive ? MAX_CLONES : 0;
}



/**
 * @brief index 番目の偽物の位置を取得する
 *
 * @param[in] index 何番目か（0 から）
 *
 * @return 偽物の位置
 */
Vector2D BossClones::GetPosition(int index) const {
	return m_positions[index];
}
