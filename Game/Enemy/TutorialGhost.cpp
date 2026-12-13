/**
 * @file   TutorialGhost.cpp
 *
 * @brief  チュートリアル用の幽霊（動かない的）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "TutorialGhost.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ（動かない・体力1にする）
 *
 * @param なし
 */
TutorialGhost::TutorialGhost()
	: Enemy()
{
	m_moveSpeed = 0.0f;   // 動かない
	m_maxHP = 1;          // ダッシュ1回・お札1枚で祓える
}
