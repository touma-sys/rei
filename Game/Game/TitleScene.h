/**
 * @file   TitleScene.h
 *
 * @brief  タイトルの場面に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include "Scene.h"
#include"Screen.h"
class TitleScene : public Scene
{
public:
	TitleScene();

	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() override;
	void Finalize() override;

private:
		int m_key;
	    int m_oldKey;
};