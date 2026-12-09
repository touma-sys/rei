/**
 * @file   BTNode.h
 *
 * @brief  ビヘイビアツリーのノードの親クラスに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// 列挙型の定義 ===========================================================
/**
 * @brief ノードの実行結果
 */
enum  class Execution
{
	Success,   // 成功
	Failure,   // 失敗
	Running,   // 実行中

};


// クラスの定義 ===========================================================
/**
 * @brief ビヘイビアツリーの全ノードの親クラス（Run で結果を返す）
 */
class BTNode
{
public: 
	virtual Execution  Run(float elapsedTime)=0;
	virtual void Reset() {}                        // 最初に戻す。戻すものがあるノードだけ上書きする
	virtual ~BTNode() = default;                   // 子クラスをちゃんと片づけるため
};

