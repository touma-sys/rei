/**
 * @file   Animation.h
 *
 * @brief  スプライトシートのアニメーション（時間でコマを進める）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once

// スプライトシートの「1段」を、時間でコマ送りするクラス
class Animation
{
public:
	Animation();

	void Play(int row, int frameCount, float frameTime, bool isLoop);   // 最初から再生する
	void Update(float elapsedTime);   // 時間を進める（毎フレーム呼ぶ）

	int GetRow() const;     // 何段目か
	int GetFrame() const;   // 今何コマ目か

private:
	// 設定
	int   m_row;          // 何段目の絵を使うか
	int   m_frameCount;   // 何コマあるか
	float m_frameTime;    // 1コマを何秒見せるか
	bool  m_isLoop;       // 最後まで行ったら最初に戻るか

	// 毎フレーム変わる
	int   m_frame;        // 今何コマ目か
	float m_timer;        // 今のコマを見せ始めてから何秒たったか
};