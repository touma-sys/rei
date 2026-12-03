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