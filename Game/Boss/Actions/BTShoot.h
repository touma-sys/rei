#pragma once
#include "Game/Boss/Core/BTNode.h"
class Boss;

class BTShoot : public BTNode
{
public:
	BTShoot(Boss& boss, int count, float speed, float angleOffset);
	Execution Run(float elapsedTime) override;
private:
	Boss& m_boss;
	int m_count;          // 何発撃つか
	float m_speed;        // 弾の速さ（1秒あたり）
	float m_angleOffset;  // 角度のずらし（隙間の位置を変える）
};