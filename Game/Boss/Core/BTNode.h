#pragma once
enum  class Execution
{
	Success,   // 成功
	Failure,   // 失敗
	Running,   // 実行中

};

class BTNode
{
public: 
	virtual Execution  Run(float elapsedTime)=0;

};

