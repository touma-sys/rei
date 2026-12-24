/**
 * @file   TutorialScene.cpp
 *
 * @brief  チュートリアルの場面に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/Game/Scene/TutorialScene.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/ImageManager.h"
#include "Game/System/Manager/InputManager.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
TutorialScene::TutorialScene()
	: m_dashCountAtStart{ 0 }
	, m_wasProtecting{ false }
	, m_endTimer{ 0.0f }
{
}



/**
 * @brief 初期化処理
 *
 * @param なし
 *
 * @return なし
 */
void TutorialScene::Initialize() {
	m_stage.Initialize();
	m_player.Initialize(Vector2D{ 100.0f, 100.0f });
	m_guide.Initialize();
	m_effects.Initialize();
}



/**
 * @brief 更新処理
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void TutorialScene::Update(float elapsedTime) {
	// ===== ポーズ（開いている間は、チュートリアルを止める） =====
	m_pause.Update(elapsedTime);
	switch (m_pause.GetAction()) {
	case Pause::ACTION_RETRY:
		m_nextScene = SceneType::Tutorial;   // チュートリアルを最初から
		return;
	case Pause::ACTION_TITLE:
		m_nextScene = SceneType::Title;      // タイトルへ
		return;
	}
	if (m_pause.IsPaused()) {
		return;
	}

	m_stage.UpdateBackground(elapsedTime);   // 背景の呼吸（ヒットストップや演出の間も、本当の時間で動かす）

	m_effects.Update(elapsedTime);   // エフェクトは本当の時間で動かす

	// ===== 全部終わった：少し待ってタイトルへ =====
	if (m_guide.IsFinished()) {
		m_endTimer += elapsedTime;
		if (m_endTimer >= END_WAIT_TIME) {
			m_nextScene = SceneType::Title;
		}
		return;
	}

	// ===== ステップが始まった瞬間：敵を出すなど =====
	if (m_guide.IsJustStarted()) {
		StartStep(m_guide.GetStep());
	}
	int step = m_guide.GetStep();

	// ===== ヒットストップ =====
	m_hitstop.Update(elapsedTime);
	float gameTime = elapsedTime;
	if (m_hitstop.IsStopping()) {
		gameTime = 0.0f;
	}

	// ===== 必殺技のカットイン中は、必殺技の演出だけ進めて、ほかは止める =====
	if (m_special.IsFreezing()) {
		m_special.UpdateFreeze(elapsedTime);
		return;
	}

	// ===== 入力（キーボードとコントローラー） =====
	InputManager& input = InputManager::GetInstance();

	// ===== プレイヤー（ジャンプした瞬間を見つけるため、動かす前に地面にいたか覚えておく） =====
	float groundY = m_stage.GetGroundY();
	bool wasGrounded = m_player.IsGrounded();
	m_stage.Update(gameTime);
	m_player.SetOfudaEnabled(step >= TutorialGuide::STEP_OFUDA);   // お札はお札のステップから使える
	m_player.Update(gameTime, m_stage);
	bool isJumped = wasGrounded && !m_player.IsGrounded() && input.IsDown(InputManager::ACTION_JUMP);

	// ===== 敵 =====
	for (int i = 0; i < GHOST_COUNT; i++) {
		m_ghosts[i].Update(gameTime, m_player.GetPosition(), groundY);
	}
	for (int i = 0; i < MINION_COUNT; i++) {
		m_minions[i].Update(gameTime, m_player.GetPosition(), groundY);
	}
	// 雑魚どうしが重ならないように押し合う
	Enemy* minionList[MINION_COUNT];
	for (int i = 0; i < MINION_COUNT; i++) {
		minionList[i] = &m_minions[i];
	}
	Enemy::SeparateEach(minionList, MINION_COUNT);

	// ===== お札・必殺技が追いかける敵 =====
	Rect playerRect = m_player.GetRect();
	Vector2D playerCenter{ playerRect.x + playerRect.width / 2.0f, playerRect.y + playerRect.height / 2.0f };
	Vector2D target{};
	bool hasTarget = FindNearestTarget(playerCenter, target);

	// ===== お札（お札のステップから使える） =====
	if (m_player.IsOfudaThrown()) {   // 投げられた（ステップと霊力の条件は Player が見ている）
		m_ofudaManager.Fire(m_player.GetPosition(), Vector2D{ m_player.GetFacing(), 0.0f });
	}
	m_ofudaManager.Update(gameTime, target, hasTarget);

	// ===== 必殺技（必殺技のステップから使える） =====
	bool canUseSpecial = (step >= TutorialGuide::STEP_SPECIAL);
	m_special.Update(canUseSpecial, m_player.GetSpiritGauge(), gameTime, playerCenter, target, hasTarget);

	// ===== 当たり判定・進み具合 =====
	CheckHits(step);
	UpdateProgress(step, gameTime, isJumped);
	m_guide.Update(elapsedTime);
}



/**
 * @brief ステップの始まり（必要な敵を出す・回数を数え始める）
 *
 * @param[in] step 始まったステップ
 *
 * @return なし
 */
