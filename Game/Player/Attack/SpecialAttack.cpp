/**
 * @file   SpecialAttack.cpp
 *
 * @brief  必殺技（東方のボム風：カットイン→お札がまわりを回る→敵を完全に追いかける）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "SpecialAttack.h"
#include "Game/System/Manager/InputManager.h"
#include "Game/Game/Common/Screen.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
SpecialAttack::SpecialAttack()
	: m_ofudas{}
	, m_state{ STATE_NONE }
	, m_timer{ 0.0f }
	, m_orbitAngle{ 0.0f }
	, m_playerCenter{}
{
}



/**
 * @brief 更新処理（ボタンで開始、まわりを回る、時間が来たら発射、飛んでいるお札を動かす）
 *
 * @param[in] canUse         必殺技を使えるか（チュートリアルでまだ教えていないときは false）
 * @param[in,out] spirit     霊力ゲージ（始めたら SPIRIT_COST だけ減らす）
 * @param[in] timeScale      前のフレームからの経過時間[秒]（ヒットストップ・スロー込み）
 * @param[in] playerCenter   プレイヤーの中心
 * @param[in] targetPosition お札が追いかける位置（一番近い敵）
 * @param[in] hasTarget      追いかける敵がいるか
 *
 * @return なし
 */
void SpecialAttack::Update(bool canUse, SpiritGauge& spirit, float timeScale, Vector2D playerCenter,
	Vector2D targetPosition, bool hasTarget) {
	m_playerCenter = playerCenter;

	// 前に撃ったお札がまだ飛んでいるか
	bool isFlying = false;
	for (int i = 0; i < OFUDA_COUNT; i++) {
		if (m_ofudas[i].IsActive()) {
			isFlying = true;
		}
	}

	// ボタンを押した瞬間に開始（使っていない・前のお札が全部消えたときだけ）
	bool isPressed = canUse && InputManager::GetInstance().IsPressed(InputManager::ACTION_SPECIAL);   // 必殺技（X／Y）を押した瞬間
	// 霊力が足りるときだけ始める（Use は減らしてしまうので、条件の一番最後に書く）
	if (isPressed && m_state == STATE_NONE && !isFlying && spirit.Use(SPIRIT_COST)) {
		m_state = STATE_CUTIN;
		m_timer = CUTIN_TIME;
		m_orbitAngle = 0.0f;
		for (int i = 0; i < OFUDA_COUNT; i++) {
			m_ofudas[i].Appear();
		}
		UpdateOrbit(0.0f);   // 出た瞬間の位置を決めておく
		return;              // 次のフレームから GameScene がゲームを止める
	}

	// まわりを回る：時間が来たら発射
	if (m_state == STATE_ORBIT) {
		UpdateOrbit(timeScale);
		m_timer -= timeScale;
		if (m_timer <= 0.0f) {
			Launch();
			m_state = STATE_NONE;
		}
	}

	// 飛んでいるお札：一番近い敵を追いかける
	for (int i = 0; i < OFUDA_COUNT; i++) {
		m_ofudas[i].UpdateHoming(timeScale, targetPosition, hasTarget);
	}
}



/**
 * @brief カットイン中の更新（ゲームの時間は止まっているので、本当の時間で進める）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void SpecialAttack::UpdateFreeze(float elapsedTime) {
	if (m_state != STATE_CUTIN) {
		return;
	}
	UpdateOrbit(elapsedTime);   // 止まっている間もお札は回して見せる
	m_timer -= elapsedTime;
	if (m_timer <= 0.0f) {
		m_state = STATE_ORBIT;   // ゲームが動き出す
		m_timer = ORBIT_TIME;
	}
}



/**
 * @brief カットイン中かを取得する
 *
 * @param なし
 *
 * @return true：カットイン中（ゲームを止める） / false：それ以外
 */
bool SpecialAttack::IsFreezing() {
	return m_state == STATE_CUTIN;
}



/**
 * @brief 演出中かを取得する（カットイン＋まわりを回っている間）
 *
 * @param なし
 *
 * @return true：演出中（無敵・敵の弾を消す） / false：それ以外
 */
bool SpecialAttack::IsProtecting() {
	return m_state == STATE_CUTIN || m_state == STATE_ORBIT;
}



