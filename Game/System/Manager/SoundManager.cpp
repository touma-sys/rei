/**
 * @file   SoundManager.cpp
 *
 * @brief  BGMと効果音の読み込みと管理に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/22
 */

#include "pch.h"
#include "Game/System/Manager/SoundManager.h"


 /**
  * @brief デフォルトコンストラクタ
  *
  * @param なし
  */
SoundManager::SoundManager()
	: m_currentBGM()
	, m_bgmVolume(180)
	, m_seVolume(200)
{
}

/**
 * @brief SoundManager を取得する（ゲーム全体でいつも同じ1つを使う）
 *
 * @param なし
 *
 * @return SoundManager
 */
SoundManager& SoundManager::GetInstance()
{
	static SoundManager instance;   // 最初に呼ばれたときに1回だけ作られる
	return instance;                // いつも同じ1つを返す
}

/**
 * @brief BGMを読み込んで、呼び名で覚える
 *
 * @param[in] name 呼び名（PlayBGM() で使う）
 * @param[in] filePath 音のファイルの場所
 *
 * @return なし
 */
void SoundManager::LoadBGM(const std::wstring& name, const std::wstring& filePath)
{
	// BGMは長いので、少しずつ読みながら流す（メモリを使いすぎない）
	SetCreateSoundDataType(DX_SOUNDDATATYPE_FILE);
	int handle = LoadSoundMem(filePath.c_str());
	SetCreateSoundDataType(DX_SOUNDDATATYPE_MEMNOPRESS);   // 元に戻す

	if (handle != -1)
	{
		ChangeVolumeSoundMem(m_bgmVolume, handle);
	}
	m_bgm[name] = handle;
}

/**
 * @brief 効果音を読み込んで、呼び名で覚える
 *
 * @param[in] name 呼び名（PlaySE() で使う）
 * @param[in] filePath 音のファイルの場所
 *
 * @return なし
 */
void SoundManager::LoadSE(const std::wstring& name, const std::wstring& filePath)
{
	// 効果音は短いので、全部メモリに置いてすぐ鳴らせるようにする
	int handle = LoadSoundMem(filePath.c_str());

	if (handle != -1)
	{
		ChangeVolumeSoundMem(m_seVolume, handle);
	}
	m_se[name] = handle;
}

/**
 * @brief ゲームで使う音を全部読み込む
 *
 * @param なし
 *
 * @return なし
 */
void SoundManager::LoadAll()
{
	// ---- BGM ----（ファイルを置いたら // を外す）
	// LoadBGM(L"title",  L"Resources/Sounds/BGM/title.mp3");    // タイトル
	// LoadBGM(L"battle", L"Resources/Sounds/BGM/battle.mp3");   // ボス戦
	// LoadBGM(L"result", L"Resources/Sounds/BGM/result.mp3");   // リザルト

	// ---- 効果音 ----
	LoadSE(L"se00", L"Resources/Sounds/SE00.ogg");               // 今ある音（中身に合わせて名前を変える）
	// LoadSE(L"decide",  L"Resources/Sounds/SE/decide.wav");    // 決定
	// LoadSE(L"cancel",  L"Resources/Sounds/SE/cancel.wav");    // 戻る
	// LoadSE(L"ofuda",   L"Resources/Sounds/SE/ofuda.wav");     // お札を投げる
	// LoadSE(L"purify",  L"Resources/Sounds/SE/purify.wav");    // 祓う
	// LoadSE(L"dash",    L"Resources/Sounds/SE/dash.wav");      // ダッシュ
	// LoadSE(L"special", L"Resources/Sounds/SE/special.wav");   // 必殺技
	// LoadSE(L"damage",  L"Resources/Sounds/SE/damage.wav");    // プレイヤーがダメージを受ける
	// LoadSE(L"boss_hit",L"Resources/Sounds/SE/boss_hit.wav");  // ボスに当たる
}

/**
 * @brief 名前からハンドルを探す
 *
 * @param[in] sounds 探す入れ物（m_bgm か m_se）
 * @param[in] name 呼び名
 *
 * @return 見つかればハンドル、なければ -1
 */
int SoundManager::FindHandle(const std::unordered_map<std::wstring, int>& sounds, const std::wstring& name) const
{
	auto it = sounds.find(name);
	if (it == sounds.end())
	{
		return -1;
	}
	return it->second;
}

/**
 * @brief 名前でBGMをループで流す。同じ曲が流れていれば何もしない
 *
 * @param[in] name LoadBGM() で付けた呼び名
 *
 * @return なし
 */
void SoundManager::PlayBGM(const std::wstring& name)
{
	// 同じ曲が流れているなら、最初から流しなおさない
	if (m_currentBGM == name)
	{
		return;
	}

	StopBGM();

	int handle = FindHandle(m_bgm, name);
	if (handle == -1)
	{
		return;   // 名前がまちがっているか、読み込みに失敗している
	}

	PlaySoundMem(handle, DX_PLAYTYPE_LOOP, TRUE);
	m_currentBGM = name;
}

/**
 * @brief 流れているBGMを止める
 *
 * @param なし
 *
 * @return なし
 */
void SoundManager::StopBGM()
{
	if (m_currentBGM.empty())
	{
		return;
	}

	int handle = FindHandle(m_bgm, m_currentBGM);
	if (handle != -1)
	{
		StopSoundMem(handle);
	}
	m_currentBGM.clear();
}

/**
 * @brief 名前で効果音を1回鳴らす
 *
 * @param[in] name LoadSE() で付けた呼び名
 *
 * @return なし
 */
void SoundManager::PlaySE(const std::wstring& name)
{
	int handle = FindHandle(m_se, name);
	if (handle == -1)
	{
		return;
	}

	// TRUE = 鳴っている途中でも最初から鳴らしなおす
	PlaySoundMem(handle, DX_PLAYTYPE_BACK, TRUE);
}

/**
 * @brief BGMの音量を変える
 *
 * @param[in] volume 音量（0〜255）
 *
 * @return なし
 */
void SoundManager::SetBGMVolume(int volume)
{
	if (volume < 0)   volume = 0;
	if (volume > 255) volume = 255;
	m_bgmVolume = volume;

	for (auto& pair : m_bgm)
	{
		if (pair.second != -1) ChangeVolumeSoundMem(m_bgmVolume, pair.second);
	}
}

/**
 * @brief 効果音の音量を変える
 *
 * @param[in] volume 音量（0〜255）
 *
 * @return なし
 */
void SoundManager::SetSEVolume(int volume)
{
	if (volume < 0)   volume = 0;
	if (volume > 255) volume = 255;
	m_seVolume = volume;

	for (auto& pair : m_se)
	{
		if (pair.second != -1) ChangeVolumeSoundMem(m_seVolume, pair.second);
	}
}

/**
 * @brief 覚えている音を全部片づける
 *
 * @param なし
 *
 * @return なし
 */
void SoundManager::Clear()
{
	StopBGM();

	// 1. 全部の音を消す
	for (auto& pair : m_bgm)
	{
		if (pair.second != -1) DeleteSoundMem(pair.second);
	}
	for (auto& pair : m_se)
	{
		if (pair.second != -1) DeleteSoundMem(pair.second);
	}

	// 2. 入れ物を空にする
	m_bgm.clear();
	m_se.clear();
}