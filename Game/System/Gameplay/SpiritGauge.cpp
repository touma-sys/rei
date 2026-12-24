/**
 * @file   SpiritGauge.cpp
 *
 * @brief  霊力ゲージ（ダッシュとお札で使う、共通の1本のゲージ）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/17
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/System/Gameplay/SpiritGauge.h"




// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ（満タンから始める）
 *
 * @param なし
 */
SpiritGauge::SpiritGauge()
	: m_value{ MAX_VALUE }
{
}



/**
 * @brief 初期化処理（満タンにする）
 *
 * @param なし
 *
 * @return なし
 */
void SpiritGauge::Initialize() {
	m_value = MAX_VALUE;
}



/**
 * @brief 更新処理（何もしなくても、ゆっくり回復する）
 *
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 *
 * @return なし
 */
void SpiritGauge::Update(float timeScale) {
	// 1秒で NATURAL_RECOVERY だけ増える（最大をこえないように Recover を使う）
	Recover(NATURAL_RECOVERY * timeScale);
}



/**
 * @brief 霊力を使う（足りるときだけ減らす）
 *
 * @param[in] cost 使う霊力の量
 *
 * @return true：使えた（減らした） / false：足りないので使えなかった（減らしていない）
 */
bool SpiritGauge::Use(float cost) {
	if (m_value < cost) {
		return false;   // 足りない：減らさずに「使えなかった」と返す
	}
	m_value -= cost;
	return true;
}



/**
 * @brief 霊力を回復する（最大はこえない）
 *
 * @param[in] amount 回復する量
 *
 * @return なし
 */
void SpiritGauge::Recover(float amount) {
	m_value += amount;
	if (m_value > MAX_VALUE) {
		m_value = MAX_VALUE;
	}
}



/**
 * @brief 今の霊力を取得する
 *
 * @param なし
 *
 * @return 今の霊力
 */
float SpiritGauge::GetValue() {
	return m_value;
}



/**
 * @brief 最大の霊力を取得する
 *
 * @param なし
 *
 * @return 最大の霊力
 */
float SpiritGauge::GetMax() {
	return MAX_VALUE;
}
