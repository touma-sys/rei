/**
 * @file   PlayerFlinching.h
 *
 * @brief  プレイヤーの怯み（ノックバック）に関するヘッダファイル
 *
 * @date   2026/12/10
 */

// 多重インクルードの防止 =================================================
#pragma once

// クラスの定義 ===========================================================
/**
 * @brief プレイヤーの怯み（ダメージを受けたら、少しの間操作できなくなって後ろに下がる）
 */
class PlayerFlinching
{
public:
	static constexpr float KNOCKBACK_JUMP = 600.0f;   // ダメージで少し浮く強さ（Player が使う）

	PlayerFlinching();

	void  Start(float pushDir);          // 怯ませる（pushDir の向きに下がる。右なら1、左なら-1）
	void  Update(float elapsedTime);     // タイマーを進める（毎フレーム呼ぶ）
	bool  IsFlinching() const;           // 怯み中か
	float GetKnockbackSpeed() const;     // 今下がる速さ（向きつき。最初が一番強く、だんだん弱くなる）

private:
	static constexpr float FLINCH_TIME = 0.25f;       // 怯む時間[秒]（この間は操作できない）
	static constexpr float KNOCKBACK_SPEED = 450.0f;  // 後ろに下がる最初の速さ[1秒あたり]

	float m_timer;   // 怯みの残り時間[秒]（0より大きい間は怯み中）
	float m_dir;     // 下がる向き（右なら1、左なら-1）
};
