/**
 * @file   SkillSelector.cpp
 *
 * @brief  ボスの技選び（マルコフ連鎖）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "SkillSelector.h"




// メンバ関数の定義 =======================================================
/**
 * @brief 前の技と雑魚の有無から、遷移表の確率で次の技を選ぶ
 *
 * @param[in] previousAttack 前の技の番号（-1 なら最初）
 * @param[in] hasMinion 雑魚がいるか
 *
 * @return 次の技の番号（0:召喚 1:弾幕 2:突撃）
 */
int SkillSelector::SelectNext(int previousAttack, bool hasMinion)
{
	if (previousAttack < 0) {
		return Roll(FIRST_TABLE);
	}

	int row = previousAttack * 2;
	if (hasMinion) {
		row += 1;
	}

	return Roll(TABLE[row]);
}



/**
 * @brief 確率の表から1つを抽選する
 *
 * @param[in] 3 3
 *
 * @return 当たった番号（0〜2）
 */
int SkillSelector::Roll(const int probabilities[3])
{
	int roll = GetRand(99);
	for (int i = 0; i < 3; i++) {
		if (roll < probabilities[i]) {
			return i;
		}
		roll -= probabilities[i];
	}
	
	return 0;
}
