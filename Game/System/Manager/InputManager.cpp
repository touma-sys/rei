/**
 * @file   InputManager.cpp
 *
 * @brief  キーボードとコントローラーの入力を、アクション（ジャンプ・決定など）にまとめて管理するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/24
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/System/Manager/InputManager.h"




// メンバ関数の定義 =======================================================
/**
 * @brief InputManager を取得する（ゲーム全体でいつも同じ1つを使う）
 *
 * @param なし
 *
 * @return InputManager
 */
InputManager& InputManager::GetInstance() {
	static InputManager instance;
	return instance;
}



/**
 * @brief コンストラクタ（全部のアクションを「押していない」にする）
 *
 * @param なし
 */
InputManager::InputManager()
	: m_isUsingPad{ true }   // コントローラーがつながっていれば、最初はコントローラーの表示（つながっていなければ Update で false になる）
{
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
	m_isDown[ACTION_DASH] = CheckHitKey(KEY_INPUT_Z) || (hasPad && pad.Buttons[XINPUT_BUTTON_B]);  
	m_isDown[ACTION_OFUDA] = CheckHitKey(KEY_INPUT_C) || (hasPad && pad.Buttons[XINPUT_BUTTON_X]);
	m_isDown[ACTION_SPECIAL] = CheckHitKey(KEY_INPUT_X) || (hasPad && pad.Buttons[XINPUT_BUTTON_Y]);
	m_isDown[ACTION_PAUSE] = CheckHitKey(KEY_INPUT_P) || (hasPad && pad.Buttons[XINPUT_BUTTON_START]);
	m_isDown[ACTION_DECIDE] = CheckHitKey(KEY_INPUT_SPACE) || (hasPad && pad.Buttons[XINPUT_BUTTON_A]);
	m_isDown[ACTION_CANCEL] = CheckHitKey(KEY_INPUT_BACK) || (hasPad && pad.Buttons[XINPUT_BUTTON_B]);

	// ⑤ 最後に触ったのはどちらか（操作説明の表示を切りかえる）
	bool isKeyTouched = CheckHitKey(KEY_INPUT_LEFT) || CheckHitKey(KEY_INPUT_RIGHT) || CheckHitKey(KEY_INPUT_UP)
		|| CheckHitKey(KEY_INPUT_DOWN) || CheckHitKey(KEY_INPUT_Z) || CheckHitKey(KEY_INPUT_C) || CheckHitKey(KEY_INPUT_X)
		|| CheckHitKey(KEY_INPUT_P) || CheckHitKey(KEY_INPUT_SPACE) || CheckHitKey(KEY_INPUT_BACK);
	bool isPadTouched = false;
	if (hasPad) {
		for (int i = 0; i < 16; i++) {   // ボタンは16個（十字キーもふくむ）
			if (pad.Buttons[i]) {
				isPadTouched = true;
			}
		}
		if (pad.ThumbLX < -STICK_DEAD_ZONE || pad.ThumbLX > STICK_DEAD_ZONE
			|| pad.ThumbLY < -STICK_DEAD_ZONE || pad.ThumbLY > STICK_DEAD_ZONE) {
			isPadTouched = true;   // スティックを倒した
		}
	}
	if (isPadTouched) {
		m_isUsingPad = true;
	}
	else if (isKeyTouched || !hasPad) {
		m_isUsingPad = false;   // キーボードを触った、またはコントローラーがつながっていない
	}
}



/**
 * @brief そのアクションのボタンを、今押しているかを取得する（押している間ずっと true）
 *
 * @param[in] action アクションの番号（ACTION_JUMP など）
 *
 * @return true：押している / false：押していない
 */
bool InputManager::IsDown(int action) {
	return m_isDown[action];
}



/**
 * @brief そのアクションのボタンを、今押した瞬間かを取得する（押した最初の1フレームだけ true）
 *
 * @param[in] action アクションの番号（ACTION_JUMP など）
 *
 * @return true：今押した / false：押していない・押しっぱなし
 */
bool InputManager::IsPressed(int action) {
	return !m_wasDown[action] && m_isDown[action];
}



/**
 * @brief 最後に触ったのがコントローラーかを取得する（操作説明の表示を切りかえる）
 *
 * @param なし
 *
 * @return true：コントローラー / false：キーボード
 */
bool InputManager::IsUsingPad() {
	return m_isUsingPad;
}