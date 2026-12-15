/**
 * @file   SpecialOfuda.h
 *
 * @brief  必殺技用のお札（Ofudaを継承）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once




// ヘッダファイルの読み込み ===============================================
#include"Ofuda.h"




// クラスの定義 ===========================================================
/**
 * @brief 必殺技用のお札（Ofudaを継承。プレイヤーのまわりを回ったあと、敵を完全に追いかけて飛ぶ）
 */
class SpecialOfuda
	:public Ofuda
{
public:
	SpecialOfuda();

	int  GetDamage();
	void Appear();                                                                // 出す（まだ飛ばない。まわりを回る用）
	void SetOrbit(Vector2D position, Vector2D moveDirection);                     // まわりを回っているときの位置と向き
	void Launch(Vector2D direction);                                              // 敵を追いかけて飛び始める
	void UpdateHoming(float timeScale, Vector2D targetPosition, bool hasTarget);  // 敵を完全に追いかけて飛ぶ
	bool IsHoming();                                                              // 飛んでいる途中か（当たり判定はこの間だけ）
	void Render() override;                                                       // 進む向きに回して、光らせて描く

	static constexpr int   DAMAGE       = 2;        // 1枚のダメージ（5枚で5）
	static constexpr float HOMING_SPEED = 900.0f;   // 追いかけるときの速さ
	static constexpr float LIFE_TIME    = 3.0f;     // これだけ飛んだら消える[秒]（敵がいないとき用）

private:
	bool  m_isHoming;    // 飛んでいる途中か（false のときは、まわりを回っているだけ）
	float m_lifeTimer;   // 飛び始めてからの時間[秒]
};
