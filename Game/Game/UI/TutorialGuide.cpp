/**
 * @file   TutorialGuide.cpp
 *
 * @brief  チュートリアルの進み方（今のステップ・説明文・クリア条件）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/UI/TutorialGuide.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/InputManager.h"
#include <cwchar>




// 定数の定義 =============================================================
namespace
{
	// 各ステップの説明文（上の段：何をするか / 下の段：操作）
	const wchar_t* const STEP_TITLE[TutorialGuide::STEP_COUNT] = {
		L"左右に動いてみよう",
		L"ジャンプしてみよう",
		L"霊力ダッシュをしてみよう",
		L"ダッシュで幽霊を突き抜けて祓おう",
		L"お札で幽霊を倒そう",
		L"必殺技を使ってみよう",
		L"実戦！ 向かってくる雑魚を全部倒そう",
	};
	// 2行目の操作の説明（キーボード用とコントローラー用。最後に触ったほうを出す）
	const wchar_t* const STEP_HOW_KEY[TutorialGuide::STEP_COUNT] = {
		L"← → キーで移動",
		L"↑ キーでジャンプ",
		L"Z キーでダッシュ（矢印キーといっしょに押すと8方向）",
		L"ダッシュで体当たりすると、弱い幽霊は祓える",
		L"C キーでお札を投げる（霊力を使う）",
		L"X キーで必殺技（お札が敵を追いかける。演出中は無敵）",
		L"ダッシュ・お札・必殺技、なんでも使ってOK",
	};
	const wchar_t* const STEP_HOW_PAD[TutorialGuide::STEP_COUNT] = {
		L"左スティックで移動",
		L"A ボタンでジャンプ",
		L"B ボタンでダッシュ（スティックといっしょに押すと8方向）",
		L"ダッシュで体当たりすると、弱い幽霊は祓える",
		L"X ボタンでお札を投げる（霊力を使う）",
		L"Y ボタンで必殺技（お札が敵を追いかける。演出中は無敵）",
		L"ダッシュ・お札・必殺技、なんでも使ってOK",
	};
	// 各ステップの目標（移動だけは「動いた秒数」、ほかは回数・倒した数）
	const float STEP_GOAL[TutorialGuide::STEP_COUNT] = { 1.5f, 3.0f, 3.0f, 3.0f, 3.0f, 1.0f, 3.0f };
}




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
TutorialGuide::TutorialGuide()
	: m_step{ STEP_MOVE }
	, m_progress{ 0.0f }
	, m_okTimer{ 0.0f }
	, m_justStarted{ true }
	, m_font{ -1 }
	, m_bigFont{ -1 }
{
}



/**
 * @brief 初期化処理（最初のステップから始めて、フォントを作る）
 *
 * @param なし
 *
 * @return なし
 */
void TutorialGuide::Initialize() {
	m_step = STEP_MOVE;
	m_progress = 0.0f;
	m_okTimer = 0.0f;
	m_justStarted = true;
	m_font = CreateFontToHandle(nullptr, 26, 3);
	m_bigFont = CreateFontToHandle(nullptr, 80, 8);
}



/**
 * @brief 更新処理（「OK!」の時間が終わったら、次のステップへ進める）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void TutorialGuide::Update(float elapsedTime) {
	if (m_okTimer <= 0.0f) {
		return;
	}
	m_okTimer -= elapsedTime;
	if (m_okTimer <= 0.0f) {
		m_step++;               // 次のステップへ
		m_progress = 0.0f;
		m_justStarted = true;   // TutorialScene に「始まった」と知らせる
	}
}



/**
 * @brief 進み具合を足す。目標に届いたら「OK!」を出し始める
 *
 * @param[in] amount 足す量
 *
 * @return なし
 */
void TutorialGuide::AddProgress(float amount) {
	SetProgress(m_progress + amount);
}



/**
 * @brief 進み具合を決める。目標に届いたら「OK!」を出し始める
 *
 * @param[in] value 進み具合
 *
 * @return なし
 */
void TutorialGuide::SetProgress(float value) {
	// 終わっている・「OK!」を出している途中は、数えない
	if (IsFinished() || IsShowingOK()) {
		return;
	}
	m_progress = value;
	if (m_progress >= STEP_GOAL[m_step]) {
		m_progress = STEP_GOAL[m_step];
		m_okTimer = OK_TIME;
	}
}



/**
 * @brief 今のステップを取得する
 *
 * @param なし
 *
 * @return ステップの番号（STEP_MOVE 〜 STEP_FINISHED）
 */
int TutorialGuide::GetStep() {
	return m_step;
}