void TutorialScene::StartStep(int step) {
	switch (step) {
	case TutorialGuide::STEP_DASH:
		m_dashCountAtStart = m_player.GetDashCount();   // ここから何回ダッシュしたかを数える
		break;

	case TutorialGuide::STEP_DASH_THROUGH:
	case TutorialGuide::STEP_OFUDA:
	case TutorialGuide::STEP_SPECIAL:
		// 動かない幽霊を3体並べる（上から落ちて地面に立つ）
		for (int i = 0; i < GHOST_COUNT; i++) {
			m_ghosts[i].Initialize(Vector2D{ 500.0f + 300.0f * i, 300.0f });
		}
		break;

	case TutorialGuide::STEP_BATTLE:
		// 残っている幽霊は片づけて、追いかけてくる雑魚（ゾンビ）を右から出す
		for (int i = 0; i < GHOST_COUNT; i++) {
			m_ghosts[i].Deactivate();
		}
		for (int i = 0; i < MINION_COUNT; i++) {
			m_minions[i].Initialize(Vector2D{ 850.0f + 170.0f * i, 300.0f });
			m_minions[i].SetImage(L"chara2");
		}
		break;
	}
}



/**
 * @brief 何をしたかを数えて、TutorialGuide に知らせる
 *
 * @param[in] step      今のステップ
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 * @param[in] isJumped  このフレームでジャンプしたか
 *
 * @return なし
 */
void TutorialScene::UpdateProgress(int step, float timeScale, bool isJumped) {
	bool isProtecting = m_special.IsProtecting();
	InputManager& input = InputManager::GetInstance();

	switch (step) {
	case TutorialGuide::STEP_MOVE:
		// 左右を押している時間を足していく
		if (input.IsDown(InputManager::ACTION_LEFT) || input.IsDown(InputManager::ACTION_RIGHT)) {
			m_guide.AddProgress(timeScale);
		}
		break;

	case TutorialGuide::STEP_JUMP:
		if (isJumped) {
			m_guide.AddProgress(1.0f);
		}
		break;

	case TutorialGuide::STEP_DASH:
		// ダッシュ回数は Player が数えているので、始まったときとの差を見る
		m_guide.SetProgress((float)(m_player.GetDashCount() - m_dashCountAtStart));
		break;

	case TutorialGuide::STEP_DASH_THROUGH:
	case TutorialGuide::STEP_OFUDA:
		m_guide.SetProgress((float)CountDeadGhosts());
		break;

	case TutorialGuide::STEP_SPECIAL:
		// 演出が始まった瞬間＝必殺技を使った
		if (isProtecting && !m_wasProtecting) {
			m_guide.AddProgress(1.0f);
		}
		break;

	case TutorialGuide::STEP_BATTLE:
		m_guide.SetProgress((float)CountDeadMinions());
		break;
	}

	m_wasProtecting = isProtecting;
}



/**
 * @brief ダッシュ・お札・必殺技と、幽霊・雑魚の当たり判定をする
 *
 * @param[in] step 今のステップ（お札のステップでは、ダッシュでは祓えないようにする）
 *
 * @return なし
 */
