/**
 * @file   SpecialOfuda.h
 *
 * @brief  必殺技用のお札（Ofudaを継承）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Ofuda.h"

// クラスの定義 ===========================================================
/**
 * @brief 必殺技用のお札（Ofudaを継承し、見た目とダメージを変更）
 */
class SpecialOfuda
	:public Ofuda
{
public:

	SpecialOfuda();
	int GetDamage();

	// 描画は親（Ofuda）の Render を使う（画像は SetImage で "ofuda_spe" にする）
	static constexpr int DAMAGE = 10;

	
};

