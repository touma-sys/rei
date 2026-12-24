/**
 * @file   GameScene.cpp
 *
 * @brief  ボス戦の場面に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   日付
 */

 // ヘッダファイルの読み込み ===================================================
#include "pch.h"
#include "Game/Game/Scene/GameScene.h"

#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/ImageManager.h"
#include "Game/Game/Common/ResultData.h"
#include "Game/System/Manager/InputManager.h"




// メンバ関数の定義 ===========================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
GameScene::GameScene()
	: m_isHit{ 0 }
	, m_endTimer{0}
	, m_playTime{ 0.0f }
	, m_specialCount{ 0 }
	, m_wasProtecting{ false }
	, m_damageBefore{ 0 }
	, m_continueCount{ 0 }
{
	
}







/**
 * @brief 初期化処理
 *
 * @param なし
 *
 * @return なし
 */
void GameScene::Initialize()
{
	m_stage.Initialize();
	// ゲームの初期化
	m_player.Initialize(Vector2D{ 100.0f,550.0f });
	m_boss.Initialize(Vector2D{ 900.0f, 300.0f });
	m_effects.Initialize();
	m_intro.Start();          // ボスの登場演出から始める
	m_hud.ResetBossBar();     // 体力バーは空から、登場演出の途中で伸ばす

	// 「この形態から再挑戦」で来たとき：前の続きから始める（プレイヤーの体力・霊力は満タン）
	ResultData& result = ResultData::GetInstance();
	if (result.TakeContinueRequest()) {
		m_boss.StartFromPhase(result.GetReachedPhase());   // やられた形態の始まりから
		m_playTime     = result.GetPlayTime();             // タイマーは、やられたときの時間から
		m_specialCount = result.GetSpecialCount();         // 必殺技の回数も引きつぐ
		m_damageBefore = result.GetDamageTaken();          // 受けたダメージも足していく
		m_continueCount = result.GetContinueCount() + 1;
	}
}



/**
 * @brief 更新処理
 *
 * @param なし
 *
 * @return なし
 */
