#pragma once
#include "GameMath.h"
#include "SkillSelector.h"
#include "BTSequence.h"
#include "BTWait.h"
#include "BTWarpSign.h" 
#include "BTWarp.h"
#include "BTBackStep.h"
#include"BTRush.h"
#include <memory>

class Boss
{
public:
	Boss();
	void Initialize(Vector2D startPositio);

	// 更新処理
	void Update(float elapsedTime, Vector2D playerPosition);

	// 描画処理
	void Render() const;

	Rect GetRect();
	void TakeDamage(int damage);
	bool IsAlive();
	void Deactivate();
	Vector2D GetPosition();
	void SetPosition(Vector2D target);

	// ワープ用の窓口
	void SetWarpTarget(Vector2D target);
	Vector2D GetWarpTarget();
	void ShowSign();
	void HideSign();

	static constexpr float BOSS_ABILITY = 0.05f; // ボスの技の変わる速さ（テスト用に短め）
	static constexpr float RADIUS = 30.0f;       // ※前の数字を覚えていたら、それに直してください
    Vector2D GetPlayerPosition();

private:
	Vector2D m_Bossposition; // ボスの位置
	bool m_isAlive;          // 生きているか
	int m_BossHP;            // ボスの体力

	int m_attackIndex;       // ボスの今の技
	int m_previousAttack;    // ボスの前の技
	float m_bossTimer;       // ボスの技のタイマー
	SkillSelector m_skillSelector;

	int m_selectCount;       // 技を選んだ回数
	int m_sameCount;         // 前と同じ技だった回数

	bool m_isSign;           // 予兆を表示しているか
	Vector2D m_warpTarget;   // ワープの行き先

	BTSequence m_testSequence; // テスト用シーケンス
	Vector2D m_playerPosition;
};