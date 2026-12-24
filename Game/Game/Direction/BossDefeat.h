/**
 * @file   BossDefeat.h
 *
 * @brief  ボスを倒したときの演出（止まる → スロー → 弾ける → 光の柱 →「祓い完了」）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/23
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Common/GameMath.h"




// クラスの定義 ===========================================================
/**
 * @brief ボスを倒したときの演出（約3.6秒。終わったらリザルトへ）
 *
 *   0.0〜0.3秒 世界が止まる（とどめの一撃の手ごたえ）。画面が少し暗くなる
 *   0.3〜0.6秒 スロー（ボスがゆっくり崩れ始める）
 *   0.6秒      弾ける：画面が白く光り、光の輪が広がる（GameScene が大きく揺らして、光の粒を出す）
 *   0.6〜2.6秒 浄化のアニメに合わせて、光の柱が立ち、光の粒が昇っていく
 *   2.0〜3.6秒 「祓い完了」
 *
 * 使い方（GameScene の中で）
 *   Start()         …… ボスを倒した瞬間に1回
 *   Update()        …… ボスが倒れている間、毎フレーム
 *   GetTimeScale()  …… ボスの更新に渡す時間にかける（止まる・スロー）
 *   RenderBack()    …… ボスより先に描く（画面を少し暗くする）
 *   RenderGlow()    …… ボスのあとに描く（光の輪・光の柱。加算でボスに重ねる）
 *   RenderFront()   …… HUD のあとに描く（白い光・「祓い完了」）
 */
class BossDefeat
{
public:
	BossDefeat();

	void Start();                     // 演出を最初から始める
	void Update(float elapsedTime);   // 時間を進める

	void RenderBack();                                       // ボスの後ろ（画面を少し暗くする）
	void RenderGlow(Vector2D bossPosition, float groundY);   // ボスの上に加算で重ねる（光の輪・光の柱）
	void RenderFront();                                      // 一番手前（白い光・「祓い完了」）

	float GetTimeScale() const;   // ボスの時間の速さ（0.0＝止まる、0.3＝スロー、1.0＝ふつう）
	bool  ConsumeBurst();         // 弾けたか（1回受け取ったら消える）
	bool  IsFinished() const;     // 演出が終わったか（リザルトへ進んでいい）

private:
	static float Rate(float time, float start, float length);   // start から length 秒かけて 0.0 → 1.0

	static constexpr float FREEZE_TIME = 0.3f;   // 止まっている時間[秒]
	static constexpr float BURST_TIME  = 0.6f;   // 弾ける時間[秒]（それまではスロー）
	static constexpr float SLOW_SCALE  = 0.3f;   // スローの速さ
	static constexpr float TEXT_START  = 2.0f;   // 「祓い完了」が出始める時間[秒]
	static constexpr float TOTAL_TIME  = 3.6f;   // 演出の長さ[秒]

	float m_timer;          // 始まってからの時間[秒]
	bool  m_hasBurst;       // もう弾けたか
	bool  m_burstPending;   // 弾けたことを、まだ GameScene に知らせていないか
};
