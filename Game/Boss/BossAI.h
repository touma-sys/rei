/**
 * @file   BossAI.h
 *
 * @brief  ボスのAI（ビヘイビアツリーの組み立てと実行）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Common/GameMath.h"
#include "Game/Boss/Core/BTSelector.h"
#include "Game/Boss/Core/BTIsPlayerNear.h"
#include "Game/Boss/Core/BTRandomSkill.h"
#include "Game/Boss/Core/BTSequence.h"
#include "Game/Boss/Core/BTWait.h"

#include "Game/Boss/Actions/BTWarpSign.h"
#include "Game/Boss/Actions/BTWarp.h"
#include "Game/Boss/Actions/BTRush.h"
#include "Game/Boss/Actions/BTSetCharge.h"
#include "Game/Boss/Actions/BTShoot.h"
#include "Game/Boss/Actions/BTSetSummonCircle.h"
#include "Game/Boss/Actions/BTSummon.h"
#include "Actions/BTReactiveSelector.h"
#include <memory>


// クラスの宣言 ===========================================================
class Boss;


// クラスの定義 ===========================================================
/**
 * @brief ボスの「頭」。ビヘイビアツリーを組み立てて毎フレーム実行する（近ければ逃げる、遠ければ休んで技を出す）
 */
class BossAI
{
public:
	BossAI(Boss& boss);
	void Initialize();
	void Update(float elapsedTime);
private:
	Boss& m_boss;
	BTReactiveSelector m_root;

	// 形態ごとのツリーを作る（それぞれ「その形態のときだけ動く」入口が付いている）
	std::unique_ptr<BTNode> MakePhase1Tree();   // 第1形態：様子見
	std::unique_ptr<BTNode> MakePhase2Tree();   // 第2形態：追いつめる
	std::unique_ptr<BTNode> MakePhase3Tree();   // 第3形態：本気
	std::unique_ptr<BTNode> MakeSummon();       // 技：召喚（3つの形態で同じ形）   // 一番上の判断（怯み or 通常の流れ）。毎フレーム上から調べ直す
};