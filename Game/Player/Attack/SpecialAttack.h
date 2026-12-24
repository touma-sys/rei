/**
 * @file   SpecialAttack.h
 *
 * @brief  必殺技（東方のボム風：カットイン→お札がまわりを回る→敵を完全に追いかける）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once




// ヘッダファイルの読み込み ===============================================
#include"Game/Game/Common/GameMath.h"
#include"SpecialOfuda.h"
#include "Game/Enemy/Enemy.h"
#include"Game/Boss/Boss.h"
#include "Game/System/Gameplay/SpiritGauge.h"




// クラスの定義 ===========================================================
/**
 * @brief 必殺技
 *
 * 流れ（押してから5秒、自動で進む）
 *   1. カットイン（1秒）：ゲームが止まり、斜めの帯の上をプレイヤーの絵が左から右へ横切る
 *   2. まわりを回る（4秒）：ゲームは動く。お札5枚がプレイヤーのまわりを回る（この間は無敵・敵の弾が消える）
 *   3. 発射：5枚とも一番近い敵を完全に追いかけて飛ぶ
 */
class SpecialAttack
{
public:
	SpecialAttack();

	static constexpr float SPIRIT_COST = 50.0f;   // 必殺技で使う霊力（ゲージの半分。HUD も使うので public）

	// 更新処理（ゲームの時間で進む部分）
	void Update(bool canUse, SpiritGauge& spirit, float timeScale, Vector2D playerCenter,
		Vector2D targetPosition, bool hasTarget);
	void UpdateFreeze(float elapsedTime);   // カットイン中の更新（GameScene が本当の時間で呼ぶ）
	bool IsFreezing();                      // カットイン中か（GameScene はこの間ほかを止める）
	bool IsProtecting();                    // 演出中か（この間プレイヤーは無敵・敵の弾が消える）
	bool IsReady();                         // 今使えるか（HUD に出す）

	// 描画処理
	void Render();

	// 当たり判定（当たったら true）
	bool CheckHitEnemy(Enemy& enemy);
	bool CheckHitBoss(Boss& boss);

private:
	void UpdateOrbit(float timeScale);   // お札をプレイヤーのまわりで回す
	void Launch();                       // 5枚を外向きに飛ばし始める
	void RenderCutin();                  // カットイン（斜めの帯の上を、プレイヤーの絵が左から右へ横切る）
	float GetBandTopY(float x);          // 帯の上のふちの高さ（横の位置 x のところ）
	float GetBandBottomY(float x);       // 帯の下のふちの高さ（横の位置 x のところ）

	// 帯の形（画面1280x720で、描いてもらった絵に合わせた位置）
	//   上のふち：左端 (0, BAND_TOP_LEFT_Y) から右上へ上がり、BAND_TOP_BEND_X から右は平ら
	//   下のふち：左は平ら、BAND_BOTTOM_BEND_X から右上へ上がって、右端 (1280, BAND_BOTTOM_RIGHT_Y)
	static constexpr float BAND_TOP_LEFT_Y     = 243.0f;
	static constexpr float BAND_TOP_BEND_X     = 941.0f;
	static constexpr float BAND_TOP_FLAT_Y     = 74.0f;
	static constexpr float BAND_BOTTOM_FLAT_Y  = 392.0f;
	static constexpr float BAND_BOTTOM_BEND_X  = 429.0f;
	static constexpr float BAND_BOTTOM_RIGHT_Y = 221.0f;

	// 必殺技の段階
	static constexpr int STATE_NONE  = 0;   // 使っていない
	static constexpr int STATE_CUTIN = 1;   // カットイン（ゲームは止まっている）
	static constexpr int STATE_ORBIT = 2;   // まわりを回る（ゲームは動いている）

	static constexpr float CUTIN_TIME   = 1.0f;    // カットインの時間[秒]
	static constexpr float ORBIT_TIME   = 4.0f;    // まわりを回る時間[秒]（カットインと合わせて5秒）
	static constexpr float ORBIT_RADIUS = 80.0f;   // まわりを回る半径
	static constexpr float ORBIT_SPEED  = 5.0f;    // 回る速さ[ラジアン/秒]

	static constexpr int OFUDA_COUNT = 5;   // お札の枚数
	SpecialOfuda m_ofudas[OFUDA_COUNT];     // 必殺技用のお札

	int      m_state;          // 今の段階
	float    m_timer;          // 今の段階の残り時間[秒]
	float    m_orbitAngle;     // 回っている角度[ラジアン]
	Vector2D m_playerCenter;   // プレイヤーの中心
};
