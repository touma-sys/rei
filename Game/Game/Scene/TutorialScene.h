/**
 * @file   TutorialScene.h
 *
 * @brief  チュートリアルの場面に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/13
 */

// 多重インクルードの防止 =================================================
#pragma once




// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Scene/Scene.h"
#include "Game/Game/UI/TutorialGuide.h"
#include "Game/Stage/Stage.h"
#include "Game/Player/Player.h"
#include "Game/Player/Attack/OfudaManager.h"
#include "Game/Player/Attack/SpecialAttack.h"
#include "Game/Enemy/TutorialGhost.h"
#include "Game/Enemy/Minion.h"
#include "Game/System/Effect/Hitstop.h"
#include "Game/System/Gameplay/Pause.h"
#include "Game/Game/UI/GameHUD.h"
#include "Game/Game/UI/ControlGuide.h"
#include "Game/System/Effect/Effects.h"




// クラスの定義 ===========================================================
/**
 * @brief チュートリアルの場面
 *
 * 1つずつ「説明 → 練習」をして、最後に雑魚と実戦する。全部終わったらタイトルへ戻る。
 * ステップの順番・説明文・目標の数は TutorialGuide、
 * 「何をしたら進むか」を数えるのはこのクラスの UpdateProgress()。
 */
class TutorialScene : public Scene
{
public:
	TutorialScene();

	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() override;
	void Finalize() override;

private:
	void StartStep(int step);                                    // ステップの始まり（敵を出す・数を覚える）
	void UpdateProgress(int step, float timeScale, bool isJumped);  // 何をしたかを数えて、TutorialGuide に知らせる
	void CheckHits(int step);                                    // ダッシュ・お札・必殺技の当たり判定
	bool FindNearestTarget(Vector2D from, Vector2D& target);     // 一番近い敵を探す（お札・必殺技が追いかける）
	int  CountDeadGhosts();                                      // 祓った幽霊の数
	int  CountDeadMinions();                                     // 倒した雑魚の数

	static constexpr int   GHOST_COUNT   = 3;      // 練習用の幽霊の数
	static constexpr int   MINION_COUNT  = 3;      // 実戦の雑魚の数
	static constexpr float END_WAIT_TIME = 2.0f;   // クリアを出してからタイトルへ戻るまで[秒]

	Stage         m_stage;
	Player        m_player;
	OfudaManager  m_ofudaManager;
	SpecialAttack m_special;
	Hitstop       m_hitstop;
	Pause         m_pause;
	GameHUD       m_hud;               // 霊力ゲージを描く
	ControlGuide  m_controlGuide;      // 画面の一番下の操作説明
	Effects       m_effects;           // ヒットの光と火花・祓ったときの光の粒
	TutorialGuide m_guide;
	TutorialGhost m_ghosts[GHOST_COUNT];     // 練習用の幽霊（動かない）
	Minion        m_minions[MINION_COUNT];   // 実戦の雑魚（追いかけてくる）

	int   m_dashCountAtStart;  // ダッシュのステップが始まったときのダッシュ回数
	bool  m_wasProtecting;     // 前のフレームで必殺技の演出中だったか（使った瞬間を見つける）
	float m_endTimer;          // 全部終わってからの時間[秒]
};
