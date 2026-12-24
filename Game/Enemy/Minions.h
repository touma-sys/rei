/**
 * @file   Minions.h
 *
 * @brief  ボスが召喚する雑魚の管理に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

 // 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Common/GameMath.h"
#include "Minion.h"


// クラスの定義 ===========================================================
/**
 * @brief ボスが召喚した雑魚（Minion）をまとめて管理する
 */
class Minions
{
public:
	static constexpr int MAX_MINIONS = 5;   // 同時に出せる雑魚の数

	void Spawn(Vector2D position);                            // 雑魚を1体呼ぶ
	void Update(float elapsedTime, Vector2D playerPosition, float groundY);  // 全部動かす
	void Render() ;                                      // 生きている雑魚を描く
	bool HasAlive() const;                                    // 1体でも生きているか
	Enemy& Get(int index);                                    // 当たり判定用
	void Clear();
private:
	Minion m_minions[MAX_MINIONS];
};