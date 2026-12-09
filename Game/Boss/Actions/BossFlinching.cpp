#include "pch.h"
#include "BossFlinching.h"
BossFlinching::BossFlinching()
:m_immuneTimer{}
,m_staggerTimer{}
{

}
void BossFlinching::Start() {
// 怯んでいる最中、または怯みが効かない時間中なら、何もしないで終わる
	if (m_staggerTimer > 0.0f || m_immuneTimer > 0.0f) {
		return;
	}

	// ここまで来たら怯ませる
	m_staggerTimer = STAGGER_TIME;
}

void BossFlinching::Update(float elapsedTime){
	// 怯みのタイマー
	if (m_staggerTimer > 0.0f) {          // ← 怯んでいる間だけ中に入る
		m_staggerTimer -= elapsedTime;    // 残り時間を減らす

		if (m_staggerTimer <= 0.0f) {                 // ← ここで「今0以下になった」を調べる
			m_immuneTimer = IMMUNE_TIME;  // 怯みが効かない時間をスタート
		}
	}

	// 怯みが効かないタイマー
	// （ここはあとで考える）
	if (m_immuneTimer > 0.0f) {
		m_immuneTimer -= elapsedTime;
	}
}


bool BossFlinching::IsStaggering()const {
	return m_staggerTimer > 0.0f;
}