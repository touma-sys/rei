/**
 * @file   BTWarp.cpp
 *
 * @brief  ボスの行動：ワープに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "BTWarp.h"
#include "Game/Boss/Boss.h"




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ
 *
 * @param[in,out] boos 行動させるボス
 */
BTWarp::BTWarp(Boss& boos)
:m_boss{ boos}
{
	
}



/**
 * @brief ワープ先へ移動して予兆を消す
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return Success（すぐ終わる）
 */
Execution BTWarp::Run(float elapsedTime) {

	// 1. ボスの位置を、覚えておいた行き先にする
	m_boss.SetPosition(m_boss.GetWarpTarget());
	// 2. 予兆を消す
	m_boss.HideSign();
	m_boss.StartWarpAppear();   // 行き先で出てくる演出を始める
	// 3. 終わったことを返す
	return Execution::Success;

}