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
 * @param[in] phase 今の形態（1〜3）。形態ごとに別の確率表を使う
 *
 * @return 次の技の番号（0:召喚 1:弾幕 2:突撃）
 */
int SkillSelector::SelectNext(int previousAttack, bool hasMinion, int phase)
{
	// 形態の番号（1〜3）を、表の番号（0〜2）にする
	int table = phase - 1;
	if (table < 0) {
		table = 0;
	}
	if (table > 2) {
		table = 2;
	}

	if (previousAttack < 0) {
		return Roll(FIRST_TABLE[table]);
	}
	int row = previousAttack * 2;
	if (hasMinion) {
		row += 1;
	}
	return Roll(TABLE[table][row]);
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
