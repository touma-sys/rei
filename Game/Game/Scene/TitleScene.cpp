/**
 * @file   TitleScene.cpp
 *
 * @brief  タイトルの場面に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/Scene/TitleScene.h"
#include "Game/System/Manager/ImageManager.h"
#include "Game/System/Manager/FontManager.h"
#include "Game/System/Manager/InputManager.h"
#include <cmath>
#include <cwchar>




// 定数の定義 =============================================================
namespace
{
	const wchar_t* const MENU_TEXT[] = { L"ボス戦", L"チュートリアル", L"ゲーム終了" };
}




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
TitleScene::TitleScene()
	: m_spirits{}
	, m_select{ MENU_BOSS }
	, m_time{ 0.0f }
	, m_isDecided{ false }
	, m_fadeOut{ 0.0f }
	, m_decided{ SceneType::None }
{
}



/**
 * @brief 初期化処理（光の粒をばらまく）
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::Initialize() {
	for (Spirit& spirit : m_spirits) {
		spirit.x = (float)GetRand(Screen::WIDTH);
		spirit.y = (float)GetRand(Screen::HEIGHT);
		spirit.speed = 20.0f + GetRand(40);
		spirit.size = 2.0f + GetRand(30) / 10.0f;
		spirit.phase = GetRand(628) / 100.0f;
	}
}



/**
 * @brief 更新処理（↑↓でメニューを選んで、スペース／A で決定）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void TitleScene::Update(float elapsedTime) {
	m_time += elapsedTime;

	// 光の粒：ゆっくり上がっていき、上まで行ったら下から出直す
	for (Spirit& spirit : m_spirits) {
		spirit.y -= spirit.speed * elapsedTime;
		if (spirit.y < -10.0f) {
			spirit.y = Screen::HEIGHT + 10.0f;
			spirit.x = (float)GetRand(Screen::WIDTH);
		}
	}

	// 決定したあと：暗くなりきったら、次の場面へ
	if (m_isDecided) {
		m_fadeOut += elapsedTime;
		if (m_fadeOut >= FADE_OUT_TIME) {
			m_nextScene = m_decided;
		}
		return;
	}

	InputManager& input = InputManager::GetInstance();

	// ↑↓：選ぶメニューを変える（端まで行ったら反対の端へ）
	if (input.IsPressed(InputManager::ACTION_UP)) {
		m_select = (m_select + MENU_COUNT - 1) % MENU_COUNT;
	}
	if (input.IsPressed(InputManager::ACTION_DOWN)) {
		m_select = (m_select + 1) % MENU_COUNT;
	}

	// 決定（スペース／A）：明るくなりきってから受けつける
	if (input.IsPressed(InputManager::ACTION_DECIDE) && m_time >= FADE_IN_TIME) {
		m_isDecided = true;
		// 選んだメニューの行き先（暗くなりきったら、そこへ進む）
		if (m_select == MENU_BOSS) {
			m_decided = SceneType::Game;
		}
		else if (m_select == MENU_TUTORIAL) {
			m_decided = SceneType::Tutorial;
		}
		else {
			m_decided = SceneType::Exit;   // ゲーム終了
		}
	}
}



/**
 * @brief 描画処理（背景・光の粒・巫女の絵・ゲーム名・メニュー・フェード）
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::Render() {
	// 背景（少し暗くする）
	int bgImage = ImageManager::GetInstance().Get(L"bg");

	SetDrawBright(170, 170, 210);
	DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT, bgImage, FALSE);
	SetDrawBright(255, 255, 255);   // 必ず元に戻す

	// 加算：下から立ちのぼる霊気（1行ずつ強さを変えるので、帯の線が出ない）
	constexpr int   GLOW_HEIGHT = 380;      // 光がとどく高さ[ピクセル]
	constexpr float GLOW_MAX = 230.0f;   // 一番下の行の強さ（0〜255）
	float breath = 0.85f + 0.15f * std::sin(m_time * 0.8f);   // ゆっくり呼吸するように明るさがゆれる
	for (int i = 0; i < GLOW_HEIGHT; i++) {
		float t = (float)i / GLOW_HEIGHT;            // 0.0（光の上の端）→ 1.0（画面の一番下）
		int alpha = (int)(GLOW_MAX * breath * t * t);   // t * t：上の端はほぼ0から、ゆっくり始まる
		if (alpha <= 0) {
			continue;   // 足さない行はとばす
		}
		int y = Screen::HEIGHT - GLOW_HEIGHT + i;
		SetDrawBlendMode(DX_BLENDMODE_ADD, alpha);
		DrawLine(0, y, Screen::WIDTH, y, GetColor(90, 50, 160));
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);	
	RenderSpirits();
	// 巫女の絵（右側。ゆっくり上下にゆれる）
	int artHandle = ImageManager::GetInstance().Get(L"player_waza");
	int artY = 390 + (int)(8.0f * std::sin(m_time * 1.5f));
	DrawRotaGraph(960, artY, 0.92, 0.0, artHandle, TRUE);

	// ゲーム名
	int titleFont = FontManager::GetInstance().Get(88, 8);
	int logoHandle = ImageManager::GetInstance().Get(L"title_logo");
	int logoW = 0;
	int logoH = 0;
	GetGraphSize(logoHandle, &logoW, &logoH);          // 画像のもとの大きさを調べる
	constexpr int LOGO_X = -120;                         // 左上の位置
	constexpr int LOGO_Y = 90;
	constexpr int LOGO_DRAW_W = 1020;                   // 画面に出す幅
	int logoDrawH = LOGO_DRAW_W * logoH / logoW;       // 縦横の比率を変えずに高さを決める
	SetDrawBlendMode(DX_BLENDMODE_ADD, 255);    // 加算：黒に近い色ほど見えなくなる
	DrawExtendGraph(LOGO_X, LOGO_Y, LOGO_X + LOGO_DRAW_W, LOGO_Y + logoDrawH, logoHandle, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);  // もとにもどす
	RenderMenu();

	// 黒からふわっと明るくなる・決定したら暗くなる
	float black = 0.0f;
	if (m_time < FADE_IN_TIME) {
		black = 1.0f - m_time / FADE_IN_TIME;
	}
	if (m_isDecided) {
		black = m_fadeOut / FADE_OUT_TIME;
	}
	if (black > 0.0f) {
		if (black > 1.0f) {
			black = 1.0f;
		}
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255.0f * black));
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}



/**
 * @brief 背景で浮かんでいく光の粒を描く（加算合成でぼんやり光らせる）
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::RenderSpirits() {
	for (const Spirit& spirit : m_spirits) {
		float x = spirit.x + 12.0f * std::sin(m_time * 1.2f + spirit.phase);   // 左右にゆらゆら
		float y = spirit.y;

		// またたき：粒ごとに 0.0〜1.0 をゆっくり行き来する（phase で粒ごとにずらす）
		float twinkle = 0.5f + 0.5f * std::sin(m_time * 3.0f + spirit.phase * 2.0f);
		int   power = 140 + (int)(115.0f * twinkle);   // 足す強さ（140〜255）
		float pulse = 1.0f + 0.15f * twinkle;          // 明るいときは少し大きくなる

		// やわらかい光：うすい円を、小さくしながら何枚も重ねる
		// 加算なので、真ん中ほど何回も足されて明るく、外ほどうすくなる（ふちのない光になる）
		constexpr int GLOW_STEPS = 12;                       // 重ねる枚数（多いほどなめらか）
		float glowRadius = spirit.size * 5.0f * pulse;       // 光の一番外の大きさ
		SetDrawBlendMode(DX_BLENDMODE_ADD, power / 6);       // 1枚ずつは、うすく足す
		for (int i = 0; i < GLOW_STEPS; i++) {
			float r = glowRadius * (1.0f - (float)i / GLOW_STEPS);   // 外側から順に小さくしていく
			DrawCircleAA(x, y, r, 24, GetColor(70, 110, 220), TRUE);
		}

		// 芯（はっきり明るい中心）
		SetDrawBlendMode(DX_BLENDMODE_ADD, power);
		DrawCircleAA(x, y, spirit.size * 1.0f, 16, GetColor(170, 220, 255), TRUE);   // 真ん中
		DrawCircleAA(x, y, spirit.size * 0.5f, 12, GetColor(255, 255, 255), TRUE);   // 白い芯

		// きらめき：一番明るいときだけ、十字の光がのびる
		if (twinkle > 0.7f) {
			float shine = (twinkle - 0.7f) / 0.3f;    // 0.0 → 1.0
			float len = spirit.size * 6.0f * shine;   // 十字の長さ
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(80.0f * shine));    // 太くてうすい光
			DrawLineAA(x - len, y, x + len, y, GetColor(120, 170, 255), 6.0f);
			DrawLineAA(x, y - len, x, y + len, GetColor(120, 170, 255), 6.0f);
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(220.0f * shine));   // 細くて明るい線
			DrawLineAA(x - len, y, x + len, y, GetColor(220, 240, 255), 2.0f);
			DrawLineAA(x, y - len, x, y + len, GetColor(220, 240, 255), 2.0f);
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}


/**
 * @brief メニューを描く（選んでいるものは黄色の帯と ▶ で目立たせる）
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::RenderMenu() {
	constexpr int MENU_X = 150;
	constexpr int MENU_Y = 400;
	constexpr int MENU_SPACE = 64;
	int font = FontManager::GetInstance().Get(34, 5);
	unsigned int yellow = GetColor(255, 230, 80);

	for (int i = 0; i < MENU_COUNT; i++) {
		int y = MENU_Y + i * MENU_SPACE;
		if (i == m_select) {
			// 帯（左から右へだんだん透明になる）
			for (int k = 0; k < 10; k++) {
				SetDrawBlendMode(DX_BLENDMODE_ALPHA, 90 - k * 9);
				DrawBox(MENU_X - 30 + k * 34, y - 8, MENU_X + 4 + k * 34, y + 44, yellow, TRUE);
			}
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			// ▶ は少しだけ左右に動く
			int arrowX = MENU_X - 30 + (int)(4.0f * std::sin(m_time * 6.0f));
			DrawStringToHandle(arrowX, y, L"▶", yellow, font);
			DrawStringToHandle(MENU_X + 14, y, MENU_TEXT[i], yellow, font);
		}
		else {
			DrawStringToHandle(MENU_X + 14, y, MENU_TEXT[i], GetColor(170, 170, 190), font);
		}
	}

	// 操作のヒント（ゆっくり点滅）
	int alpha = 140 + (int)(100.0f * std::sin(m_time * 3.0f));
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	DrawStringToHandle(MENU_X, MENU_Y + MENU_COUNT * MENU_SPACE + 40, L"↑↓：選ぶ　スペース：決定",
		GetColor(255, 255, 255), FontManager::GetInstance().Get(22, 3));
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void TitleScene::Finalize() {
}
