/**
 * @file   SpecialOfuda.cpp
 *
 * @brief  必殺技用のお札（Ofudaを継承）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "SpecialOfuda.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
 SpecialOfuda::SpecialOfuda() {

}



/**
 * @brief 描画処理（必殺技用の見た目）
 *
 * @param なし
 *
 * @return なし
 */
void SpecialOfuda::Render()  {
	if (m_isActive) {
		DrawCircle((int)m_position.x, (int)m_position.y, (int)RADIUS, GetColor(255,255,255), TRUE);
	}
}



/**
 * @brief 与えるダメージを取得する
 *
 * @param なし
 *
 * @return ダメージ
 */
int SpecialOfuda::GetDamage() {
	return DAMAGE;
}

