/**
 * @file   Minions.cpp
 *
 * @brief  ボスが召喚する雑魚の管理に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Minions.h"




// メンバ関数の定義 =======================================================
/**
 * @brief 空いている枠に雑魚を1体召喚する
 *
 * @param[in] position 召喚する位置
 *
 * @return なし
 */
void Minions::Spawn(Vector2D position) {
	// 空いている（倒されている）枠を探して呼ぶ
	for (int i = 0; i < MAX_MINIONS; i++) {
		if (!m_minions[i].IsAlive()) {
			m_minions[i].Initialize(position);
			m_minions[i].SetImage(L"chara2");   // 召喚した雑魚はゾンビ
			return;
		}
	}
}



/**
 * @brief 全部の雑魚を動かす
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 * @param[in] playerPosition プレイヤーの位置
 * @param[in] groundY 地面の高さ
 *
 * @return なし
 */
void Minions::Update(float elapsedTime, Vector2D playerPosition, float groundY) {
	for (int i = 0; i < MAX_MINIONS; i++) {
		m_minions[i].Update(elapsedTime, playerPosition, groundY);
	}

	// 全員動かしたあとで、重なっている雑魚どうしを押し合う
	Enemy* enemies[MAX_MINIONS];
	for (int i = 0; i < MAX_MINIONS; i++) {
		enemies[i] = &m_minions[i];
	}
	Enemy::SeparateEach(enemies, MAX_MINIONS);
}



/**
 * @brief 生きている雑魚を描画する
 *
 * @param なし
 *
 * @return なし
 */
void Minions::Render()  {
	for (int i = 0; i < MAX_MINIONS; i++) {
		// 祓われている途中の雑魚も描く（描くかどうかは Enemy::Render() が決める）
		m_minions[i].Render();
	}
}



/**
 * @brief 1体でも生きている雑魚がいるかを取得する
 *
 * @param なし
 *
 * @return true：いる / false：いない
 */
bool Minions::HasAlive() const {
	for (int i = 0; i < MAX_MINIONS; i++) {
		if (m_minions[i].IsAlive()) {
			return true;
		}
	}
	return false;
}



/**
 * @brief 雑魚を1体取得する
 *
 * @param[in] index 何番目か
 *
 * @return 雑魚
 */
Enemy& Minions::Get(int index) {
	return m_minions[index];
}

/**
 * @brief 雑魚を全部消す
 *
 * @param なし
 *
 * @return なし
 */
void Minions::Clear() {
	for (int i = 0; i < MAX_MINIONS; i++) {
		// ← ここで、i 番目の雑魚の Deactivate() を呼ぶ
		m_minions[i].Deactivate();
	}
}