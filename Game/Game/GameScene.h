#pragma once
#include "Scene.h"
#include"Game.h"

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
	Ofuda m_ofuda;
	Player m_player;
	Stage m_stage;
	Enemy m_enemy;
	SpecialAttack m_specialsttack;
	//SpecialOfuda m_specialOfuda;
	Hitstop m_hitstop;
	// 入力関連
	int m_key;       ///< 現在のキー情報
	int m_oldKey;    ///< 前回のキー情報
	bool m_isHit;
};