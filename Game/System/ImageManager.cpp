/**
 * @file   ImageManager.cpp
 *
 * @brief  画像の読み込みと管理に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#include "pch.h"
#include "ImageManager.h"


/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
ImageManager::ImageManager() {

}

/**
 * @brief 画像を読み込んで、呼び名で覚える
 *
 * @param[in] name 呼び名（Get() で使う）
 * @param[in] filePath 画像ファイルの場所
 *
 * @return なし
 */
void ImageManager::Load(const std::wstring& name, const std::wstring& filePath) {
	int handle = LoadGraph(filePath.c_str());   // 画像を読み込む
	m_images[name] = handle;        // 名前で覚える
}

/**
 * @brief 呼び名から、画像の番号（ハンドル）を取得する
 *
 * @param[in] name Load() で付けた呼び名
 *
 * @return 画像のハンドル
 */
int ImageManager::Get(const std::wstring& name) {
	return m_images[name];
}

/**
 * @brief 覚えている画像を全部片づける
 *
 * @param なし
 *
 * @return なし
 */
void ImageManager::Clear()
{
	// 1. 全部の画像を消す
	for (auto& pair : m_images) {
		DeleteGraph(pair.second);
	}

	// 2. 入れ物を空にする
	m_images.clear();
}

/**
 * @brief ImageManager を取得する（ゲーム全体でいつも同じ1つを使う）
 *
 * @param なし
 *
 * @return ImageManager
 */
ImageManager& ImageManager::GetInstance()
{
	static ImageManager instance;   // 最初に呼ばれたときに1回だけ作られる
	return instance;                // いつも同じ1つを返す
}

/**
 * @brief ゲームで使う画像を全部読み込む
 *
 * @param なし
 *
 * @return なし
 */
void ImageManager::LoadAll()
{
	Load(L"bg", L"Resources/Textures/gb.jpeg");   //void ImageManager::LoadAll()
	{
		Load(L"bg", L"Resources/Textures/gb.jpeg");   // 背景
		Load(L"player", L"Resources/Textures/player.png");// プレイヤー（4x5）
		Load(L"player", L"Resources/Textures/player.png");           // プレイヤー（4x5）
		Load(L"player2", L"Resources/Textures/player_waza.jpeg");
		Load(L"boss", L"Resources/Textures/boss_8x4.png");         // ボスの攻撃（8x4・中割り入り）
		Load(L"boss2", L"Resources/Textures/boss2_8x3.png");       // ボスの状態（8x3・中割り入り）
		Load(L"boss_purify", L"Resources/Textures/boss_purify_16x1.png");   // ボスの浄化（16x1・最後に倒されたとき）
		Load(L"chara", L"Resources/Textures/chara.png");            // ガイコツ（4x3）
		Load(L"chara2", L"Resources/Textures/chara2.png");           // ゾンビ（4x3）
		Load(L"effect", L"Resources/Textures/effect.png");           // ボスの弾（4x1）
		Load(L"ofuda", L"Resources/Textures/ofuda.png");            // お札
		Load(L"ofuda_spe", L"Resources/Textures/ofuda_spe.png");        // 必殺技のお札
		Load(L"player_waza", L"Resources/Textures/player_waza.png");    // 必殺技のカットイン（背景は透明）
		Load(L"summon", L"Resources/Textures/summon.png");           // 召喚の魔法陣
		Load(L"ground", L"Resources/Textures/ground_100x50.png");    // 地面ブロック（100x50）
		Load(L"platform", L"Resources/Textures/platform.png");   // 足場（560x77・上の面が y=0）
		Load(L"danger_vignette", L"Resources/Textures/danger_vignette.png");   // ピンチのときの赤い画面端（1280x720・真ん中は透明）
		Load(L"title_logo", L"Resources/Textures/taitoru.jpeg");
	}
}
