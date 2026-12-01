/**
 * @file   SkillSelector.h
 *
 * @brief  ボスの技選び（マルコフ連鎖）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// クラスの定義 ===========================================================
/**
 * @brief マルコフ連鎖で、前の技と雑魚の有無から次の技（召喚／弾幕／突撃）を選ぶ
 */
class SkillSelector
{
public:
	  int SelectNext(int previousAttack, bool hasMinion);
private:
	//ボスの確率のやつ
	int Roll(const int probabilities[3]);
	static constexpr int FIRST_TABLE[3] = { 50, 25, 25 };   // 最初の行動
	static constexpr int TABLE[6][3] = {
	{ 10,45,45 },   // 召喚のあと・雑魚いない
	{ 0,50,50 },   // 召喚のあと・雑魚いる
	{ 45,10,45 },   // 弾幕のあと・雑魚いない
	{ 0,30,70 },   // 弾幕のあと・雑魚いる
	{ 45,45,10 },   // 突進のあと・雑魚いない
	{ 0,70,30 },   // 突進のあと・雑魚いる
};
};

