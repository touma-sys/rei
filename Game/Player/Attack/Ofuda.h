#pragma once
#include"Game/Game/GameMath.h"
#include"Game/Game/Screen.h"
class Ofuda
{
public:
	Ofuda();
	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(float timeScale, Vector2D targetPosition, bool toTarge);

	// 描画処理
	virtual void Render();
	virtual int GetDamage();
	// 終了処理
	void Fire(Vector2D startPosition, Vector2D direction);
	Rect GetRect();
	bool IsActive();
	void Deactivate();
	Vector2D GetPosition();
    Vector2D m_position;
	Vector2D m_velocity;
    bool m_isActive;//移動中か
    static constexpr float RADIUS = 10.0f;//お札のの大きさ
private:
	static constexpr float SPEED = 600;//お札の速さ
	static constexpr  float HOMING_RANGE =200.0f;
	static constexpr int DAMAGE = 2;   // ふつうのお札のダメージ
};