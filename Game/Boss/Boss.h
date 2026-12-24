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
#include "Game/Game/Common/GameMath.h"
#include "Game/Enemy/Minions.h"
#include"Game/System/Manager/ImageManager.h"
#include"Game/System/Effect/Animation.h"
#include "BossBullets.h"
#include "BossAI.h"
#include "Actions/BossFlinching.h"
#include "BossPhase.h"
#include "BossClones.h"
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
	int GetHP();      // 今の体力（HUD の体力バー）
	const wchar_t* GetTitleName();   // 今の形態の二つ名（HUD に出す。形態が進むと変わる）
	int GetMaxHP();   // 1つの形態の体力（HUD の体力バー）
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
	void StartWarpAppear(float time = WARP_APPEAR_TIME);   // 出てくる演出を始める（BTWarp が呼ぶ。登場演出ではゆっくり）
	void UpdateIntro(float elapsedTime);   // 登場演出の間だけ呼ぶ（出てくる演出とアニメーションだけ進める。AIは動かさない）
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
	bool IsChangingPhase();   // 今、形態が切りかわっている途中か（ツリーのノードが聞く）
	bool ConsumePhaseBurst(); // 形態の切りかわりで力が弾けたか（GameScene が受け取る。1回受け取ったら消える）

	// ===== 分身（第2形態から） =====
	void SpawnClones();   // 偽物を出す（第2形態からだけ。BTSpawnClones が呼ぶ）
	void ClearBullets();  // 弾（偽物の弾も）を全部消す（プレイヤーの必殺技の演出中）

	// ===== 大技（第3形態） =====
	static constexpr int ULT_NONE = 0, ULT_CHARGE = 1, ULT_FLASH = 2, ULT_TIRED = 3;   // 大技の段階
	static constexpr float ULT_CHARGE_TIME = 3.0f;   // 溜めの時間[秒]
	static constexpr float ULT_FLASH_TIME  = 0.3f;   // 全画面攻撃の光の時間[秒]
	static constexpr float ULT_TIRED_TIME  = 2.0f;   // 大技のあと疲れて止まる時間[秒]
	static constexpr int   ULT_HP = 3;               // 体力がこれ以下になったら大技
	static constexpr float SAFE_X = 200.0f;          // 安全地帯の中心X（遊びながら調整）
	static constexpr float SAFE_Y = 560.0f;          // 安全地帯の中心Y（地面の近く）
	static constexpr float SAFE_RADIUS = 90.0f;      // 安全地帯の半径

	bool CanUseUltimate();                  // 大技を使えるか（BTUltimate が聞く）
	void SetUltimateState(int state);       // 大技の段階を切りかえる（BTUltimate が呼ぶ）
	void FireUltimate();                    // 全画面攻撃を出す（BTUltimate が呼ぶ）
	bool ConsumeUltimateHit();              // 全画面攻撃が出たか（GameScene が受け取る。1回受け取ったら消える）
	bool IsInSafeZone(Vector2D position);   // その位置が安全地帯の中か

	// ===== 再挑戦 =====
	void StartFromPhase(int phase);   // その形態の始まりから戦う（Initialize のあとに呼ぶ）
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

	// ===== 画面の外に出ない =====
	static constexpr float SCREEN_MARGIN_X   = 70.0f;    // 中心が、画面の左右の端からこれより外に出ない（体の半分くらい）
	static constexpr float SCREEN_MARGIN_TOP = 120.0f;   // 中心が、画面の上からこれより上に行かない（頭が出ない）
	Vector2D ClampToScreen(Vector2D position);           // 画面の中におさめた位置を返す
	// ===== アニメーション =====
	static constexpr int ANIM_IDLE    = 0;   // 待機（boss.png 1段目）
	static constexpr int ANIM_SUMMON  = 1;   // 召喚（boss.png 2段目）
	static constexpr int ANIM_BARRAGE = 2;   // 弾幕（boss.png 3段目）
	static constexpr int ANIM_RUSH    = 3;   // 突撃（boss.png 4段目）
	static constexpr int ANIM_FLINCH  = 4;   // 怯み（boss2.png 1段目）
	static constexpr int ANIM_WARP    = 5;   // ワープ（boss2.png 2段目）
	static constexpr int ANIM_DEFEAT  = 6;   // 撃破（boss2.png 3段目）。今は使っていない（形態の切りかわりは召喚の段を使う）
	static constexpr int ANIM_PURIFY  = 7;   // 浄化（boss_purify_16x1.png。最後に倒されたとき）
	static constexpr int MAX_HP_BY_PHASE[3] = { 10, 10,10 };   // 形態ごとの体力（第1・第2・第3）
	void UpdateAnimationState();   // 今の状態を調べて、変わったらアニメーションを再生し直す
	int  m_animState = -1;       // 今のアニメーションの状態（-1＝まだ何も再生していない）
	bool m_isRushing = false;    // 突撃中か
	// ===== 最後に倒されたとき、地面まで落ちる =====
	static constexpr float FALL_GRAVITY = 2000.0f;   // 落ちるときの重力

	void UpdateFall(float elapsedTime, float groundY);   // 落ちる処理

	float m_fallSpeed = 0.0f;   // 今の落ちる速さ

	// ===== 分身 =====
	BossClones  m_clones;        // 偽物
	BossBullets m_fakeBullets;   // 偽物の弾（当たり判定なし）

	// ===== 大技 =====
	int   m_ultState = ULT_NONE;     // 大技の段階
	float m_ultTime = 0.0f;          // 今の段階になってからの時間（演出用）

	// ===== ワープの見た目（消える・出てくる） =====
	static constexpr float WARP_VANISH_TIME = 0.8f;    // 消えるのにかかる時間[秒]（BossAI の BTWait(0.8f) と同じ）
	static constexpr float WARP_APPEAR_TIME = 0.35f;   // 出てくるのにかかる時間[秒]
	float m_warpTimer   = 0.0f;   // 予兆を出してからの時間（消える演出の進み具合）
	float m_appearTimer = 0.0f;   // 出てくる演出の残り時間（0より大きい間は出てくる途中）
	float m_appearDuration = WARP_APPEAR_TIME;   // 出てくるのにかかる時間（ワープはすばやく、登場演出はゆっくり）
	void RenderWarpEffect();      // ワープの光（消える柱・行き先の魔法陣・出てきたときの輪）
	bool  m_ultHitPending = false;   // 全画面攻撃が出たか（GameScene に知らせる）
	static constexpr float SHOCK_TIME = 0.6f;   // 衝撃波が画面の外まで広がる時間[秒]
	float m_shockTimer = 0.0f;       // 衝撃波の残り時間（0より大きい間は広がっている途中）
	void  RenderUltimateText();      // 大技の溜め中の文字（技名・警告・「ここへ！」）

	// ===== 形態の切りかわりの演出（力をためる → 弾ける → 新しい二つ名） =====
	static constexpr float GATHER_START   = 0.2f;    // 光の粒が集まり始める進み具合（0.0〜1.0）
	static constexpr float BURST_PROGRESS = 0.67f;   // 力が弾ける進み具合（1.5秒のうちの約1.0秒）
	static constexpr float BURST_TIME     = 0.5f;    // 弾けた輪と白い光が消えるまでの時間[秒]
	static constexpr float NAME_TIME      = 1.6f;    // 新しい二つ名を出しておく時間[秒]
	bool  m_hasBurst = false;            // 今の切りかわりで、もう弾けたか
	bool  m_phaseBurstPending = false;   // 弾けたことを、まだ GameScene に知らせていないか
	float m_burstTimer = 0.0f;           // 弾けた演出の残り時間
	float m_nameTimer  = 0.0f;           // 二つ名を出しておく残り時間
	const wchar_t* m_nextTitleName = nullptr;   // 出す二つ名（次の形態の名前）
	const wchar_t* GetTitleNameOf(int phase);   // その形態の二つ名
	void  RenderPhaseChangeEffect();     // 集まる光・弾ける輪・白い光・新しい二つ名を描く
};