void TutorialScene::CheckHits(int step) {
	// 幽霊と雑魚をまとめて調べる（Minion も Enemy を継承しているので、Enemy* で扱える）
	Enemy* enemies[GHOST_COUNT + MINION_COUNT];
	for (int i = 0; i < GHOST_COUNT; i++) {
		enemies[i] = &m_ghosts[i];
	}
	for (int i = 0; i < MINION_COUNT; i++) {
		enemies[GHOST_COUNT + i] = &m_minions[i];
	}

	bool canDashHit = (step != TutorialGuide::STEP_OFUDA);   // お札の練習中は、お札でしか倒せない

	for (Enemy* enemy : enemies) {
		if (!enemy->IsAlive()) {
			continue;
		}

		// ダッシュ（同じダッシュで2回当たらないように、ダッシュの番号を見る）
		if (canDashHit && m_player.IsDashing() && IsOverlap(m_player.GetRect(), enemy->GetRect())
			&& m_player.GetDashCount() != enemy->GetLastHitDash()) {
			enemy->TakeDamage(1);
			m_effects.SpawnHit(Effects::CenterOf(enemy->GetRect()));
			enemy->OnHitDash(m_player.GetDashCount());
			m_hitstop.Start(0.1f);
		}

		// お札
		for (int j = 0; j < OfudaManager::MAX_OFUDA; j++) {
			Ofuda& ofuda = m_ofudaManager.GetOfuda(j);
			if (ofuda.IsActive() && enemy->IsAlive() && IsOverlap(ofuda.GetRect(), enemy->GetRect())) {
				enemy->TakeDamage(ofuda.GetDamage());
				m_effects.SpawnHit(Effects::CenterOf(ofuda.GetRect()));
				ofuda.Deactivate();
				m_hitstop.Start(0.05f);
			}
		}

		// 必殺技
		if (m_special.CheckHitEnemy(*enemy)) {
			m_hitstop.Start(0.05f);
			m_effects.SpawnHit(Effects::CenterOf(enemy->GetRect()));
		}

		// 祓った（このフレームで倒れた）→ 霊力が回復する
		if (!enemy->IsAlive()) {
			m_player.OnPurify();
			m_effects.SpawnPurify(enemy->GetPosition());
		}
	}
}



/**
 * @brief 一番近い敵（幽霊・雑魚）を探す
 *
 * @param[in]  from   ここから一番近い敵を探す（プレイヤーの中心）
 * @param[out] target 見つかった敵の中心
 *
 * @return true：見つかった / false：敵がいない
 */
bool TutorialScene::FindNearestTarget(Vector2D from, Vector2D& target) {
	bool  isFound = false;
	float nearest = 0.0f;   // 今まで見つけた中で一番近い距離（の2乗）

	Enemy* enemies[GHOST_COUNT + MINION_COUNT];
	for (int i = 0; i < GHOST_COUNT; i++) {
		enemies[i] = &m_ghosts[i];
	}
	for (int i = 0; i < MINION_COUNT; i++) {
		enemies[GHOST_COUNT + i] = &m_minions[i];
	}

	for (Enemy* enemy : enemies) {
		if (!enemy->IsAlive()) {
			continue;
		}
		Rect rect = enemy->GetRect();
		Vector2D center{ rect.x + rect.width / 2.0f, rect.y + rect.height / 2.0f };
		float dx = center.x - from.x;
		float dy = center.y - from.y;
		float distance = dx * dx + dy * dy;   // 比べるだけなので、ルートはいらない
		if (!isFound || distance < nearest) {
			isFound = true;
			nearest = distance;
			target = center;
		}
	}
	return isFound;
}



/**
 * @brief 祓った幽霊の数を数える
 *
 * @param なし
 *
 * @return 倒れている幽霊の数
 */
int TutorialScene::CountDeadGhosts() {
	int count = 0;
	for (int i = 0; i < GHOST_COUNT; i++) {
		if (!m_ghosts[i].IsAlive()) {
			count++;
		}
	}
	return count;
}



/**
 * @brief 倒した雑魚の数を数える
 *
 * @param なし
 *
 * @return 倒れている雑魚の数
 */
int TutorialScene::CountDeadMinions() {
	int count = 0;
	for (int i = 0; i < MINION_COUNT; i++) {
		if (!m_minions[i].IsAlive()) {
			count++;
		}
	}
	return count;
}



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void TutorialScene::Render() {
	m_effects.BeginWorld();   // ここから EndWorld() までに描いたものが揺れる

	// 背景（ゆっくり呼吸するように動く）※一番最初に描く
	m_stage.RenderBackground();

	m_stage.Render();
	for (int i = 0; i < GHOST_COUNT; i++) {
		m_ghosts[i].Render();
	}
	for (int i = 0; i < MINION_COUNT; i++) {
		m_minions[i].Render();
	}
	m_player.Render();
	m_ofudaManager.Render();
	m_effects.Render();      // 光と火花と光の粒
	m_effects.EndWorld();    // 揺れる画面を、本当の画面へ写す（説明パネルは揺らさない）
	m_special.Render();
	m_hud.RenderSpirit(m_player, 20, Screen::HEIGHT - 50);
	m_controlGuide.Render(300);   // 一番下の操作説明（霊力ゲージの右から）   // 霊力ゲージ（左下。上は説明パネルがあるので）

	// 説明パネル（必殺技のカットイン中は、じゃまにならないように出さない）
	if (!m_special.IsFreezing()) {
		m_guide.Render();
	}

	// ポーズ画面（一番上に描く）
	m_pause.Render();
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void TutorialScene::Finalize() {
	m_guide.Finalize();
	m_pause.Finalize();
	m_effects.Finalize();
}
