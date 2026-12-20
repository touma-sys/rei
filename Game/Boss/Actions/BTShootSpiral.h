/**
 * @file   BTShootSpiral.h
 *
 * @brief  回りながら弾を出し続ける（らせん）ノードに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Boss/Core/BTNode.h"

// クラスの宣言 ===========================================================
class Boss;

// クラスの定義 ===========================================================
/**
 * @brief 向きを少しずつ回しながら、決まった間隔で弾を出し続ける（時間が来たら Success）
 */
class BTShootSpiral : public BTNode
{
public:
	BTShootSpiral(Boss& boss, float duration, float interval, int arms, float speed, float turnSpeed);
	Execution Run(float elapsedTime) override;
	void Reset() override;   // 撃ち始める前に戻す

private:
	Boss& m_boss;
	float m_duration;    // 撃ち続ける時間[秒]
	float m_interval;    // 何秒ごとに撃つか
	int   m_arms;        // 1回に何方向へ撃つか（らせんの腕の数）
	float m_speed;       // 弾の速さ[1秒あたり]
	float m_turnSpeed;   // 向きが回る速さ[ラジアン/秒]
	float m_timer;       // 撃ち始めてからの時間[秒]
	float m_shotTimer;   // 次に撃つまでの残り時間[秒]
	float m_angle;       // 今の向き（だんだん回る。次に使うときも続きから回す）
};
