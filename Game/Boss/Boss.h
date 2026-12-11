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
#include"Game/System/Animation.h"
#include "BossBullets.h"
#include "BossAI.h"
#include "Actions/BossFlinching.h"
#include "BossPhase.h"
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
	int GetPhase();   // 今何形態目か（1〜3）（ツリーのノードが聞く）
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
	// 突撃用の窓口
	void SetRushing(bool isRushing);   // 突撃中かを切りかえる（BTRush が呼ぶ）
	bool HitBullet(Rect target);
	bool IsChangingPhase();   // 今、形態が切りかわっている途中か（ツリーのノードが聞く）  ← 追加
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
	Animation m_Animation;
	BossPhase m_phase;
	// ===== アニメーション =====
	static constexpr int ANIM_IDLE    = 0;   // 待機（boss.png 1段目）
	static constexpr int ANIM_SUMMON  = 1;   // 召喚（boss.png 2段目）
	static constexpr int ANIM_BARRAGE = 2;   // 弾幕（boss.png 3段目）
	static constexpr int ANIM_RUSH    = 3;   // 突撃（boss.png 4段目）
	static constexpr int ANIM_FLINCH  = 4;   // 怯み（boss2.png 1段目）
	static constexpr int ANIM_WARP    = 5;   // ワープ（boss2.png 2段目）
	static constexpr int ANIM_DEFEAT  = 6;   // 撃破（boss2.png 3段目）
	static constexpr int MAX_HP = 10;   // 1つの形態の体力
	void UpdateAnimationState();   // 今の状態を調べて、変わったらアニメーションを再生し直す

	int  m_animState = -1;       // 今のアニメーションの状態（-1＝まだ何も再生していない）
	bool m_isRushing = false;    // 突撃中か
	// ===== 倒れたときに落ちる・復活して浮き上がる =====
	static constexpr float FALL_GRAVITY = 2000.0f;   // 落ちるときの重力
	static constexpr float RISE_SPEED = 300.0f;      // 浮き上がる速さ[1秒あたり]

	void UpdateFallAndRise(float elapsedTime, float groundY);   // 落ちる・浮き上がる処理

	float m_fallSpeed = 0.0f;   // 今の落ちる速さ
	float m_floatY = 0.0f;      // 浮き上がって戻る高さ（崩れ始めたときの高さ）
	bool  m_isRising = false;   // 元の高さまで浮き上がっている途中か
};