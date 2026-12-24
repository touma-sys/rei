/**
 * @file   TutorialGuide.h
 *
 * @brief  チュートリアルの進み方（今のステップ・説明文・クリア条件）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// 多重インクルードの防止 =================================================
#pragma once




// クラスの定義 ===========================================================
/**
 * @brief チュートリアルの進み方を管理する
 *
 * 今どのステップか・どこまでできたか（進み具合）を持ち、
 * 目標に届いたら「OK!」を少し出してから次のステップへ進める。
 * 何をしたら進むかは TutorialScene が数えて、AddProgress / SetProgress で知らせる。
 */
class TutorialGuide
{
public:
	// ステップの番号（この順に進む）
	static constexpr int STEP_MOVE         = 0;   // 左右に移動
	static constexpr int STEP_JUMP         = 1;   // ジャンプ
	static constexpr int STEP_DASH         = 2;   // ダッシュ
	static constexpr int STEP_DASH_THROUGH = 3;   // ダッシュで突き抜けて祓う
	static constexpr int STEP_OFUDA        = 4;   // お札で倒す
	static constexpr int STEP_SPECIAL      = 5;   // 必殺技
	static constexpr int STEP_BATTLE       = 6;   // 実戦
	static constexpr int STEP_FINISHED     = 7;   // 全部終わった
	static constexpr int STEP_COUNT        = 7;   // ステップの数（終わりは数えない）

	TutorialGuide();

	void Initialize();
	void Update(float elapsedTime);   // 「OK!」の時間を進めて、終わったら次のステップへ
	void Render();                    // 説明文・進み具合・「OK!」を描く
	void Finalize();

	void AddProgress(float amount);   // 進み具合を足す（ジャンプした、など）
	void SetProgress(float value);    // 進み具合を決める（倒した数、など）

	int  GetStep();         // 今のステップ
	bool IsJustStarted();   // ステップが始まった瞬間か（1回読んだら false に戻る）
	bool IsShowingOK();     // 「OK!」を出している途中か
	bool IsFinished();      // 全部終わったか

private:
	static constexpr float OK_TIME = 1.0f;   // 「OK!」を出す時間[秒]

	int   m_step;          // 今のステップ
	float m_progress;      // 今のステップの進み具合
	float m_okTimer;       // 「OK!」を出す残り時間[秒]（0より大きい間は出している）
	bool  m_justStarted;   // ステップが始まった瞬間の合図
	int   m_font;          // 説明文のフォント
	int   m_bigFont;       // 「OK!」のフォント
};
