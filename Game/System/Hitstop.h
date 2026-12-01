#pragma once
class Hitstop
{
public:
	Hitstop();
	void Start(float duration);      // ヒットストップを始める（止める時間を受け取る）
	void Update(float elapsedTime);  // 残り時間を減らす
	bool IsStopping();               // 今、止まっているか

	// 終了処理
	void Finalize();
private:
	bool  m_isStopping;   // 止まり中か
	float m_stopTimer;    // あと何秒止まっているか
};
