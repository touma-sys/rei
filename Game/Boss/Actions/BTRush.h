#pragma once
#pragma once
#include"Game/Boss/Core/BTNode.h"
#include"Game/Game/GameMath.h"

	class Player;
	class Boss;
	class BTRush
		:public BTNode
	{
	public:
		BTRush(Boss& boss);
		Execution  Run(float elapsedTime)override;
	private:
		Boss& m_boss;
		static constexpr float BOSS_SPEED = 1000.0f;
		float m_bossdirection;
		bool m_isStarted;
		Vector2D m_startPosition;   // 突撃を始めた位置（x と y）
		Vector2D m_end;
		float m_lowY;   // 弧のいちばん低い高さ
	};