/**
 * @brief お札5枚をプレイヤーのまわりで回す（5枚は 72度ずつずらして並べる）
 *
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void SpecialAttack::UpdateOrbit(float timeScale) {
	m_orbitAngle += ORBIT_SPEED * timeScale;

	for (int i = 0; i < OFUDA_COUNT; i++) {
		float angle = m_orbitAngle + DX_PI_F * 2.0f * i / OFUDA_COUNT;
		Vector2D position{
			m_playerCenter.x + std::cos(angle) * ORBIT_RADIUS,
			m_playerCenter.y + std::sin(angle) * ORBIT_RADIUS };
		// 動いている向き＝円の接線（角度を90度進めた向き）。お札の絵をこの向きに回す
		Vector2D moveDirection{ -std::sin(angle), std::cos(angle) };
		m_ofudas[i].SetOrbit(position, moveDirection);
	}
}



/**
 * @brief 5枚を外向き（プレイヤーから離れる向き）に飛ばし始める。あとは UpdateHoming が敵を追いかける
 *
 * @param なし
 *
 * @return なし
 */
void SpecialAttack::Launch() {
	for (int i = 0; i < OFUDA_COUNT; i++) {
		float angle = m_orbitAngle + DX_PI_F * 2.0f * i / OFUDA_COUNT;
		m_ofudas[i].Launch(Vector2D{ std::cos(angle), std::sin(angle) });
	}
}



/**
 * @brief 描画処理（お札・カットイン）
 *
 * @param なし
 *
 * @return なし
 */
void SpecialAttack::Render() {
	for (int i = 0; i < OFUDA_COUNT; i++) {
		m_ofudas[i].Render();
	}

	if (m_state == STATE_CUTIN) {
		RenderCutin();
	}
}



/**
 * @brief カットイン：斜めの帯（左下→右上、両はしは平ら）を出して、その上をプレイヤーの絵が左から右へ横切る
 *
 * @param なし
 *
 * @return なし
 */
void SpecialAttack::RenderCutin() {
	constexpr float BAND_OPEN_RATE = 0.2f;   // 帯が左から右へ伸びきるまで（カットインの最初の2割）

	// ===== カットインの絵（player_waza.png：687x720、背景は透明） =====
	constexpr float IMAGE_W = 687.0f;   // 絵の幅
	constexpr float SCALE   = 0.6f;     // 720px → 約430px（帯より大きくして、はみ出させる）

	float t = 1.0f - m_timer / CUTIN_TIME;   // 0.0 → 1.0

	// 最後の2割で、だんだん透けて消える
	int alpha = 255;
	if (t > 0.8f) {
		alpha = (int)(255.0f * (1.0f - t) / 0.2f);
	}

	// ===== 帯：左から右へ伸びていく =====
	float open = t / BAND_OPEN_RATE;   // 0.0 → 1.0（伸びた割合）
	if (open > 1.0f) {
		open = 1.0f;
	}
	float bandRight = Screen::WIDTH * open;   // 帯の右の端（伸びた先）

	// 帯は「曲がるところ」で3つの四角に分けて描く（0 → 下の曲がり → 上の曲がり → 右端）
	const float sectionX[4] = { 0.0f, BAND_BOTTOM_BEND_X, BAND_TOP_BEND_X, (float)Screen::WIDTH };
	unsigned int fillColor = GetColor(40, 0, 60);
	unsigned int lineColor = GetColor(255, 255, 255);

	for (int i = 0; i < 3; i++) {
		float x0 = sectionX[i];
		float x1 = sectionX[i + 1];
		if (x0 >= bandRight) {
			break;          // まだここまで伸びていない
		}
		if (x1 > bandRight) {
			x1 = bandRight;   // 伸びたところまで
		}

		// 帯の中（少し透けた暗い紫）
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha * 170 / 255);
		DrawQuadrangle(
			(int)x0, (int)GetBandTopY(x0),      // 左上
			(int)x1, (int)GetBandTopY(x1),      // 右上
			(int)x1, (int)GetBandBottomY(x1),   // 右下
			(int)x0, (int)GetBandBottomY(x0),   // 左下
			fillColor, TRUE);

		// 帯のふち（上と下の線）
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawLineAA(x0, GetBandTopY(x0), x1, GetBandTopY(x1), lineColor, 4.0f);
		DrawLineAA(x0, GetBandBottomY(x0), x1, GetBandBottomY(x1), lineColor, 4.0f);
	}

	// ===== カットインの絵：帯の真ん中にそって、左から右へ（真ん中でゆっくり） =====
	float d = t - 0.5f;
	float eased = 0.5f + d * d * d * 4.0f;   // t=0 → 0、t=0.5 → 0.5、t=1 → 1

	float startX = -IMAGE_W * SCALE;                  // 画面の左の外
	float endX   = Screen::WIDTH + IMAGE_W * SCALE;   // 画面の右の外
	float drawX  = startX + (endX - startX) * eased;
	float drawY  = (GetBandTopY(drawX) + GetBandBottomY(drawX)) / 2.0f;   // 上のふちと下のふちの真ん中

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	int handle = ImageManager::GetInstance().Get(L"player_waza");
	DrawRotaGraph((int)drawX, (int)drawY, SCALE, 0.0, handle, TRUE);   // 1枚絵なので、切り取らずにそのまま描く

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief 帯の上のふちの高さを取得する（左端から右上へ上がり、曲がるところから右は平ら）
 *
 * @param[in] x 横の位置
 *
 * @return その位置での上のふちの高さ
 */