void GameScene::Update(float elapsedTime)
{
	// ===== ポーズ（開いている間は、ゲームを止める） =====
	m_pause.Update(elapsedTime);
	switch (m_pause.GetAction()) {
	case Pause::ACTION_RETRY:
		m_nextScene = SceneType::Game;    // ボス戦を最初から
		return;
	case Pause::ACTION_TITLE:
		m_nextScene = SceneType::Title;   // タイトルへ
		return;
	}
	if (m_pause.IsPaused()) {
		return;
	}

	m_stage.UpdateBackground(elapsedTime, m_boss.GetPhase());   // 背景の呼吸と空気の色（形態で青 → 紫 → 赤）

	// ===== ボスの登場演出（この間は戦わない。タイムも数えない） =====
	if (m_intro.IsPlaying()) {
		m_effects.Update(elapsedTime);
		m_intro.Update(elapsedTime);
		if (m_intro.ConsumeAppearStart()) {
			m_boss.StartWarpAppear(BossIntro::APPEAR_TIME);   // ワープの出現を、ゆっくり見せる
		}
		if (m_intro.ConsumeImpact()) {
			m_effects.Shake(12.0f, 0.5f);                    // ボスが出きった：大きく揺れる
		}
		if (m_intro.IsBossVisible()) {
			m_boss.UpdateIntro(elapsedTime);                 // 出てくる演出と待機のアニメーションだけ進める
		}
		if (m_intro.IsHudVisible()) {
			m_hud.Update(elapsedTime, m_boss);               // 体力バーが左から伸びていく
		}
		return;
	}

	m_effects.Update(elapsedTime);   // エフェクトは本当の時間で動かす（ヒットストップ中も光る）

	// HUD（ボスの体力バーをなめらかに動かす）
	m_hud.Update(elapsedTime, m_boss);

	// ゲームオーバーなら止める
	if (!m_player.IsAlive()) {
		// やられたときの演出（止まる → スローで倒れる → 霊力が抜ける → 暗転）。ボスや弾は止めたまま
		m_playerDefeat.Update(elapsedTime);
		m_player.SetDefeatLook(m_playerDefeat.GetFallRate(), m_playerDefeat.GetBrightness());
		m_player.UpdateDefeat(elapsedTime * m_playerDefeat.GetTimeScale(), m_stage);
		m_endTimer += elapsedTime;
		if (m_playerDefeat.IsFinished()) {   // 演出が終わったら
			// 結果を書いてから、リザルトへ
			ResultData::GetInstance().Set(false, m_playTime,
				m_damageBefore + m_player.GetMaxHP() - m_player.GetHP(), m_specialCount, m_boss.GetPhase(), m_continueCount);
			m_nextScene = SceneType::GameOver;   // メモを書く
	
		}
		return;
	}
	if (!m_boss.IsAlive()) {
		// ボスを倒したときの演出（止まる → スロー → 弾ける → 光の柱 →「祓い完了」）
		m_defeat.Update(elapsedTime);
		if (m_defeat.ConsumeBurst()) {
			m_effects.Shake(14.0f, 0.8f);                       // 弾けた：大きく揺れる
			m_effects.SpawnPurify(m_boss.GetPosition(), 80);    // たくさんの光の粒が昇る
		}
		// ボスの時間だけ、止めたりスローにしたりする（浄化のアニメと落ちる動きがゆっくりになる）
		m_boss.Update(elapsedTime * m_defeat.GetTimeScale(), m_player.GetPosition(), m_stage.GetGroundY());
		m_endTimer += elapsedTime;
		if (m_defeat.IsFinished()) {       // 演出が終わったら
			// 結果を書いてから、リザルトへ
			ResultData::GetInstance().Set(true, m_playTime,
				m_damageBefore + m_player.GetMaxHP() - m_player.GetHP(), m_specialCount, m_boss.GetPhase(), m_continueCount);
			m_nextScene = SceneType::GameClear;   // メモを書く

		}
		return;
	}
	m_playTime += elapsedTime;   // タイム（ポーズ中・終わったあとは数えない）

	m_hitstop.Update(elapsedTime);
	float gameTime = elapsedTime;   // ふだんは本当の時間
	if (m_hitstop.IsStopping()) {
		gameTime = 0.0f;
	}

	// 必殺技がボスに当たったあとのスロー（本当の時間で減らす）
	m_slowMotion.Update(elapsedTime);
	gameTime *= m_slowMotion.GetScale();

	// 必殺技のカットイン中は、必殺技の演出だけ進めて、ほかは全部止める
	if (m_specialsttack.IsFreezing()) {
		m_specialsttack.UpdateFreeze(elapsedTime);
		return;
	}

	// ゲームの更新	
	m_stage.Update(gameTime);
	m_enemy.Update(gameTime, m_player.GetPosition(), m_stage.GetGroundY());
	m_player.Update(gameTime, m_stage);
	bool wasBossAlive = m_boss.IsAlive();     // ボスを倒した瞬間を見つけるため
	bool wasEnemyAlive = m_enemy.IsAlive();   // このフレームで祓ったかを、あとで調べるため
	m_isHit = m_enemy.IsAlive() && IsOverlap(m_player.GetRect(), m_enemy.GetRect());
	//ダッシュ攻撃の攻撃力の数値変えれる
	if (m_isHit && m_player.IsDashing() && m_player.GetDashCount() != m_enemy.GetLastHitDash()) {

		m_enemy.TakeDamage(1);
		m_effects.SpawnHit(Effects::CenterOf(m_enemy.GetRect()));
		//ダッシュのヒットストップの秒数
		m_hitstop.Start(0.1f);
		m_enemy.OnHitDash(m_player.GetDashCount());
	}

	// お札：プレイヤーが投げたら（霊力が足りたら）お札を出す
	if (m_player.IsOfudaThrown()) {
		m_OfudaManager.Fire(m_player.GetPosition(), Vector2D{ m_player.GetFacing(),0.0f });
	}
	m_OfudaManager.Update(gameTime, m_enemy.GetPosition(), m_enemy.IsAlive());

	// ===== お札の当たり判定（幽霊・ボス）=====
	for (int i = 0; i < OfudaManager::MAX_OFUDA; i++) {
		Ofuda& ofuda = m_OfudaManager.GetOfuda(i);   // i 番目のお札
		if (!ofuda.IsActive()) continue;              // 飛んでいないお札はとばす

		// 幽霊
		if (m_enemy.IsAlive() && IsOverlap(ofuda.GetRect(), m_enemy.GetRect())) {
			m_enemy.TakeDamage(ofuda.GetDamage());
			m_effects.SpawnHit(Effects::CenterOf(ofuda.GetRect()));
			ofuda.Deactivate();
			//お札のヒットストップの秒数
			m_hitstop.Start(0.05f);
			continue;   // このお札は消えたので、ボスとは判定しない
		}

		// ボス
		if (m_boss.IsAlive() && IsOverlap(ofuda.GetRect(), m_boss.GetRect())) {
			m_boss.TakeDamage(ofuda.GetDamage());
			m_effects.SpawnHit(Effects::CenterOf(ofuda.GetRect()));
			m_effects.Shake(3.0f, 0.1f);
			ofuda.Deactivate();
			m_hitstop.Start(0.05f);
		}
	}

	// ===== ボスへの攻撃 =====
	// ダッシュ攻撃
	if (m_boss.IsAlive() && IsOverlap(m_player.GetRect(), m_boss.GetRect()) && m_player.IsDashing()
		&& m_player.GetDashCount() != m_boss.GetLastHitDash()) {
		m_boss.TakeDamage(1);
		m_effects.SpawnHit(Effects::CenterOf(m_boss.GetRect()));
		m_effects.Shake(5.0f, 0.15f);
		m_hitstop.Start(0.1f);
		m_boss.OnHitDash(m_player.GetDashCount());
	}

	// ===== 必殺技 =====
	Rect playerRect = m_player.GetRect();
	Vector2D playerCenter{ playerRect.x + playerRect.width / 2.0f, playerRect.y + playerRect.height / 2.0f };
	Vector2D specialTarget{};
	bool hasSpecialTarget = FindSpecialTarget(playerCenter, specialTarget);   // 一番近い敵（ボスは本物だけ）
	m_specialsttack.Update(true, m_player.GetSpiritGauge(), gameTime, playerCenter, specialTarget, hasSpecialTarget);
	// 演出が始まった瞬間＝必殺技を使った（リザルトのランクに使う）
	if (m_specialsttack.IsProtecting() && !m_wasProtecting) {
		m_specialCount++;
	}
	m_wasProtecting = m_specialsttack.IsProtecting();
	if (m_specialsttack.CheckHitEnemy(m_enemy)) {
		m_hitstop.Start(0.05f);
		m_effects.SpawnHit(Effects::CenterOf(m_enemy.GetRect()));
	}
	if (m_specialsttack.CheckHitBoss(m_boss)) {
		m_effects.SpawnHit(Effects::CenterOf(m_boss.GetRect()));
		m_effects.Shake(6.0f, 0.2f);
		m_slowMotion.Start(SLOW_TIME, SLOW_SCALE);   // ボスに当たったらスロー
	}
	// 演出中は、ボスの弾を全部消す
	if (m_specialsttack.IsProtecting()) {
		m_boss.ClearBullets();
	}
	m_boss.Update(gameTime, m_player.GetPosition(), m_stage.GetGroundY());

	// 幽霊を祓った（このフレームで倒れた）→ 霊力が回復する
	if (wasEnemyAlive && !m_enemy.IsAlive()) {
		m_player.OnPurify();
		m_effects.SpawnPurify(m_enemy.GetPosition());
	}

	// ===== 召喚された雑魚への攻撃 =====
	for (int i = 0; i < Minions::MAX_MINIONS; i++) {
		Enemy& minion = m_boss.GetMinion(i);
		if (!minion.IsAlive()) continue;

		// ダッシュ攻撃
		if (IsOverlap(m_player.GetRect(), minion.GetRect()) && m_player.IsDashing()
			&& m_player.GetDashCount() != minion.GetLastHitDash()) {
			minion.TakeDamage(1);
			m_effects.SpawnHit(Effects::CenterOf(minion.GetRect()));
			minion.OnHitDash(m_player.GetDashCount());
			m_hitstop.Start(0.1f);
		}

		// お札（10枚全部と判定する）
		for (int j = 0; j < OfudaManager::MAX_OFUDA; j++) {
			Ofuda& ofuda = m_OfudaManager.GetOfuda(j);
			if (ofuda.IsActive() && minion.IsAlive() && IsOverlap(ofuda.GetRect(), minion.GetRect())) {
				minion.TakeDamage(ofuda.GetDamage());
				m_effects.SpawnHit(Effects::CenterOf(ofuda.GetRect()));
				ofuda.Deactivate();
				m_hitstop.Start(0.05f);
			}
		}

		// 必殺技
		if (m_specialsttack.CheckHitEnemy(minion)) {
			m_hitstop.Start(0.05f);
			m_effects.SpawnHit(Effects::CenterOf(minion.GetRect()));
		}

		// 祓った（このフレームで倒れた）→ 霊力が回復する
		if (!minion.IsAlive()) {
			m_player.OnPurify();
			m_effects.SpawnPurify(minion.GetPosition());
		}
	}

	// ===== ボスの大きな変化：倒した・形態が切りかわり始めた =====
	if (wasBossAlive && !m_boss.IsAlive()) {
		m_defeat.Start();                                           // 倒した：演出を始める（大きく揺らすのは、弾けたとき）
		m_effects.Shake(6.0f, 0.3f);                                // とどめの一撃の手ごたえ
		m_effects.SpawnHit(m_boss.GetPosition());                   // 当たった光
	}
	bool isBossChanging = m_boss.IsChangingPhase();
	if (isBossChanging && !m_wasBossChanging && m_boss.IsAlive()) {
		m_effects.Shake(3.0f, 0.3f);                                // 形態が切りかわり始めた（力をため始める：小さく揺れる）
	}
	m_wasBossChanging = isBossChanging;
	if (m_boss.ConsumePhaseBurst()) {
		m_effects.Shake(10.0f, 0.5f);                               // ためた力が弾けた：大きく揺れる
		m_effects.SpawnPurify(m_boss.GetPosition(), 40);            // 光の粒が飛び散る
	}

	int hpBefore = m_player.GetHP();   // ダメージを受けたかを、あとで調べるため

	// ===== プレイヤーが敵にぶつかったらダメージ（ダッシュ中は攻撃なので受けない） =====
	if (!m_player.IsDashing()) {
		Rect playerRect = m_player.GetRect();
		bool isTouched = false;
		float touchX = 0.0f;   // ぶつかった相手の中心X（そこから離れる向きに飛ぶ）

		// 幽霊
		if (m_enemy.IsAlive() && IsOverlap(playerRect, m_enemy.GetRect())) {
			isTouched = true;
			Rect r = m_enemy.GetRect();
			touchX = r.x + r.width / 2.0f;
		}
		// 雑魚
		for (int i = 0; i < Minions::MAX_MINIONS; i++) {
			Enemy& minion = m_boss.GetMinion(i);
			if (minion.IsAlive() && IsOverlap(playerRect, minion.GetRect())) {
				isTouched = true;
				Rect r = minion.GetRect();
				touchX = r.x + r.width / 2.0f;
			}
		}
		// ボスの体（突撃など）
		if (m_boss.IsAlive() && IsOverlap(playerRect, m_boss.GetRect())) {
			isTouched = true;
			Rect r = m_boss.GetRect();
			touchX = r.x + r.width / 2.0f;
		}

		if (isTouched && !m_specialsttack.IsProtecting()) {   // 必殺技の演出中は無敵
			m_player.TakeDamage(1, touchX);
		}
	}

	// ===== ボスの弾に当たったらダメージ =====
	if (m_boss.HitBullet(m_player.GetRect()) && !m_specialsttack.IsProtecting()) {   // 必殺技の演出中は無敵
		m_player.TakeDamage(1, m_boss.GetPosition().x);   // 弾はボスから飛んでくるので、ボスから離れる向きに飛ぶ
	}

	// ===== ボスの大技：安全地帯にいなければ、体力を1に（体力1ならやられる） =====
	if (m_boss.ConsumeUltimateHit()) {
		m_effects.Shake(16.0f, 0.6f);   // 全画面攻撃：いちばん大きく揺れる
		Rect playerRect = m_player.GetRect();
		Vector2D playerCenter{ playerRect.x + playerRect.width / 2.0f, playerRect.y + playerRect.height / 2.0f };
		if (!m_boss.IsInSafeZone(playerCenter)) {
			m_player.TakeUltimateDamage();
		}
	}

	// ダメージを受けた（体力が減った）→ 画面が揺れる
	if (m_player.GetHP() < hpBefore) {
		m_effects.Shake(8.0f, 0.3f);
	}

	// やられた瞬間 → やられたときの演出を始める
	if (hpBefore > 0 && !m_player.IsAlive()) {
		m_playerDefeat.Start();
		m_effects.Shake(12.0f, 0.5f);   // ふつうのダメージより大きく揺れる
		m_effects.SpawnHit(Effects::CenterOf(m_player.GetRect()));
	}
}



