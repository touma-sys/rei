#pragma once
#include "BTNode.h"
#include "Game/Boss/SkillSelector.h"
#include <vector>
#include <memory>
class Boss;

// マルコフ連鎖で技を選んで、その技を最後まで実行する
class BTRandomSkill : public BTNode
{
public:
	BTRandomSkill(Boss& boss);
	void AddSkill(std::unique_ptr<BTNode> skill);   // 0:召喚 1:弾幕 2:突撃 の順で入れる
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	SkillSelector m_skillSelector;                  // マルコフ連鎖
	std::vector<std::unique_ptr<BTNode>> m_skills;  // 技たち
	int m_currentSkill;    // 今の技
	int m_previousSkill;   // 前の技
	bool m_isRunning;      // 技の途中か
};