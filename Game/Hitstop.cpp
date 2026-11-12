#include "pch.h"
#include "Hitstop.h"
Hitstop::Hitstop() 
	:m_isStopping{false}
	,m_stopTimer{}
{

}
void Hitstop::Start(float duration) {
	m_isStopping = true;
	m_stopTimer = duration;
}
void Hitstop::Update(float elapsedTime) {
	if (m_isStopping) {
		m_stopTimer -= elapsedTime;
		if (m_stopTimer <= 0.0f) {
			m_isStopping = false;
		}
	}
}
bool Hitstop::IsStopping() {
	return m_isStopping;
}