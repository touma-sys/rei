/**
 * @file   BossFlinching.h
 *
 * @brief  ボスの怯み（怯みの時間と、怯みが効かない時間）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
class Boss;
class BossFlinching

{
public:
	BossFlinching();
	void Start();                     // ① 怯ませる（ダッシュが当たったときに呼ぶ）
	void Update(float elapsedTime);   // ② タイマーを進める（毎フレーム呼ぶ）
	bool IsStaggering() const;        // ③ 今怯んでいるか（ビヘイビアツリーが聞く）

private:
	static constexpr float STAGGER_TIME = 1.5f;   // 怯む時間[秒]
	static constexpr float IMMUNE_TIME = 2.5f;   // 怯みのあと、怯みが効かない時間[秒]
	
	float m_staggerTimer;   // 怯みの残り時間（0より大きい間は怯み中）
	float m_immuneTimer;    // 怯みが効かない残り時間（0より大きい間は怯まない）
};

