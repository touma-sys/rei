#pragma once

class Pause
{
public:
	Pause();             // コンストラクタ（初期値を入れる）
	void Update();
	bool IsPaused();
	void Render();

private:
	bool    m_isPaused;       // ポーズ中かどうか
	int	m_oldPKey;   // 前のフレームで P を押していたか
};