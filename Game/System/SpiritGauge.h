/**
 * @file   SpiritGauge.h
 *
 * @brief  霊力ゲージ（ダッシュとお札で使う、共通の1本のゲージ）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/17
 */

// 多重インクルードの防止 =================================================
#pragma once




// クラスの定義 ===========================================================
/**
 * @brief 霊力ゲージ
 *
 * ダッシュとお札で、同じ1本のゲージを使う。
 * 何もしなくてもゆっくり回復し、幽霊を祓うと大きく回復する。
 * 値は必ず 0 ～ MAX_VALUE の間におさまる（減らす・増やすはこのクラスの関数だけで行う）。
 */
class SpiritGauge
{
public:
	SpiritGauge();

	void  Initialize();              // 満タンにする
	void  Update(float timeScale);   // 自然に回復する
	bool  Use(float cost);           // 足りれば使う（使えたら true、足りなければ false）
	void  Recover(float amount);     // 回復する（最大はこえない）
	float GetValue();                // 今の霊力
	float GetMax();                  // 最大の霊力

private:
	static constexpr float MAX_VALUE        = 100.0f;   // 最大の霊力
	static constexpr float NATURAL_RECOVERY = 5.0f;     // 自然に回復する量[1秒あたり]

	float m_value;   // 今の霊力
};
