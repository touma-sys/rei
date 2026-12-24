/**
 * @file   ResultData.cpp
 *
 * @brief  ボス戦の結果（タイム・被ダメージ・必殺技の回数・ランク）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/Common/ResultData.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
ResultData::ResultData()
	: m_isClear{ false }
	, m_playTime{ 0.0f }
	, m_damageTaken{ 0 }
	, m_specialCount{ 0 }
	, m_reachedPhase{ 1 }
	, m_continueCount{ 0 }
	, m_isContinueRequested{ false }
{
}



/**
 * @brief 1つだけの結果を取得する
 *
 * @param なし
 *
 * @return 結果
 */
ResultData& ResultData::GetInstance() {
	static ResultData instance;
	return instance;
}



/**
 * @brief 結果を書く（GameScene が、リザルトへ切りかえる前に呼ぶ）
 *
 * @param[in] isClear      クリアしたか
 * @param[in] playTime     かかった時間[秒]
 * @param[in] damageTaken  受けたダメージ
 * @param[in] specialCount 必殺技を使った回数
 * @param[in] reachedPhase どの形態まで行ったか
 * @param[in] continueCount 再挑戦した回数
 *
 * @return なし
 */
void ResultData::Set(bool isClear, float playTime, int damageTaken, int specialCount, int reachedPhase, int continueCount) {
	m_isClear = isClear;
	m_playTime = playTime;
	m_damageTaken = damageTaken;
	m_specialCount = specialCount;
	m_reachedPhase = reachedPhase;
	m_continueCount = continueCount;
}



/**
 * @brief クリアしたかを取得する
 *
 * @param なし
 *
 * @return true：クリア / false：ゲームオーバー
 */
bool ResultData::IsClear() {
	return m_isClear;
}



/**
 * @brief かかった時間を取得する
 *
 * @param なし
 *
 * @return かかった時間[秒]
 */
float ResultData::GetPlayTime() {
	return m_playTime;
}



/**
 * @brief 受けたダメージを取得する
 *
 * @param なし
 *
 * @return 受けたダメージ
 */
int ResultData::GetDamageTaken() {
	return m_damageTaken;
}



/**
 * @brief 必殺技を使った回数を取得する
 *
 * @param なし
 *
 * @return 必殺技を使った回数
 */
int ResultData::GetSpecialCount() {
	return m_specialCount;
}



/**
 * @brief どの形態まで行ったかを取得する
 *
 * @param なし
 *
 * @return 形態（1〜3）
 */
int ResultData::GetReachedPhase() {
	return m_reachedPhase;
}



/**
 * @brief 点数を計算する（100点から、タイム・ダメージ・必殺技の回数で引いていく）
 *
 * @param なし
 *
 * @return 点数（0〜100）
 */
int ResultData::GetScore() {
	int score = 100;

	// タイム：目標をこえたら、10秒ごとに -5
	if (m_playTime > TARGET_TIME) {
		int over = (int)((m_playTime - TARGET_TIME) / 10.0f) + 1;
		score -= over * 5;
	}
	score -= m_continueCount * 15;  // 再挑戦：1回につき -15
	score -= m_specialCount * 5;    // 必殺技：1回につき -5

	if (score < 0) {
		score = 0;
	}
	return score;
}



/**
 * @brief ランクを取得する
 *
 * @param なし
 *
 * @return ランク（L"S" / L"A" / L"B" / L"C"）
 */
const wchar_t* ResultData::GetRank() {
	int score = GetScore();
	if (score >= 90) {
		return L"S";
	}
	if (score >= 70) {
		return L"A";
	}
	if (score >= 50) {
		return L"B";
	}
	return L"C";
}



/**
 * @brief 再挑戦した回数を取得する
 *
 * @param なし
 *
 * @return 再挑戦した回数
 */
int ResultData::GetContinueCount() {
	return m_continueCount;
}



/**
 * @brief 「この形態から再挑戦」を頼む（ResultScreen が、ボス戦へ切りかえる前に呼ぶ）
 *
 * @param なし
 *
 * @return なし
 */
void ResultData::RequestContinue() {
	m_isContinueRequested = true;
}



/**
 * @brief 再挑戦を頼まれていたかを受け取る（GameScene が始まるときに呼ぶ。1回受け取ったら消える）
 *
 * @param なし
 *
 * @return true：再挑戦 / false：最初から
 */
bool ResultData::TakeContinueRequest() {
	bool result = m_isContinueRequested;   // ① 今の合図を覚えておく
	m_isContinueRequested = false;         // ② 合図を消す（次に最初から始めたときに、続きにならないように）
	return result;                         // ③ 覚えておいた値を返す
}
