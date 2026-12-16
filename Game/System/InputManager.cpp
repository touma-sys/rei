#include "pch.h"
#include "InputManager.h"
InputManager& InputManager::GetInstance() {
	static InputManager instance;
	return instance;
}
InputManager::InputManager() {
	for (int i = 0; i < ACTION_COUNT; i++) {
		m_isDown[i] = false;
		m_wasDown[i] = false;
	} 
}
/**
 * @brief 今押されているボタンを調べる（1フレームに1回だけ呼ぶ）
 *
 * @param なし
 *
 * @return なし
 */
void InputManager::Update() {
	// ① 今の状態を「前」としてとっておく（上書きする前に）
	for (int i = 0; i < ACTION_COUNT; i++) {
		m_wasDown[i] = m_isDown[i];
	}

	// ② Xboxコントローラーを読む
	XINPUT_STATE pad = {};   // つながっていないときのために、全部0にしておく
	bool hasPad = (GetJoypadXInputState(DX_INPUT_PAD1, &pad) == 0);   // 0ならつながっている

	// ③ 方向：キーボード または 十字キー または スティック
	m_isDown[ACTION_LEFT] = CheckHitKey(KEY_INPUT_LEFT)
		|| (hasPad && (pad.Buttons[XINPUT_BUTTON_DPAD_LEFT] || pad.ThumbLX < -STICK_DEAD_ZONE));
	m_isDown[ACTION_RIGHT] = CheckHitKey(KEY_INPUT_RIGHT)
		|| (hasPad && (pad.Buttons[XINPUT_BUTTON_DPAD_RIGHT] || pad.ThumbLX > STICK_DEAD_ZONE));
	m_isDown[ACTION_UP] = CheckHitKey(KEY_INPUT_UP)
		|| (hasPad && (pad.Buttons[XINPUT_BUTTON_DPAD_UP] || pad.ThumbLY > STICK_DEAD_ZONE));     // 上に倒すとプラス
	m_isDown[ACTION_DOWN] = CheckHitKey(KEY_INPUT_DOWN)
		|| (hasPad && (pad.Buttons[XINPUT_BUTTON_DPAD_DOWN] || pad.ThumbLY < -STICK_DEAD_ZONE));  // 下に倒すとマイナス

	// ④ ボタン：キーボード または Xboxのボタン
	m_isDown[ACTION_JUMP] = CheckHitKey(KEY_INPUT_UP) || (hasPad && pad.Buttons[XINPUT_BUTTON_A]);
	m_isDown[ACTION_DASH] = CheckHitKey(KEY_INPUT_Z) || (hasPad && pad.Buttons[XINPUT_BUTTON_RIGHT_SHOULDER]);  // RB
	m_isDown[ACTION_OFUDA] = CheckHitKey(KEY_INPUT_C) || (hasPad && pad.Buttons[XINPUT_BUTTON_X]);
	m_isDown[ACTION_SPECIAL] = CheckHitKey(KEY_INPUT_X) || (hasPad && pad.Buttons[XINPUT_BUTTON_Y]);
	m_isDown[ACTION_PAUSE] = CheckHitKey(KEY_INPUT_P) || (hasPad && pad.Buttons[XINPUT_BUTTON_START]);
	m_isDown[ACTION_DECIDE] = CheckHitKey(KEY_INPUT_SPACE) || (hasPad && pad.Buttons[XINPUT_BUTTON_A]);
	m_isDown[ACTION_CANCEL] = CheckHitKey(KEY_INPUT_BACK) || (hasPad && pad.Buttons[XINPUT_BUTTON_B]);
}
bool InputManager::IsDown(int action) {
	return m_isDown[action];
}
bool InputManager::IsPressed(int action) {
	return !m_wasDown[action] && m_isDown[action];
}