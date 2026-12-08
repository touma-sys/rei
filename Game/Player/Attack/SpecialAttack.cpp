/**
 * @file   SpecialAttack.cpp
 *
 * @brief  必殺技（ため演出・お札5枚発射）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "SpecialAttack.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
SpecialAttack::SpecialAttack() 
:m_directing{}
,m_ofudas{}
,m_eventtimer{}
{
	// 必殺技のお札は、光るお札の画像にする
	for (int i = 0; i < OFUDA_COUNT; i++) {
		m_ofudas[i].SetImage(L"ofuda_spe");
	}
}



/**
 * @brief 更新処理（入力でため開始、時間が来たらお札を5枚撃つ）
 *
 * @param[in] key 現在のキー情報
 * @param[in] oldKey 前回のキー情報
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 * @param[in] playerPosition プレイヤーの位置
 * @param[in] facing 向き（右:1 / 左:-1）
 *
 * @return なし
 */
void SpecialAttack::Update(int key, int oldKey, float timeScale, Vector2D playerPosition, float facing) {
	bool Newkey    = (key & PAD_INPUT_2)    != 0;
	bool NewoldKey = (oldKey & PAD_INPUT_2) != 0;
	if (Newkey && !NewoldKey&& !m_directing) {
		m_directing = true;
		m_eventtimer = ANIM;
	}
	if (m_directing) {
		m_eventtimer -=timeScale;
		if (m_eventtimer <= 0.0f) {
			m_directing = false;
			//m_ofudas[0].Fire(playerPosition,Vector2D{facing,0.0f});
			for (int i = 0;i < OFUDA_COUNT;i++) {
				m_ofudas[i].Fire(Vector2D(playerPosition.x, playerPosition.y - i * 30), Vector2D{ facing, 0.0f });
			}

		}
	}
	for (int i = 0; i < OFUDA_COUNT; i++) {
		m_ofudas[i].Update(timeScale, Vector2D{ 0.0f, 0.0f }, false);
	}
}



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void SpecialAttack::Render() {
	for (int i = 0; i < OFUDA_COUNT; i++) {
		m_ofudas[i].Render();
	}

	// ため中の表示（1回描けば十分なので for の外）
	if (m_directing) {
		DrawString(10, 100, L"SPECIAL", GetColor(255, 0, 255));
	}
}



/**
 * @brief 必殺技のお札と敵・ボスの当たり判定をする
 *
 * @param[in,out] enemy 当たり判定をする敵
 * @param[in,out] boss 当たり判定をするボス
 *
 * @return なし
 */
void SpecialAttack::CheckHit(Enemy& enemy, Boss& boss) {
	for (int i = 0; i < OFUDA_COUNT; i++) {
		if (m_ofudas[i].IsActive() && IsOverlap(m_ofudas[i].GetRect(), enemy.GetRect()) && enemy.IsAlive()) {
			enemy.TakeDamage(m_ofudas[i].GetDamage());
			m_ofudas[i].Deactivate();
		}
		if (m_ofudas[i].IsActive() && IsOverlap(m_ofudas[i].GetRect(), boss.GetRect()) && boss.IsAlive()) {
			boss.TakeDamage(m_ofudas[i].GetDamage());
			m_ofudas[i].Deactivate();
		}
	}
}