/**
 * @brief ステップが始まった瞬間かを取得する（1回読んだら false に戻る）
 *
 * @param なし
 *
 * @return true：始まった瞬間 / false：それ以外
 */
bool TutorialGuide::IsJustStarted() {
	bool result = m_justStarted;
	m_justStarted = false;
	return result;
}



/**
 * @brief 「OK!」を出している途中かを取得する
 *
 * @param なし
 *
 * @return true：出している / false：出していない
 */
bool TutorialGuide::IsShowingOK() {
	return m_okTimer > 0.0f;
}



/**
 * @brief 全部のステップが終わったかを取得する
 *
 * @param なし
 *
 * @return true：終わった / false：まだ
 */
bool TutorialGuide::IsFinished() {
	return m_step >= STEP_FINISHED;
}



/**
 * @brief 描画処理（上の説明パネル・進み具合・「OK!」・クリア表示）
 *
 * @param なし
 *
 * @return なし
 */
void TutorialGuide::Render() {
	unsigned int white  = GetColor(255, 255, 255);
	unsigned int yellow = GetColor(255, 230, 80);

	// ===== 全部終わった =====
	if (IsFinished()) {
		const wchar_t* text = L"チュートリアル クリア！";
		int width = GetDrawStringWidthToHandle(text, (int)wcslen(text), m_bigFont);
		DrawStringToHandle(Screen::WIDTH / 2 - width / 2, Screen::HEIGHT / 2 - 60, text, yellow, m_bigFont);
		return;
	}

	// ===== 上の説明パネル（HPの表示とかぶらないように、少し右から） =====
	constexpr int PANEL_LEFT   = 160;
	constexpr int PANEL_RIGHT  = Screen::WIDTH - 160;
	constexpr int PANEL_TOP    = 10;
	constexpr int PANEL_BOTTOM = 120;
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 170);
	DrawBox(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM, GetColor(0, 0, 0), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	DrawBox(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM, white, FALSE);

	// 1行目：ステップ番号と、何をするか
	DrawFormatStringToHandle(PANEL_LEFT + 20, PANEL_TOP + 12, yellow, m_font,
		L"STEP %d / %d   %s", m_step + 1, STEP_COUNT, STEP_TITLE[m_step]);
	// 2行目：操作（キーボードとコントローラーで、出す文を切りかえる）
	bool isPad = InputManager::GetInstance().IsUsingPad();
	const wchar_t* how = isPad ? STEP_HOW_PAD[m_step] : STEP_HOW_KEY[m_step];
	DrawStringToHandle(PANEL_LEFT + 20, PANEL_TOP + 46, how, white, m_font);

	// 3行目：進み具合（バー＋数）
	float rate = m_progress / STEP_GOAL[m_step];   // 0.0 → 1.0
	constexpr int BAR_LEFT  = PANEL_LEFT + 20;
	constexpr int BAR_TOP   = PANEL_TOP + 84;
	constexpr int BAR_WIDTH = 400;
	DrawBox(BAR_LEFT, BAR_TOP, BAR_LEFT + BAR_WIDTH, BAR_TOP + 16, GetColor(80, 80, 80), TRUE);
	DrawBox(BAR_LEFT, BAR_TOP, BAR_LEFT + (int)(BAR_WIDTH * rate), BAR_TOP + 16, yellow, TRUE);
	if (m_step != STEP_MOVE) {   // 移動は秒数なので、数は出さない
		DrawFormatStringToHandle(BAR_LEFT + BAR_WIDTH + 20, BAR_TOP - 6, white, m_font,
			L"%d / %d", (int)m_progress, (int)STEP_GOAL[m_step]);
	}
	DrawStringToHandle(PANEL_RIGHT - 230, BAR_TOP - 6, isPad ? L"START：ポーズ" : L"P：ポーズ", GetColor(180, 180, 180), m_font);

	// ===== 「OK!」 =====
	if (IsShowingOK()) {
		const wchar_t* text = L"OK!";
		int width = GetDrawStringWidthToHandle(text, (int)wcslen(text), m_bigFont);
		DrawStringToHandle(Screen::WIDTH / 2 - width / 2, Screen::HEIGHT / 2 - 100, text, yellow, m_bigFont);
	}
}



/**
 * @brief 終了処理（作ったフォントを消す）
 *
 * @param なし
 *
 * @return なし
 */
void TutorialGuide::Finalize() {
	if (m_font != -1) {
		DeleteFontToHandle(m_font);
		m_font = -1;
	}
	if (m_bigFont != -1) {
		DeleteFontToHandle(m_bigFont);
		m_bigFont = -1;
	}
}
