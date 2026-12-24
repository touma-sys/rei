/**
 * @file   Effects.h
 *
 * @brief  画面のエフェクト（画面の揺れ・ヒットの光と火花・祓ったときの光の粒）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// 多重インクルードの防止 =================================================
#pragma once

// ヘッダファイルの読み込み ===============================================
#include "Game/Game/Common/GameMath.h"




// クラスの定義 ===========================================================
/**
 * @brief 画面のエフェクト
 *
 * 使い方（場面の中で）
 *   Initialize() / Finalize() …… 場面の始まりと終わりで1回ずつ
 *   Update()                   …… 毎フレーム（本当の時間を渡す）
 *   BeginWorld() → ゲームの絵を描く → Render() → EndWorld() → HUD を描く
 *     （BeginWorld と EndWorld の間に描いたものだけが揺れる。HUD は揺れない）
 *   Shake() / SpawnHit() / SpawnPurify() …… 出したいときに呼ぶ
 */
class Effects
{
public:
	Effects();

	void Initialize();   // 揺らすための画面を作る
	void Finalize();     // 作った画面を消す
	void Update(float elapsedTime);   // 粒を動かす・揺れを弱めていく
	void Render();                    // 光と粒を描く（加算で光らせる）

	void BeginWorld();   // ここから先は、揺れる画面に描く
	void EndWorld();     // 揺れる画面を、ずらして本当の画面へ写す

	void Shake(float power, float time);                // 画面を揺らす（power：最大のずれ[ピクセル]）
	void SpawnHit(Vector2D position);                   // 当たったところに、白い光と火花を出す
	void SpawnPurify(Vector2D position, int count = 24); // 祓ったところから、光の粒が昇っていく

	static Vector2D CenterOf(Rect rect);   // 四角形の真ん中

private:
	// 粒の種類
	static constexpr int TYPE_FLASH = 0;   // 当たった瞬間の白い光（広がって消える）
	static constexpr int TYPE_SPARK = 1;   // 火花（飛び散って落ちる線）
	static constexpr int TYPE_MOTE  = 2;   // 光の粒（ゆらゆら昇る）

	struct Particle
	{
		bool     isActive;   // 使っているか
		int      type;       // 種類（TYPE_FLASH など）
		Vector2D position;   // 位置
		Vector2D velocity;   // 速度[1秒あたり]
		float    life;       // 残りの時間[秒]
		float    maxLife;    // 最初の時間[秒]（消え方の割合に使う）
		float    size;       // 大きさ
	};

	void Spawn(int type, Vector2D position, Vector2D velocity, float life, float size);   // 空いている粒を1つ使う
	float RandomRange(float minValue, float maxValue);   // minValue 〜 maxValue のランダムな数

	static constexpr int   MAX_PARTICLES = 300;   // 同時に出せる粒の数
	static constexpr int   SHAKE_MARGIN  = 16;    // 揺れても端が見えないように、少し大きく写す[ピクセル]

	Particle m_particles[MAX_PARTICLES];
	float m_shakePower;   // 揺れの強さ（最初）
	float m_shakeTime;    // 揺れる時間（最初）
	float m_shakeTimer;   // 揺れの残り時間
	int   m_screen;       // 揺らすために、いったん描く画面
	float m_time;         // 始まってからの時間（光の粒のゆらゆらに使う）
};
