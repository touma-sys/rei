/**
 * @file   GameScene.h
 *
 * @brief  ゲームの場面に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include "Game/Game/Scene/Scene.h"
#include"Game/System/Gameplay/Pause.h"
#include"Game/Player/Player.h"
#include"Game/Stage/Stage.h"
#include"Game/Enemy/Enemy.h"
#include"Game/Player/Attack/OfudaManager.h"
#include"Game/Boss/Boss.h"
#include"Game/System/Effect/Hitstop.h"
#include"Game/System/Effect/SlowMotion.h"
#include "Game/Game/UI/GameHUD.h"
#include "Game/Game/Direction/BossIntro.h"
#include "Game/Game/Direction/BossDefeat.h"
#include "Game/Game/Direction/PlayerDefeat.h"
#include "Game/System/Effect/Effects.h"
#include"Game/Player/Attack/SpecialAttack.h"
#include"Game/Player/Attack/SpecialOfuda.h"
#include <Game/Enemy/Minions.h>

class GameScene : public Scene
{
public:
	GameScene();
	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() override;
	void Finalize() override;

private:
	// 内部実装
private:
	Boss m_boss;
	OfudaManager m_OfudaManager;
	Player m_player;
	Stage m_stage;
	Enemy m_enemy;
	SpecialAttack m_specialsttack;
	Hitstop m_hitstop;
	Effects m_effects;          ///< 画面の揺れ・ヒットの光と火花・祓ったときの光の粒
	BossIntro m_intro;          ///< ボスの登場演出（この間は戦わない）
	BossDefeat m_defeat;        ///< ボスを倒したときの演出（終わったらリザルトへ）
	PlayerDefeat m_playerDefeat;   ///< プレイヤーがやられたときの演出（終わったらリザルトへ）
	bool    m_wasBossChanging = false;   ///< 前のフレームでボスの形態が切りかわっている途中だったか
	SlowMotion m_slowMotion;   ///< 必殺技がボスに当たったときのスロー
	static constexpr float SLOW_TIME  = 0.6f;   ///< スローの時間[秒]
	static constexpr float SLOW_SCALE = 0.3f;   ///< スロー中の時間の速さ

	bool FindSpecialTarget(Vector2D from, Vector2D& target);   // 必殺技のお札が追いかける、一番近い敵を探す
	Pause m_pause;
	// 入力関連
	bool m_isHit;
	float m_endTimer;   ///< 終わってからの時間

	// HUD と結果
	GameHUD m_hud;            ///< 体力・ボスの体力バー・必殺技・タイムの表示
	float   m_playTime;       ///< ボス戦が始まってからの時間[秒]（リザルトのタイム）
	int     m_specialCount;   ///< 必殺技を使った回数（リザルトのランク）
	bool    m_wasProtecting;  ///< 前のフレームで必殺技の演出中だったか（使った瞬間を見つける）
	int     m_damageBefore;   ///< 再挑戦する前までに受けたダメージ（リザルトで足す）
	int     m_continueCount;  ///< 再挑戦した回数
};