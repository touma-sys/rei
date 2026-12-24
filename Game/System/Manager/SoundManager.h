/**
 * @file   SoundManager.h
 *
 * @brief  BGMと効果音の読み込みと管理に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/22
 */

#pragma once
#include <unordered_map>
#include <string>

class SoundManager
{
public:
	// ゲームに1つだけの SoundManager を借りる
	static SoundManager& GetInstance();

	// BGMを読み込んで、名前を付けて覚えておく
	void LoadBGM(const std::wstring& name, const std::wstring& filePath);

	// 効果音を読み込んで、名前を付けて覚えておく
	void LoadSE(const std::wstring& name, const std::wstring& filePath);

	// ゲームで使う音を全部読み込む
	void LoadAll();

	// 名前でBGMを流す（同じ曲が流れていれば何もしない）
	void PlayBGM(const std::wstring& name);

	// 流れているBGMを止める
	void StopBGM();

	// 名前で効果音を1回鳴らす
	void PlaySE(const std::wstring& name);

	// 音量を変える（0〜255）
	void SetBGMVolume(int volume);
	void SetSEVolume(int volume);

	// 覚えている音を全部片づける
	void Clear();

private:
	// 外から勝手に作れないようにする
	SoundManager();

	// コピーして2つ目を作れないようにする
	SoundManager(const SoundManager&) = delete;
	SoundManager& operator=(const SoundManager&) = delete;

	// 名前からハンドルを探す（見つからなければ -1）
	int FindHandle(const std::unordered_map<std::wstring, int>& sounds, const std::wstring& name) const;

	std::unordered_map<std::wstring, int> m_bgm;   ///< 名前 → BGMの番号
	std::unordered_map<std::wstring, int> m_se;    ///< 名前 → 効果音の番号
	std::wstring m_currentBGM;                     ///< 今流れているBGMの名前（空なら何も流れていない）
	int m_bgmVolume;                               ///< BGMの音量
	int m_seVolume;                                ///< 効果音の音量
};