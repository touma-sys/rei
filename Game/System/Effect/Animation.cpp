/**
 * @file   Animation.cpp
 *
 * @brief  スプライトシートのアニメーション（時間でコマを進める）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "Game/System/Effect/Animation.h"

/**
 * @brief デフォルトコンストラクタ（最初は「1段目・1コマだけ・くり返す」状態＝1コマ目を表示するだけ）
 *
 * @param なし
 */
Animation::Animation()
	: m_row{ 0 }
	, m_frameCount{ 1 }
	, m_frameTime{ 0.1f }
	, m_isLoop{ true }
	, m_frame{ 0 }
	, m_timer{ 0.0f }
{
}

/**
 * @brief アニメーションを最初から再生する
 *
 * @param[in] row 何段目の絵を使うか（0から）
 * @param[in] frameCount 何コマあるか
 * @param[in] frameTime 1コマを何秒見せるか
 * @param[in] isLoop true：くり返す / false：1回だけ（最後のコマで止まる）
 *
 * @return なし
 */
void Animation::Play(int row, int frameCount, float frameTime, bool isLoop) {
	// 設定を覚える
	m_row = row;
	m_frameCount = frameCount;
	m_frameTime = frameTime;
	m_isLoop = isLoop;

	// 最初のコマから、時間も0から
	m_frame = 0;
	m_timer = 0.0f;
}

/**
 * @brief 時間を進めて、コマを進める（毎フレーム呼ぶ）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void Animation::Update(float elapsedTime) {
	m_timer += elapsedTime;   // 時間を進める

	if (m_timer >= m_frameTime) {   // 今のコマを見せ終わったら
		m_timer = 0.0f;             // 次のコマの時間を0から数える
		m_frame++;                  // 次のコマへ進む

		if (m_frame >= m_frameCount) {   // 最後のコマを超えたら
			if (m_isLoop) {
				m_frame = 0;                  // くり返す → 最初のコマへ
			}
			else {
				m_frame = m_frameCount - 1;   // 1回だけ → 最後のコマで止める
			}
		}
	}
}

/**
 * @brief 何段目の絵かを取得する
 *
 * @param なし
 *
 * @return 段の番号（0から）
 */
int Animation::GetRow() const {
	return m_row;
}

/**
 * @brief 今何コマ目かを取得する
 *
 * @param なし
 *
 * @return コマの番号（0から）
 */
int Animation::GetFrame() const {
	return m_frame;
}