/**
 * @brief 描画処理
 *
 * @param[in] なし
 *
 * @return なし
 */
void GameScene::Render()
{
	m_effects.BeginWorld();   // ここから EndWorld() までに描いたものが揺れる

	// 背景（ゆっくり呼吸するように動く）※一番最初に描く
	m_stage.RenderBackground();

	// ゲームの描画
	m_stage.Render();
	m_enemy.Render();
	m_player.Render();
	if (!m_player.IsAlive()) {
		m_playerDefeat.RenderGlow(Effects::CenterOf(m_player.GetRect()));   // 体から抜けていく霊力の光（加算）
	}
	m_OfudaManager.Render();
	if (m_intro.IsPlaying()) {
		m_intro.RenderBack(m_boss.GetPosition(), m_stage.GetGroundY());   // 暗さ・召喚陣・光の柱・光の輪（ボスの後ろ）
	}
	if (!m_boss.IsAlive()) {
		m_defeat.RenderBack();   // 倒したとき：止まっている間、画面を少し暗くする（ボスの後ろ）
	}
	if (m_intro.IsBossVisible()) {
		m_boss.Render();     // 登場演出で出てくる前は描かない
	}
	if (!m_boss.IsAlive()) {
		m_defeat.RenderGlow(m_boss.GetPosition(), m_stage.GetGroundY());   // 光の輪・光の柱（ボスの上に加算で重ねる）
	}
	m_effects.Render();      // 光と火花と光の粒
	m_effects.EndWorld();    // 揺れる画面を、ずらして本当の画面へ写す（HUD は揺らさない）
	// HUD（体力・ボスの体力バー・必殺技・タイム）。登場演出でボスが出きるまでは出さない
	if (m_intro.IsHudVisible()) {
		m_hud.Render(m_player, m_boss, m_specialsttack, m_playTime);
	}

	m_specialsttack.Render();   // 必殺技はボスより手前に描く（カットインが一番上）

	// 終わったときの文字（2秒たったらリザルトへ）
	if (!m_player.IsAlive()) {
		m_playerDefeat.RenderFront();   // 赤い光・ふちの赤黒さ・暗転（文字は出さない）
	}
	else if (!m_boss.IsAlive()) {
		m_defeat.RenderFront();   // 白い光・「祓い完了」
	}

	// 登場演出の名前・「討伐開始！」・スキップの案内
	if (m_intro.IsPlaying()) {
		m_intro.RenderFront(m_boss.GetTitleName());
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
void GameScene::Finalize()
{
	// ゲームの終了処理
	m_pause.Finalize();
	m_effects.Finalize();

}



/**
 * @brief 必殺技のお札が追いかける、一番近い敵を探す（幽霊・雑魚・ボス。ボスは本物だけ）
 *
 * @param[in]  from   ここから一番近い敵を探す（プレイヤーの中心）
 * @param[out] target 見つかった敵の中心
 *
 * @return true：見つかった / false：敵がいない
 */
bool GameScene::FindSpecialTarget(Vector2D from, Vector2D& target) {
	bool  isFound = false;
	float nearest = 0.0f;   // 今まで見つけた中で一番近い距離（の2乗）

	// 四角の中心までの距離を調べて、一番近ければ覚える
	auto check = [&](Rect rect) {
		Vector2D center{ rect.x + rect.width / 2.0f, rect.y + rect.height / 2.0f };
		float dx = center.x - from.x;
		float dy = center.y - from.y;
		float distance = dx * dx + dy * dy;   // 比べるだけなので、ルートはいらない
		if (!isFound || distance < nearest) {
			isFound = true;
			nearest = distance;
			target = center;
		}
	};

	// 幽霊
	if (m_enemy.IsAlive()) {
		check(m_enemy.GetRect());
	}
	// 召喚された雑魚
	for (int i = 0; i < Minions::MAX_MINIONS; i++) {
		Enemy& minion = m_boss.GetMinion(i);
		if (minion.IsAlive()) {
			check(minion.GetRect());
		}
	}
	// ボス（本物だけ。形態の切りかわり中は狙わない）
	if (m_boss.IsAlive() && !m_boss.IsChangingPhase()) {
		check(m_boss.GetRect());
	}

	return isFound;
}
