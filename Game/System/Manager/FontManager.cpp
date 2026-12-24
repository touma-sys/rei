/**
 * @file   FontManager.cpp
 *
 * @brief  フォントの管理（大きさごとに1回だけ作って使い回す）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/System/Manager/FontManager.h"




// メンバ関数の定義 =======================================================
/**
 * @brief 1つだけのフォント管理を取得する
 *
 * @param なし
 *
 * @return フォント管理
 */
FontManager& FontManager::GetInstance() {
	static FontManager instance;
	return instance;
}



/**
 * @brief その大きさ・太さのフォントを取得する（まだ作っていなければ作る）
 *
 * @param[in] size  文字の大きさ[pixel]
 * @param[in] thick 文字の太さ（0 〜 9）
 *
 * @return フォントのハンドル
 */
int FontManager::Get(int size, int thick) {
	int key = size * 100 + thick;
	auto found = m_fonts.find(key);
	if (found != m_fonts.end()) {
		return found->second;   // もう作ってある
	}
	int handle = CreateFontToHandle(nullptr, size, thick, DX_FONTTYPE_ANTIALIASING_EDGE);
	m_fonts[key] = handle;
	return handle;
}



/**
 * @brief 作ったフォントを全部消す
 *
 * @param なし
 *
 * @return なし
 */
void FontManager::Clear() {
	for (auto& font : m_fonts) {
		DeleteFontToHandle(font.second);
	}
	m_fonts.clear();
}
