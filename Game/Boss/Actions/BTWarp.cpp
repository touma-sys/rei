#include "pch.h"
#include "BTWarp.h"
#include "Game/Boss/Boss.h"
BTWarp::BTWarp(Boss& boos)
:m_boss{ boos}
{
	
}
Execution BTWarp::Run(float elapsedTime) {

	// 1. ボスの位置を、覚えておいた行き先にする
	m_boss.SetPosition(m_boss.GetWarpTarget());
	// 2. 予兆を消す
	m_boss.HideSign();
	// 3. 終わったことを返す
	return Execution::Success;

}