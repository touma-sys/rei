#include "pch.h"
#include "Minions.h"

void Minions::Spawn(Vector2D position) {
	// 空いている（倒されている）枠を探して呼ぶ
	for (int i = 0; i < MAX_MINIONS; i++) {
		if (!m_minions[i].IsAlive()) {
			m_minions[i].Initialize(position);
			return;
		}
	}
}

void Minions::Update(float elapsedTime, Vector2D playerPosition) {
	for (int i = 0; i < MAX_MINIONS; i++) {
		m_minions[i].Update(elapsedTime, playerPosition);
	}
}

void Minions::Render() const {
	for (int i = 0; i < MAX_MINIONS; i++) {
		if (m_minions[i].IsAlive()) {
			m_minions[i].Render();
		}
	}
}

bool Minions::HasAlive() const {
	for (int i = 0; i < MAX_MINIONS; i++) {
		if (m_minions[i].IsAlive()) {
			return true;
		}
	}
	return false;
}

Enemy& Minions::Get(int index) {
	return m_minions[index];
}