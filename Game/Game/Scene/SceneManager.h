/**
 * @file   SceneManager.h
 *
 * @brief  場面の切りかえに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include "Game/Game/Scene/Scene.h"
#include <memory>
#include "Game/Game/Scene/TitleScene.h"
#include "Game/Game/Scene/ResultScene.h"
#include"Game/Game/Scene/GameScene.h"
#include "Game/Game/Scene/TutorialScene.h"
class SceneManager
{
public:
	void Initialize();                  // 最初の場面（タイトル）を作る
	void Update(float elapsedTime);     // 今の場面を動かして、必要なら切りかえる
	void Render();                      // 今の場面を描く
	void Finalize();                    // 終わるときの片づけ
	bool IsEnd();                       // ゲームを終わるか（「ゲーム終了」が選ばれたら true）

private:
	void ChangeScene(SceneType type);   // 場面を切りかえる
	std::unique_ptr<Scene> m_currentScene;   // 今の場面
	bool m_isEnd = false;                    // ゲームを終わるか
};