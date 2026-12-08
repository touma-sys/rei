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
 * @brief 与えるダメージを取得する
 *
 * @param なし
 *
 * @return ダメージ
 */
int SpecialOfuda::GetDamage() {
	return DAMAGE;
}

