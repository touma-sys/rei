/**
 * @file   Ofuda.cpp
 *
 * @brief  お札（投げる・ホーミング）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Ofuda.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Ofuda::Ofuda()
	: m_position{}
	, m_velocity{}
	, m_isActive{ false }   // 飛んでいるか
{

}



/**
 * @brief 初期化処理
 *
 * @param なし
 *
 * @return なし
 */
void Ofuda::Initialize() {
}



/**
 * @brief 更新処理（移動・画面外で消える・ホーミング）
 *
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 * @param[in] targetPosition ホーミングで追いかける相手の位置
 * @param[in] toTarge ホーミングするか
 *
 * @return なし
 */
void Ofuda::Update(float timeScale ,Vector2D targetPosition,bool toTarge) {
	if (m_isActive) {
		
		m_position.x += m_velocity.x * timeScale;
		m_position.y += m_velocity.y * timeScale;
		// 画面の外に出たら消える
		if (m_position.x < 0.0f ||
			m_position.x > Screen::WIDTH ||
			m_position.y < 0.0f ||
			m_position.y > Screen::HEIGHT) {
			m_isActive = false;
		}
		Vector2D toTarget;
		
		toTarget.x = targetPosition.x - m_position.x;   // 行きたい場所 − 今いる場所
		toTarget.y = targetPosition.y - m_position.y;

		
		float length = std::sqrt(toTarget.x * toTarget.x + toTarget.y * toTarget.y);
		if (m_isActive&& toTarge) {
			if (length <= HOMING_RANGE) {
				toTarget.x = toTarget.x / length;
				toTarget.y = toTarget.y / length;
				m_velocity.x = toTarget.x * SPEED;
				m_velocity.y = toTarget.y * SPEED;
			}
		}

	}
}



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void Ofuda::Render() {
	if (m_isActive) {
		// ===== 画像の描画 =====
		// ofuda.png / ofuda_spe.png は 32×64 の1枚だけの画像なので、切り取らずにそのまま描く
		constexpr float SCALE = 1.0f;   // 縮小率（画像がもう小さいので、そのまま）

		// 描く場所（画像の中心）：お札の位置にそのまま合わせる
		int drawX = (int)m_position.x;
		int drawY = (int)m_position.y;

		// m_imageName：普通のお札は "ofuda"、必殺技のお札は "ofuda_spe"
		int handle = ImageManager::GetInstance().Get(m_imageName);
		DrawRotaGraph(drawX, drawY, SCALE, DX_PI / 2, handle, TRUE);   // 90度回して横向きにする
	}
}



/**
 * @brief お札を投げる
 *
 * @param[in] startPosition 最初の位置
 * @param[in] direction 投げる向き
 *
 * @return なし
 */
void Ofuda::Fire(Vector2D startPosition, Vector2D direction) {
	m_position = startPosition;
	m_velocity.x = direction.x *SPEED;   // 向き × 速さ
	m_velocity.y = direction.y * SPEED;
	m_isActive = true;
}



/**
 * @brief 当たり判定用の四角形を取得する
 *
 * @param なし
 *
 * @return 当たり判定用の四角形
 */
Rect Ofuda::GetRect() {
	return Rect{ m_position.x - RADIUS, m_position.y - RADIUS, RADIUS * 2, RADIUS * 2 };
}



/**
 * @brief 飛んでいるかを取得する
 *
 * @param なし
 *
 * @return true：飛んでいる / false：飛んでいない
 */
bool Ofuda::IsActive() {
	return m_isActive;
}



/**
 * @brief お札を消す
 *
 * @param なし
 *
 * @return なし
 */
void Ofuda::Deactivate() {
	m_isActive = false;
}



/**
 * @brief 位置を取得する
 *
 * @param なし
 *
 * @return 位置
 */
Vector2D Ofuda::GetPosition() {
	return m_position;
}



/**
 * @brief 与えるダメージを取得する
 *
 * @param なし
 *
 * @return ダメージ
 */
int Ofuda::GetDamage() {
	return DAMAGE;
}

/**
 * @brief 使う画像を変える
 *
 * @param[in] imageName ImageManager に登録した画像の名前
 *
 * @return なし
 */
void Ofuda::SetImage(const std::wstring& imageName)
{
	m_imageName = imageName;
}