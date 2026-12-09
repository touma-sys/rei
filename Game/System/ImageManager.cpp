#include "pch.h"
#include "ImageManager.h"
ImageManager::ImageManager() {

}
void ImageManager::Load(const std::wstring& name, const std::wstring& filePath) {
	int handle = LoadGraph(filePath.c_str());   // 画像を読み込む
	m_images[name] = handle;        // 名前で覚える
}

// 名前から番号（ハンドル）を返す
int ImageManager::Get(const std::wstring& name) {
	return m_images[name];
}

// 覚えている画像を全部片づける
void ImageManager::Clear()
{
	// 1. 全部の画像を消す
	for (auto& pair : m_images) {
		DeleteGraph(pair.second);
	}

	// 2. 入れ物を空にする
	m_images.clear();
}
ImageManager& ImageManager::GetInstance()
{
	static ImageManager instance;   // 最初に呼ばれたときに1回だけ作られる
	return instance;                // いつも同じ1つを返す
}
// ゲームで使う画像を全部読み込む
void ImageManager::LoadAll()
{
	Load(L"bg", L"Resources/Textures/bg_shrine_town.png");   //void ImageManager::LoadAll()
	{
		Load(L"bg", L"Resources/Textures/bg_shrine_town.png");   // 背景
		Load(L"player", L"Resources/Textures/player.png");           // プレイヤー（4x5）
		Load(L"boss", L"Resources/Textures/boss.png");             // ボスの攻撃（4x4）
		Load(L"boss2", L"Resources/Textures/boss2.png");            // ボスの状態（4x3）
		Load(L"chara", L"Resources/Textures/chara.png");            // ガイコツ（4x3）
		Load(L"chara2", L"Resources/Textures/chara2.png");           // ゾンビ（4x3）
		Load(L"effect", L"Resources/Textures/effect.png");           // ボスの弾（4x1）
		Load(L"ofuda", L"Resources/Textures/ofuda.png");            // お札
		Load(L"ofuda_spe", L"Resources/Textures/ofuda_spe.png");        // 必殺技のお札
		Load(L"summon", L"Resources/Textures/summon.png");           // 召喚の魔法陣
		Load(L"ground", L"Resources/Textures/ground_100x50.png");    // 地面ブロック（100x50）
	}
}
