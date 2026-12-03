#pragma once
enum class SceneType
{
	None,     // 切りかえない（今の場面のまま）
	Title,    // タイトル
	Game,     // ゲーム
	Result,   // リザルト
};
class Scene
{
public:
	virtual ~Scene() = default; 

	// 初期化処理
	virtual void Initialize()=0;

	// 更新処理
	virtual void Update(float elapsedTime)=0;

	// 描画処理
	virtual void Render()=0;

	// 終了処理
	virtual void Finalize()=0;
};