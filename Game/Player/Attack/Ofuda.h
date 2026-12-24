/**
 * @file   Ofuda.h
 *
 * @brief  お札（投げる・ホーミング）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include"Game/Game/Common/GameMath.h"
#include"Game/Game/Common/Screen.h"
#include"Game/System/Manager/ImageManager.h"
// クラスの定義 ===========================================================
/**
 * @brief お札（まっすぐ飛び、近くの敵をホーミングする）
 */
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
	void SetImage(const std::wstring& imageName);
    Vector2D m_position;
	Vector2D m_velocity;
    bool m_isActive;//移動中か
    static constexpr float RADIUS = 10.0f;//お札のの大きさ
private:
	static constexpr float SPEED = 600;//お札の速さ
	static constexpr  float HOMING_RANGE =200.0f;
	static constexpr int DAMAGE = 1;   // ふつうのお札のダメージ
	std::wstring m_imageName = L"ofuda";   ///< 使う画像の名前（最初は普通のお札）
};