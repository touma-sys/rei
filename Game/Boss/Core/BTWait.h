/**
 * @file   BTWait.h
 *
 * @brief  ビヘイビアツリーの待機ノードに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"BTNode.h"

// クラスの定義 ===========================================================
/**
 * @brief 指定した秒数待つノード
 */
class BTWait:public BTNode
{
public:
	BTWait(float waitTime);//休む
	Execution  Run(float elapsedTime) override;
	void Reset() override;
	float m_waitTime;//何秒待つか
	float m_remainingTime;//あと何秒残っているか
private:

};

