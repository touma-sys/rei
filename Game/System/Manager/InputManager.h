/**
 * @file   InputManager.h
 *
 * @brief  入力の管理（キーボードとXboxコントローラーを、アクションにまとめる）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/14
 */

 // 多重インクルードの防止 =================================================
#pragma once




// クラスの定義 ===========================================================
/**
 * @brief 入力の管理（ImageManager と同じく、どこからでも使える1つだけのクラス）
 *
 * キーボードとXboxコントローラーのどちらで押しても、同じ「アクション」として扱う。
 * 使う側は「どのボタンか」ではなく「何をしたいか（ACTION_JUMP など）」で聞く。
 * Update() は1フレームに1回だけ、Game の更新のはじめに呼ぶ。
 */
class InputManager
{
public:
	// アクションの番号（配列の番号としても使うので、0 から順番に並べる）
	static constexpr int ACTION_LEFT = 0;    // 左（移動・ダッシュの向き・メニュー）
	static constexpr int ACTION_RIGHT = 1;    // 右
	static constexpr int ACTION_UP = 2;    // 上
	static constexpr int ACTION_DOWN = 3;    // 下
	static constexpr int ACTION_JUMP = 4;    // ジャンプ
	static constexpr int ACTION_DASH = 5;    // ダッシュ
	static constexpr int ACTION_OFUDA = 6;    // お札
	static constexpr int ACTION_SPECIAL = 7;    // 必殺技
	static constexpr int ACTION_PAUSE = 8;    // ポーズ
	static constexpr int ACTION_DECIDE = 9;    // 決定
	static constexpr int ACTION_CANCEL = 10;   // 戻る
	static constexpr int ACTION_COUNT = 11;   // アクションの数（配列の大きさ）

	static InputManager& GetInstance();   // 1つだけの入力管理を取得する

	void Update();                   // 今押されているボタンを調べる（1フレームに1回）
	bool IsDown(int action);         // 今押しているか（押しっぱなしでも true）
	bool IsPressed(int action);      // 押した瞬間か（押したフレームだけ true）
	bool IsUsingPad();               // 最後に触ったのがコントローラーか（操作説明の表示を切りかえる）

private:
	InputManager();   // 外から作れないようにする

	static constexpr int STICK_DEAD_ZONE = 12000;   // スティックをこれ以上倒したら「押した」とする（最大 32767）

	bool m_isDown[ACTION_COUNT];       // 今のフレームで押しているか
	bool m_wasDown[ACTION_COUNT];      // 前のフレームで押していたか
	bool m_isUsingPad;                 // 最後に触ったのがコントローラーか
};