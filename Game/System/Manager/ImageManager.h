/**
 * @file   ImageManager.h
 *
 * @brief  画像の読み込みと管理に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/10
 */

#pragma once
#include <unordered_map>
#include <string>

class ImageManager
{
public:
	// 図書室に行く（ゲームに1つだけの ImageManager を借りる）
	static ImageManager& GetInstance();

	// 画像を読み込んで、名前を付けて覚えておく
	void Load(const std::wstring& name, const std::wstring& filePath);

	// 名前から番号（ハンドル）を返す
	int Get(const std::wstring& name);

	// 覚えている画像を全部片づける
	void Clear();
	void LoadAll();
private:
	// 外から勝手に作れないようにする
	ImageManager();

	// コピーして2つ目を作れないようにする
	ImageManager(const ImageManager&) = delete;
	ImageManager& operator=(const ImageManager&) = delete;

	std::unordered_map<std::wstring, int> m_images;   ///< 名前 → 番号
};