/**
 * @file   Scene.h
 *
 * @brief  場面の種類と、場面の親クラスに関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once

// 場面の種類
enum class SceneType
{
	None,       // 切りかえない
	Title,      // タイトル
	Game,       // ゲーム
	Tutorial,   // チュートリアル
	GameClear,  // リザルト（クリア）
	GameOver,   // リザルト（負け）
	Exit,       // ゲームを終わる（タイトルの「ゲーム終了」）
};
class Scene
{
public:
	virtual ~Scene() = default;

	virtual void Initialize() = 0;
	virtual void Update(float elapsedTime) = 0;
	virtual void Render() = 0;
	virtual void Finalize() = 0;

	// 次に行きたい場面を取得する（SceneManager が見る）
	SceneType GetNextScene() const { return m_nextScene; }

protected:
	SceneType m_nextScene = SceneType::None;   // 次に行きたい場面のメモ
};