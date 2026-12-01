/**
 * @file   Hitstop.h
 *
 * @brief  ヒットストップに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// クラスの定義 ===========================================================
/**
 * @brief 攻撃が当たった瞬間にゲームを一瞬止める演出
 */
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
