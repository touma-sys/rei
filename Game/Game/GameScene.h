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
#include "Scene.h"
#include"Game/System/Pause.h"
#include"Game/Player/Player.h"
#include"Game/Stage/Stage.h"
#include"Game/Enemy/Enemy.h"
#include"Game/Player/Attack/OfudaManager.h"
#include"Game/Boss/Boss.h"
#include"Game/System/Hitstop.h"
#include"Game/System/SlowMotion.h"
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
	// ← Game.h の private の変数をここに持ってくる
	// 内部実装
private:
	Boss m_boss;
	OfudaManager m_OfudaManager;
	Player m_player;
	Stage m_stage;
	Enemy m_enemy;
	SpecialAttack m_specialsttack;
	//SpecialOfuda m_specialOfuda;
	Hitstop m_hitstop;
	SlowMotion m_slowMotion;   ///< 必殺技がボスに当たったときのスロー
	static constexpr float SLOW_TIME  = 0.6f;   ///< スローの時間[秒]
	static constexpr float SLOW_SCALE = 0.3f;   ///< スロー中の時間の速さ

	bool FindSpecialTarget(Vector2D from, Vector2D& target);   // 必殺技のお札が追いかける、一番近い敵を探す
	Pause m_pause;
	// 入力関連
	int m_key;       ///< 現在のキー情報
	int m_oldKey;    ///< 前回のキー情報
	bool m_isHit;
	float m_endTimer;   ///< 終わってからの時間
};