/**
 * @file   ResultData.h
 *
 * @brief  ボス戦の結果（タイム・被ダメージ・必殺技の回数・ランク）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// 多重インクルードの防止 =================================================
#pragma once




// クラスの定義 ===========================================================
/**
 * @brief ボス戦の結果
 *
 * 場面は切りかわると消えてしまうので、GameScene が終わる前にここへ書いて、
 * ResultScreen がここから読む（ImageManager と同じ、どこからでも使える1つだけのクラス）。
 *
 * ランクの決め方（100点から引いていく）
 *   ・タイム：TARGET_TIME 秒をこえたら、10秒ごとに -5
 *   ・受けたダメージ：1につき -10
 *   ・必殺技を使った回数：1回につき -5
 *   → 90点以上 S / 70点以上 A / 50点以上 B / それより下 C
 */
class ResultData
{
public:
	static ResultData& GetInstance();   // 1つだけの結果を取得する

	void Set(bool isClear, float playTime, int damageTaken, int specialCount, int reachedPhase);

	bool  IsClear();          // クリアしたか
	float GetPlayTime();      // かかった時間[秒]
	int   GetDamageTaken();   // 受けたダメージ
	int   GetSpecialCount();  // 必殺技を使った回数
	int   GetReachedPhase();  // どの形態まで行ったか（1〜3）
	int   GetScore();         // 点数（0〜100）
	const wchar_t* GetRank(); // ランク（L"S" / L"A" / L"B" / L"C"）

	static constexpr float TARGET_TIME = 180.0f;   // これより早ければ、タイムで点数が減らない[秒]

private:
	ResultData();   // 外から作れないようにする

	bool  m_isClear;
	float m_playTime;
	int   m_damageTaken;
	int   m_specialCount;
	int   m_reachedPhase;
};
