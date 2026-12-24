/**
 * @file   Player.h
 *
 * @brief  プレイヤー（移動・ジャンプ・重力）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/System/Manager/InputManager.h"
#include"Game/Game/Common/GameMath.h"
#include"pch.h"
#include"Game/Stage/Stage.h"
#include"Game/Player/Attack/PlayerTechnique.h"
#include"Game/System/Effect/Animation.h"
#include"Game/Player/PlayerFlinching.h"
#include "Game/System/Gameplay/SpiritGauge.h"

// クラスの定義 ===========================================================
/**
 * @brief プレイヤー（移動・ジャンプ・重力・ダッシュ）
 */
class Stage;
class Player
{
public:
	
	Player();
	// 初期化処理
	void Initialize(Vector2D startPositio);

	// 更新処理
	void Update(float timeScale, Stage& stage);
	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
	Vector2D GetPosition();
    Rect GetRect();
    bool IsDashing();
    float GetFacing();
    int  GetDashCount();

	// 体力
	void TakeDamage(int damage, float fromX);   // ダメージを受ける（無敵中は受けない）。fromX から離れる向きに飛ぶ
	bool IsAlive();                // 生きているか
	bool IsInvincible();           // 無敵中か
	bool IsFlinching();            // 怯み中か（ノックバックで後ろに下がっている間）
	void TakeUltimateDamage();     // 大技を受ける（体力2以上なら1に、体力1ならやられる。無敵中でも受ける）
	void UpdateDefeat(float elapsedTime, Stage& stage);   // やられたあとの更新（操作なし。吹き飛んで地面に落ちるだけ）
	void SetDefeatLook(float fallRate, float brightness); // やられたときの見た目（倒れ具合 0〜1・明るさ 0〜1）
	int  GetHP();                  // 今の体力
	int  GetMaxHP();               // 最大の体力（HUD のハートの数）
	bool IsGrounded();             // 地面に立っているか（チュートリアルでジャンプを数える）

	// 霊力
	void  SetOfudaEnabled(bool isEnabled);   // お札を使えるか（チュートリアルで、まだ教えていないときは false）
	bool  IsOfudaThrown();                   // このフレームでお札を投げたか（場面がこれを見てお札を出す）
	void  OnPurify();                        // 敵を祓ったときに呼ぶ（霊力が回復する）
	float GetSpirit();                       // 今の霊力
	float GetMaxSpirit();                    // 最大の霊力
	bool  IsSpiritLow();                     // 霊力が少ないか（少ないと受けるダメージが増える）
	SpiritGauge& GetSpiritGauge();           // 霊力ゲージそのもの（必殺技が霊力を使うため）
private:
	static constexpr float RADIUS = 14.0f;//プレイヤーの大きさ
	static constexpr float MOVE_SPEED = 420.0f;  //移動速度
	static constexpr float GRAVITY = 3600.0f;       ///< 重力加速度
	static constexpr float JUMP_POWER = 1000.0f;   ///< ジャンプの初速
	static constexpr float MAX_FALL_SPEED = 720.0f; ///< 落下速度の上限
	static constexpr int MAX_HP = 5;                ///< 最大体力
	static constexpr float INVINCIBLE_TIME = 1.0f;  ///< ダメージ後の無敵時間[秒]

	bool m_isGrounded = false;
	Vector2D m_position;
	Vector2D m_velocity;
	PlayerTechnique m_technique;
	float m_facing;   // 向き（右なら1、左なら-1）
	int m_hp;                 // 今の体力
	float m_invincibleTimer;  // 無敵の残り時間[秒]
	PlayerFlinching m_flinching;   // 怯み（ノックバック）
	float m_fallRate    = 0.0f;    // 倒れるアニメの進み具合（0.0＝1コマ目 → 1.0＝最後のコマ。player_defeat.png）
	float m_brightness  = 1.0f;    // 絵の明るさ（やられたあと、だんだん暗くなる）

	// ===== 霊力 =====
	static constexpr float OFUDA_COST      = 10.0f;   // お札1枚で使う霊力
	static constexpr float PURIFY_RECOVERY = 15.0f;   // 敵を祓ったときに回復する霊力
	static constexpr float LOW_SPIRIT      = 30.0f;   // これより少ないと、受けるダメージが1増える
	SpiritGauge m_spirit;           // 霊力ゲージ（ダッシュとお札で共通）
	bool  m_canUseOfuda   = true;   // お札を使えるか
	bool  m_isOfudaThrown = false;  // このフレームでお札を投げたか

	// ===== アニメーション =====
	// 状態の番号は、player.png の段の番号と同じにしてある
	static constexpr int ANIM_IDLE   = 0;   // 待機（1段目）
	static constexpr int ANIM_RUN    = 1;   // 走り（2段目）
	static constexpr int ANIM_DASH   = 2;   // 霊力ダッシュ（3段目）
	static constexpr int ANIM_THROW  = 3;   // お札投げ（4段目）
	static constexpr int ANIM_DAMAGE = 4;   // 被ダメージ（5段目）
	static constexpr float THROW_ANIM_TIME  = 0.3f;   // お札投げの絵を出す時間[秒]
	static constexpr float DAMAGE_ANIM_TIME = 0.4f;   // 被ダメージの絵を出す時間[秒]

	void UpdateAnimationState();   // 今の状態を調べて、変わったらアニメーションを再生し直す

	// ===== 画面の外に出ない =====
	static constexpr float DRAW_OFFSET_X  = 25.0f;   // 絵の中心は m_position.x からこれだけ右（Render と同じ）
	static constexpr float SCREEN_MARGIN  = 30.0f;   // 絵の中心が、画面の左右の端からこれより外に出ない
	static constexpr float SCREEN_TOP_Y   = 70.0f;   // m_position.y がこれより上に行かない（頭が画面の上から出ない）
	void ClampToScreen();          // 画面の外に出ていたら、画面の中に戻す

	Animation m_animation;        // アニメーション
	int   m_animState = -1;       // 今のアニメーションの状態（-1＝まだ何も再生していない）
	float m_throwTimer = 0.0f;    // お札投げの絵を出す残り時間[秒]
	bool  m_isMoving = false;     // 左右に動いているか
};

