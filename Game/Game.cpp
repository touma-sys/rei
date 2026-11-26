/**
 * @file   Game.cpp
 *
 * @brief  ゲーム全体に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   日付
 */

// ヘッダファイルの読み込み ===================================================
#include "Game.h"

#include "Game/Screen.h"




// メンバ関数の定義 ===========================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Game::Game()
	: m_key{ 0 }
	, m_oldKey{ 0 }
	,m_isHit{0}
{
	// 乱数の初期値を設定
	SRand(static_cast<int>(time(nullptr)));
}



/**
 * @brief デストラクタ
 */
Game::~Game()
{

}



/**
 * @brief 初期化処理
 *
 * @param なし
 *
 * @return なし
 */
void Game::Initialize()
{
	m_stage.Initialize();
	m_enemy.Initialize(Vector2D{ 600.0f,550.0f });
	// ゲームの初期化
	m_player.Initialize(Vector2D{100.0f,100.0f});
	m_boss.Initialize(Vector2D{ 900.0f, 300.0f });
}



/**
 * @brief 更新処理
 *
 * @param なし
 *
 * @return なし
 */
void Game::Update(float elapsedTime)
{
	m_hitstop.Update(elapsedTime);
	float gameTime = elapsedTime;   // ふだんは本当の時間
	if (m_hitstop.IsStopping()) {
		gameTime = 0.0f;
	}
	
	// キー入力の取得
	m_oldKey = m_key;
	m_key    = GetJoypadInputState(DX_INPUT_KEY_PAD1);
	// ゲームの更新	
	m_stage.Update(gameTime);
	m_enemy.Update(gameTime, m_player.GetPosition());
	m_player.Update(m_key, m_oldKey, gameTime,m_stage.GetGroundY());
	//m_isHit = IsOverlap(m_player.GetPosition()m_enemy.GrtRect);
	m_isHit = m_enemy.IsAlive() && IsOverlap(m_player.GetRect(), m_enemy.GetRect());
	//ダッシュ攻撃の攻撃力の数値変えれる
	if (m_isHit && m_player.IsDashing()&& m_player.GetDashCount()!=m_enemy.GetLastHitDash()) {
		
		m_enemy.TakeDamage(1);
		//m_ofuda.Deactivate();
		//ダッシュのヒットストップの秒数
		m_hitstop.Start(0.1f);
		m_enemy.OnHitDash(m_player.GetDashCount());
	}
	
	bool shotNow = (m_key & PAD_INPUT_3) != 0;
	bool shotBefore = (m_oldKey & PAD_INPUT_3) != 0;
	if (shotNow && !shotBefore) {
		m_ofuda.Fire(m_player.GetPosition(), Vector2D{m_player.GetFacing(),0.0f});
	}
	m_ofuda.Update(gameTime, m_enemy.GetPosition(),m_enemy.IsAlive());
	
	if (m_ofuda.IsActive() && IsOverlap(m_ofuda.GetRect(), m_enemy.GetRect()) && m_enemy.IsAlive()) {
		m_enemy.TakeDamage(m_ofuda.GetDamage());
		m_ofuda.Deactivate();
		//お札のヒットストップの秒数
		m_hitstop.Start(0.05f);
	}
	m_specialsttack.Update(m_key, m_oldKey, gameTime, m_player.GetPosition(),m_player.GetFacing());
	m_specialsttack.CheckHit(m_enemy, m_boss);
	m_boss.Update(gameTime, m_player.GetPosition());
}



/**
 * @brief 描画処理
 *
 * @param[in] なし
 *
 * @return なし
 */
void Game::Render()
{
	// ゲームの描画
    m_stage.Render();
    m_enemy.Render();
	m_player.Render();
	m_ofuda.Render();
	m_specialsttack.Render();
	if (m_isHit) {
		DrawString(10, 40, L"HIT", GetColor(255, 255, 0));
	}
	m_boss.Render();
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void Game::Finalize()
{
	// ゲームの終了処理

}
