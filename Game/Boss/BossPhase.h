#pragma once

// ボスの形態（第1〜第3）と、形態が切りかわるまでの時間を管理するクラス
class BossPhase
{
public:
	static constexpr int LAST_PHASE = 3;   // 最後の形態

	BossPhase();

	void StartFrom(int phase);        // その形態から始める（「この形態から再挑戦」で使う）
	void OnHPZero();                  // 体力が0になったときに Boss が呼ぶ（最後の形態でなければ、切りかわりを始める）
	void Update(float elapsedTime);   // タイマーを進める（切りかわりが終わったら、次の形態にする）

	int  GetPhase() const;            // 今何形態目か（1〜3）
	bool IsChanging() const;          // 今、形態が切りかわっている途中か（崩れて復活する間・変身する間）
	bool IsLastPhase() const;         // 最後の形態か
	bool IsJustChanged();             // 今のフレームで切りかわりが終わったか（体力を戻す合図）

private:
	static constexpr float CHANGE_TIME = 2.0f;   // 切りかわりにかかる時間[秒]

	int   m_phase;          // 今何形態目か（1〜3）
	float m_changeTimer;    // 切りかわり終わるまでの残り時間（0より大きい間は切りかわり中）
	bool  m_justChanged;    // 今のフレームで切りかわりが終わったか
};