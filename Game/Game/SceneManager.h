#pragma once
#include "Scene.h"
#include <memory>
#include "SceneManager.h"
#include "TitleScene.h"
#include "ResultScene.h"
class SceneManager
{
public:
	void Initialize();                  // 最初の場面（タイトル）を作る
	void Update(float elapsedTime);     // 今の場面を動かして、必要なら切りかえる
	void Render();                      // 今の場面を描く
	void Finalize();                    // 終わるときの片づけ

private:
	void ChangeScene(SceneType type);   // 場面を切りかえる

	std::unique_ptr<Scene> m_currentScene;   // 今の場面
};