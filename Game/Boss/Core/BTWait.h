#pragma once
#include"BTNode.h"
class BTWait:public BTNode
{
public:
	BTWait(float waitTime);//休む
	Execution  Run(float elapsedTime) override;
	float m_waitTime;//何秒待つか
	float m_remainingTime;//あと何秒残っているか
private:

};

