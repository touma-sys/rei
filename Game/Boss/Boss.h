#pragma once
#include "Game/Game/GameMath.h"
#include "SkillSelector.h"
#include "Game/Enemy/Minions.h"     // 上に足す"
#include <memory>
#include "BossBullets.h"
#include "Game/Boss/Core/BTSequence.h"
#include "BossAI.h"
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
	void SetSummonCircle(bool isShow);
	void SummonMinion(Vector2D position);
	bool HasMinion() const;
	Enemy& GetMinion(int index);
	static constexpr float BOSS_ABILITY = 0.05f; // ボスの技の変わる速さ（テスト用に短め）
	static constexpr float RADIUS = 30.0f;       // ※前の数字を覚えていたら、それに直してください
    Vector2D GetPlayerPosition();
	// 弾幕用の窓口
	void SetCharging(bool isCharging);
	void FireBullet(Vector2D position, Vector2D velocity);
	bool HitBullet(Rect target);
private:
	Vector2D m_Bossposition; // ボスの位置
	bool m_isAlive;          // 生きているか
	int m_BossHP;            // ボスの体力
	BossBullets m_bullets;   // ボスの弾
	bool m_isCharging;       // 予兆で光っているか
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
	BossAI m_ai;
	Minions m_minions;       // 呼んだ雑魚
	bool m_isSummonCircle;   // 召喚陣を出しているか
};