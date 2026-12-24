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
#include "pch.h"
#include "Game/Game/Scene/Game.h"
#include "Game/Game/Common/Screen.h"
#include "Game/System/Manager/ImageManager.h"
#include "Game/System/Manager/FontManager.h"



// メンバ関数の定義 ===========================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Game::Game()
	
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
	// 画像を全部読み込む（どの場面でも使えるように、場面より先に）
	ImageManager::GetInstance().LoadAll();

	m_sceneManager.Initialize();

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
	InputManager::GetInstance().Update();   // ボタンの状態を読む（場面の更新より先に、1フレームに1回）
	m_sceneManager.Update(elapsedTime);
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
	m_sceneManager.Render();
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
	m_sceneManager.Finalize();

	// 画像を全部片づける（場面の片づけが終わってから）
	ImageManager::GetInstance().Clear();
	// フォントも全部片づける
	FontManager::GetInstance().Clear();
}



/**
 * @brief ゲームを終わるかを取得する（WinMain のループが見る）
 *
 * @param なし
 *
 * @return true：終わる / false：続ける
 */
bool Game::IsEnd()
{
	return m_sceneManager.IsEnd();
}
