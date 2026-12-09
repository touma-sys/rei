/**
 * @file   Boss.h
 *
 * @brief  ボス本体（位置・体力・描画・窓口の関数）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/GameMath.h"
#include "Game/Enemy/Minions.h"
#include"Game/System/ImageManager.h"
#include "BossBullets.h"
#include "BossAI.h"
#include "Actions/BossFlinching.h"
// クラスの定義 ===========================================================
/**
 * @brief ボスの「体」。位置・体力・弾・雑魚・予兆の表示を持ち、行動クラスが使う窓口の関数を用意する
 */
class Boss
{
public:
	Boss();
	void Initialize(Vector2D startPositio);

	// 更新処理
	void Update(float elapsedTime, Vector2D playerPosition, float groundY);

	// 描画処理
	void Render() ;

	Rect GetRect();
	void TakeDamage(int damage);
	bool IsAlive();
	void Deactivate();
	Vector2D GetPosition();
	void SetPosition(Vector2D target);
	void OnHitDash(int dashNumber);   // 当たったダッシュの番号を覚える
	int GetLastHitDash();             // 最後に当たったダッシュの番号
	// ワープ用の窓口
	void SetWarpTarget(Vector2D target);
	Vector2D GetWarpTarget();
	void ShowSign();
	void HideSign();
	void SetSummonCircle(bool isShow);
	void SummonMinion(Vector2D position);
	bool HasMinion() const;
	Enemy& GetMinion(int index);
	static constexpr float RADIUS = 30.0f;   // ボスの大きさ（当たり判定の半径）
    Vector2D GetPlayerPosition();
	// 弾幕用の窓口
	void SetCharging(bool isCharging);
	void FireBullet(Vector2D position, Vector2D velocity);
	bool IsFlinching();   // 今怯んでいるか（ツリーのノードが聞く）
	bool HitBullet(Rect target);
private:
	Vector2D m_Bossposition; // ボスの位置
	bool m_isAlive;          // 生きているか
	int m_BossHP;            // ボスの体力
	BossBullets m_bullets;   // ボスの弾
	bool m_isCharging;       // 予兆で光っているか
	bool m_isSign;           // 予兆を表示しているか
	Vector2D m_warpTarget;   // ワープの行き先
	int m_lastHitDash;   // 最後に当たったダッシュの番号
	Vector2D m_playerPosition; // プレイヤーの位置（AIが使う）
	BossAI m_ai;               // ボスの頭（ビヘイビアツリー）
	Minions m_minions;       // 呼んだ雑魚
	bool m_isSummonCircle;   // 召喚陣を出しているか
	int m_radius;
	BossFlinching m_bssFlinching;
};