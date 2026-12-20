/**
 * @file   BTRandomSkill.h
 *
 * @brief  ビヘイビアツリーの技選択ノード（マルコフ連鎖で技を選んで実行）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "BTNode.h"
#include "Game/Boss/SkillSelector.h"
#include <vector>
#include <memory>

// クラスの宣言 ===========================================================
class Boss;

// マルコフ連鎖で技を選んで、その技を最後まで実行する

// クラスの定義 ===========================================================
/**
 * @brief マルコフ連鎖で技を選び、その技を最後まで実行するノード
 */
class BTRandomSkill : public BTNode
{
public:
	BTRandomSkill(Boss& boss, int phase);   // phase：どの形態の確率表を使うか（1〜3）
	void AddSkill(std::unique_ptr<BTNode> skill);   // 0:召喚 1:弾幕 2:突撃 の順で入れる
	Execution Run(float elapsedTime) override;
	void Reset() override;   // 最初に戻す（子どもも全部）
private:
	Boss& m_boss;
	SkillSelector m_skillSelector;                  // マルコフ連鎖
	std::vector<std::unique_ptr<BTNode>> m_skills;  // 技たち
	int m_currentSkill;    // 今の技
	int m_previousSkill;   // 前の技
	bool m_isRunning;      // 技の途中か
	int m_phase;           // どの形態の確率表を使うか
};