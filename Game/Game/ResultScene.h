/**
 * @file   ResultScene.h
 *
 * @brief  結果（ゲームクリア・ゲームオーバー）の場面に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include "Scene.h"
#include"Screen.h"

class ResultScreen : public Scene
{
public:
	ResultScreen(bool isClear);   // true：クリア / false：ゲームオーバー
	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() override;
	void Finalize() override;
private:
	bool m_isClear;   // クリアしたか
	int m_key;
	int m_oldKey;
};