float SpecialAttack::GetBandTopY(float x) {
	if (x >= BAND_TOP_BEND_X) {
		return BAND_TOP_FLAT_Y;   // 右側は平ら
	}
	if (x < 0.0f) {
		x = 0.0f;
	}
	float rate = x / BAND_TOP_BEND_X;   // 0.0（左端）→ 1.0（曲がるところ）
	return BAND_TOP_LEFT_Y + (BAND_TOP_FLAT_Y - BAND_TOP_LEFT_Y) * rate;
}



/**
 * @brief 帯の下のふちの高さを取得する（左側は平ら、曲がるところから右上へ上がる）
 *
 * @param[in] x 横の位置
 *
 * @return その位置での下のふちの高さ
 */
float SpecialAttack::GetBandBottomY(float x) {
	if (x <= BAND_BOTTOM_BEND_X) {
		return BAND_BOTTOM_FLAT_Y;   // 左側は平ら
	}
	if (x > Screen::WIDTH) {
		x = (float)Screen::WIDTH;
	}
	float rate = (x - BAND_BOTTOM_BEND_X) / (Screen::WIDTH - BAND_BOTTOM_BEND_X);   // 0.0（曲がるところ）→ 1.0（右端）
	return BAND_BOTTOM_FLAT_Y + (BAND_BOTTOM_RIGHT_Y - BAND_BOTTOM_FLAT_Y) * rate;
}



/**
 * @brief 必殺技のお札と敵（幽霊・雑魚）の当たり判定をする（飛んでいるお札だけ）
 *
 * @param[in,out] enemy 当たり判定をする敵
 *
 * @return true：1枚以上当たった / false：当たっていない
 */
bool SpecialAttack::CheckHitEnemy(Enemy& enemy) {
	bool isHit = false;
	for (int i = 0; i < OFUDA_COUNT; i++) {
		if (m_ofudas[i].IsHoming() && enemy.IsAlive() && IsOverlap(m_ofudas[i].GetRect(), enemy.GetRect())) {
			enemy.TakeDamage(m_ofudas[i].GetDamage());
			m_ofudas[i].Deactivate();
			isHit = true;
		}
	}
	return isHit;
}



/**
 * @brief 必殺技のお札とボスの当たり判定をする（飛んでいるお札だけ。形態の切りかわり中は当たらない）
 *
 * @param[in,out] boss 当たり判定をするボス
 *
 * @return true：1枚以上当たった / false：当たっていない
 */
bool SpecialAttack::CheckHitBoss(Boss& boss) {
	if (!boss.IsAlive() || boss.IsChangingPhase()) {
		return false;
	}
	bool isHit = false;
	for (int i = 0; i < OFUDA_COUNT; i++) {
		if (m_ofudas[i].IsHoming() && IsOverlap(m_ofudas[i].GetRect(), boss.GetRect())) {
			boss.TakeDamage(m_ofudas[i].GetDamage());
			m_ofudas[i].Deactivate();
			isHit = true;
		}
	}
	return isHit;
}



/**
 * @brief 今使えるかを取得する（使っていない・前のお札が全部消えている）
 *
 * @param なし
 *
 * @return true：使える / false：使えない
 */
bool SpecialAttack::IsReady() {
	if (m_state != STATE_NONE) {
		return false;
	}
	for (int i = 0; i < OFUDA_COUNT; i++) {
		if (m_ofudas[i].IsActive()) {
			return false;   // 前に撃ったお札がまだ飛んでいる
		}
	}
	return true;
}
