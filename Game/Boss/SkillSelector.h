#pragma once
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

