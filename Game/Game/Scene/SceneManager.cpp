/**
 * @file   SceneManager.cpp
 *
 * @brief  場面の切りかえに関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "Game/Game/Scene/SceneManager.h"


/**
 * @brief 場面を切りかえる（今の場面を片づけて、新しい場面を作って準備する）
 *
 * @param[in] type 切りかえる先の場面の種類
 *
 * @return なし
 */
void SceneManager::ChangeScene(SceneType type) {
	// ① 今の場面の後片づけ
	if (m_currentScene) {
		m_currentScene->Finalize();
	}

	// ② 種類に合わせて、新しい場面を作る
	switch (type) {
	case SceneType::Title:
		m_currentScene = std::make_unique<TitleScene>();
		break;
	case SceneType::Game:
		m_currentScene = std::make_unique<GameScene>();
		break;
	case SceneType::Tutorial:
		m_currentScene = std::make_unique<TutorialScene>();
		break;
	case SceneType::GameClear:
		m_currentScene = std::make_unique<ResultScreen>(true);
		break;
	case SceneType::GameOver:
		m_currentScene = std::make_unique<ResultScreen>(false);
		break;
	}

	// ③ 新しい場面の準備
	m_currentScene->Initialize();
}

/**
 * @brief 初期化処理（最初の場面はタイトル）
 *
 * @param なし
 *
 * @return なし
 */
void SceneManager::Initialize() {
	ChangeScene(SceneType::Title);   // 最初の場面
}

/**
 * @brief 更新処理（今の場面を動かして、切りかえの合図があれば切りかえる）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void SceneManager::Update(float elapsedTime) {
	m_currentScene->Update(elapsedTime);   // 今の場面を動かす

	SceneType next = m_currentScene->GetNextScene();   // メモを見る
	if (next == SceneType::Exit) {
		m_isEnd = true;                    // ゲーム終了：場面は切りかえず、WinMain のループを終わらせる
	}
	else if (next != SceneType::None) {
		ChangeScene(next);                 // 切りかえる
	}
}

/**
 * @brief 描画処理（今の場面を描く）
 *
 * @param なし
 *
 * @return なし
 */
void SceneManager::Render() {
	m_currentScene->Render();
}

/**
 * @brief 終了処理（今の場面を片づける）
 *
 * @param なし
 *
 * @return なし
 */
void SceneManager::Finalize() {
	if (m_currentScene) {
		m_currentScene->Finalize();
	}
}



/**
 * @brief ゲームを終わるかを取得する（タイトルで「ゲーム終了」が選ばれたら true）
 *
 * @param なし
 *
 * @return true：終わる / false：続ける
 */
bool SceneManager::IsEnd() {
	return m_isEnd;
}
