/**
 * @file   BossIntro.h
 *
 * @brief  ボスの登場演出（召喚陣 → 光の柱 → 出現 → 名前）に関するヘッダファイル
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
 * @brief ボスの登場演出（約3秒。この間は戦わない）
 *
 *   0.0〜0.8秒 画面が暗くなり、地面に召喚陣が広がる
 *   0.6〜1.8秒 召喚陣から光の柱が立つ（0.8秒からボスがゆっくり出てくる）
 *   1.6秒      光の輪が広がる（GameScene が画面を揺らす）。HUD が出て、体力バーが伸び始める
 *   1.7〜3.0秒 ボスの名前 →「討伐開始！」
 *   決定ボタン（A／スペース）で飛ばせる
 *
 * 使い方（GameScene の中で）
 *   Start()           …… 場面の始まりに1回
 *   Update()          …… IsPlaying() の間、毎フレーム
 *   RenderBack()      …… ボスより先に描く（暗さ・召喚陣・光の柱・光の輪）
 *   RenderFront()     …… HUD よりあとに描く（名前・「討伐開始！」・スキップの案内）
 *   ConsumeAppearStart() / ConsumeImpact() …… その瞬間に1回だけ true になる合図
 */
class BossIntro
{
public:
	BossIntro();

	void Start();                     // 登場演出を最初から始める
	void Update(float elapsedTime);   // 時間を進める（決定ボタンで飛ばす）
	void RenderBack(Vector2D bossPosition, float groundY);   // ボスの後ろに描くもの
	void RenderFront(const wchar_t* bossName);               // 一番手前に描くもの

	bool IsPlaying() const;       // 登場演出の途中か
	bool IsBossVisible() const;   // ボスを描いていいか（出てくる前は描かない）
	bool IsHudVisible() const;    // HUD を描いていいか（ボスが出るまでは名前を見せない）
	bool ConsumeAppearStart();    // ボスが出てき始めたか（1回受け取ったら消える）
	bool ConsumeImpact();         // 光の輪が広がったか（1回受け取ったら消える）

	static constexpr float APPEAR_TIME = 0.8f;   // ボスが出てくるのにかかる時間[秒]（ワープの出現をゆっくりにする）

private:
	static float Rate(float time, float start, float length);   // start から length 秒かけて 0.0 → 1.0

	static constexpr float TOTAL_TIME   = 3.0f;   // 登場演出の長さ[秒]
	static constexpr float APPEAR_START = 0.8f;   // ボスが出てき始める時間[秒]
	static constexpr float IMPACT_TIME  = 1.6f;   // 光の輪が広がる時間[秒]

	float m_timer;           // 始まってからの時間[秒]
	bool  m_isPlaying;       // 登場演出の途中か
	bool  m_hasAppeared;     // もう「出てき始めた」合図を出したか
	bool  m_hasImpacted;     // もう「光の輪」の合図を出したか
	bool  m_appearPending;   // 「出てき始めた」を、まだ GameScene に知らせていないか
	bool  m_impactPending;   // 「光の輪」を、まだ GameScene に知らせていないか
};
