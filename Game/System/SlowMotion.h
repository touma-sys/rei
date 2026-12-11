/**
 * @file   SlowMotion.h
 *
 * @brief  スロー演出に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/11
 */

// 多重インクルードの防止 =================================================
#pragma once




// クラスの定義 ===========================================================
/**
 * @brief しばらくの間、ゲームの時間をゆっくりにする演出（必殺技がボスに当たったときなど）
 */
class SlowMotion
{
public:
	SlowMotion();

	void  Start(float duration, float scale);   // スローを始める（何秒・何倍の速さ）
	void  Update(float elapsedTime);            // 残り時間を減らす（本当の時間で）
	float GetScale();                           // 今の時間の速さ（スローでないときは 1.0）

private:
	float m_timer;   // スローの残り時間[秒]
	float m_scale;   // スロー中の時間の速さ（0.3 なら 0.3倍）
};
