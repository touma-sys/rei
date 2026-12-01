/**
 * @file   Game.h
 *
 * @brief  ゲーム全体に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   日付
 */

// 多重インクルードの防止 =====================================================
#pragma once


// ヘッダファイルの読み込み ===================================================
#include"Game/Player/Player.h"
#include"Game/Stage/Stage.h"
#include"Game/Enemy/Enemy.h"
#include"Game/Player/Attack/Ofuda.h"
#include"Game/Boss/Boss.h"
#include"Game/System/Hitstop.h"
#include"Game/Player/Attack/SpecialAttack.h"
#include"Game/Player/Attack/SpecialOfuda.h"


// クラスの宣言 ===============================================================




// クラスの定義 ===============================================================
/**
 * @brief ゲーム
 */
class Game
{
// クラス定数の宣言 -------------------------------------------------
public:
	// システム関連
	static constexpr const wchar_t* TITLE = L"Sample Game";   ///< ゲームタイトル



// データメンバの宣言 -----------------------------------------------
private:
	// 入力関連
	int m_key;       ///< 現在のキー情報
	int m_oldKey;    ///< 前回のキー情報
	bool m_isHit;

// メンバ関数の宣言 -------------------------------------------------
// コンストラクタ/デストラクタ
public:
	// コンストラクタ
	Game();

	// デストラクタ
	~Game();


// 操作
public:
	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();


// 取得/設定
public:

// 内部実装
private:
	Boss m_boss;
	Ofuda m_ofuda;
    Player m_player;
	Stage m_stage;
	Enemy m_enemy;
	SpecialAttack m_specialsttack;
	//SpecialOfuda m_specialOfuda;
	Hitstop m_hitstop;
};
