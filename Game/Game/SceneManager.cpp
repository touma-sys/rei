#include "pch.h"
#include "SceneManager.h"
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
void SceneManager::Initialize() {
	ChangeScene(SceneType::Title);   // 最初の場面
}

void SceneManager::Update(float elapsedTime) {
	m_currentScene->Update(elapsedTime);   // 今の場面を動かす

	SceneType next = m_currentScene->GetNextScene();   // メモを見る
	if (next != SceneType::None) {
		ChangeScene(next);                 // 切りかえる
	}
}

void SceneManager::Render() {
	m_currentScene->Render();
}

void SceneManager::Finalize() {
	if (m_currentScene) {
		m_currentScene->Finalize();
	}
}