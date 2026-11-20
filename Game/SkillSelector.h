#pragma once
class SkillSelector
{
public:	void Initialize();

	  // 更新処理
	  void Update(float elapsedTime);

	  // 描画処理
	  void Render()const;

private:
	//ボスの確率のやつ
	static constexpr int TABLE[6][3] = {
	{ 10, 45, 45 },   // 召喚のあと・雑魚いない
	{ 0, 50, 50 },   // 召喚のあと・雑魚いる
	{ 45,10,45 },   // 弾幕のあと・雑魚いない
	{ 0,30,70 },   // 弾幕のあと・雑魚いる
	{ 45,45,10 },   // 突進のあと・雑魚いない
	{ 0,70,30 },   // 突進のあと・雑魚いる
};
};

