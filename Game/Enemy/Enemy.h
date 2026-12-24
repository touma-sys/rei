/**
 * @file   Enemy.h
 *
 * @brief  敵の幽霊に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

 // 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Game/Game/Common/GameMath.h"
#include"Game/Player/Player.h"
#include"Game/System/Effect/Animation.h"

// クラスの定義 ===========================================================
/**
 * @brief 敵の幽霊（プレイヤーを追いかける・体力・ダメージ）
 */
class Enemy

{
public:
	Enemy();
	// 初期化処理
	void Initialize(Vector2D startPositio);

	// 更新処理
	void Update(float elapsedTime, Vector2D playerPosition, float groundY);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
	Rect GetRect();
	void TakeDamage(int damage);
	bool IsAlive();
	void Deactivate();
	Vector2D GetPosition();
	void OnHitDash(int dashNumber);
	int GetLastHitDash();
	bool IsAlive() const;
	// 生きている敵どうしが重ならないように、横に押し合う（全員を Update したあとに呼ぶ）
	static void SeparateEach(Enemy* enemies[], int count);
	void SetImage(const std::wstring& imageName);   // 使う画像を変える（"chara"＝ガイコツ、"chara2"＝ゾンビ）
protected:
	static constexpr float GRAVITY = 3600.0f;        // 重力加速度
	static constexpr float MAX_FALL_SPEED = 720.0f;  // 落下速度の上限

	float m_radius;      // 大きさ（当たり判定の半径）
	float m_moveSpeed;   // 移動速度[1秒あたり]
	int m_maxHP;         // 最初の体力
	int m_colorR;        // 色（赤）
	int m_colorG;        // 色（緑）
	int m_colorB;        // 色（青）

	int m_enemyHP;
	Vector2D m_enemyposition;
	Vector2D m_enemyvelocity;
	bool m_isAlive;
	int m_lastHitDash;   // 最後に当たったダッシュの番号
	std::wstring m_imageName = L"chara";   // 使う画像の名前（最初はガイコツ）

	// ===== アニメーション =====
	// chara.png / chara2.png：1段目＝歩き、2段目＝攻撃、3段目＝祓われる
	static constexpr float DEATH_FRAME_TIME = 0.12f;   // 祓われる絵の1コマの時間[秒]
	static constexpr float DEATH_TIME = 0.7f;          // 祓われてから消えるまでの時間[秒]
	Animation m_animation;        // アニメーション
	float m_deathTimer = 0.0f;    // 祓われる絵を出す残り時間（0より大きい間は、倒れていても描く）
};