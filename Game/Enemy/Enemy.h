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
#include"Game/Game/GameMath.h"
#include"Game/Player/Player.h"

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
	void Update(float elapsedTime, Vector2D playerPosition);

	// 描画処理
	void Render()const;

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
private:
	static constexpr float RADIUS = 20.0f;//エネミーの大きさ
	static constexpr float MOVE_SPEED =0.0f;   //敵の移動速度
	int m_enemyHP;
	Vector2D m_enemyposition;
	Vector2D m_enemyvelocity;
	bool m_isAlive;
	int m_lastHitDash;   // 最後に当たったダッシュの番号
};

