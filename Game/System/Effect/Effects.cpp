/**
 * @file   Effects.cpp
 *
 * @brief  画面のエフェクト（画面の揺れ・ヒットの光と火花・祓ったときの光の粒）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/18
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Game/System/Effect/Effects.h"
#include "Game/Game/Common/Screen.h"
#include <cmath>




// メンバ関数の定義 =======================================================
/**
 * @brief コンストラクタ（粒は全部使っていない状態）
 *
 * @param なし
 */
Effects::Effects()
	: m_particles{}
	, m_shakePower{ 0.0f }
	, m_shakeTime{ 0.0f }
	, m_shakeTimer{ 0.0f }
	, m_screen{ -1 }
	, m_time{ 0.0f }
{
}



/**
 * @brief 初期化処理（揺らすための画面を作る）
 *
 * @param なし
 *
 * @return なし
 */
void Effects::Initialize() {
	if (m_screen == -1) {
		m_screen = MakeScreen(Screen::WIDTH, Screen::HEIGHT, FALSE);
	}
	for (Particle& particle : m_particles) {
		particle.isActive = false;
	}
	m_shakeTimer = 0.0f;
}



/**
 * @brief 終了処理（作った画面を消す）
 *
 * @param なし
 *
 * @return なし
 */
void Effects::Finalize() {
	if (m_screen != -1) {
		DeleteGraph(m_screen);
		m_screen = -1;
	}
}



/**
 * @brief 更新処理（粒を動かす・揺れを弱めていく）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]（ヒットストップ中も光は動かしたいので、本当の時間）
 *
 * @return なし
 */
void Effects::Update(float elapsedTime) {
	m_time += elapsedTime;
	if (m_shakeTimer > 0.0f) {
		m_shakeTimer -= elapsedTime;
	}

	for (Particle& p : m_particles) {
		if (!p.isActive) {
			continue;
		}
		p.life -= elapsedTime;
		if (p.life <= 0.0f) {
			p.isActive = false;
			continue;
		}
		if (p.type == TYPE_SPARK) {
			// 火花：空気でだんだん遅くなって、少し落ちる
			p.velocity.x -= p.velocity.x * 5.0f * elapsedTime;
			p.velocity.y -= p.velocity.y * 5.0f * elapsedTime;
			p.velocity.y += 500.0f * elapsedTime;
		}
		p.position.x += p.velocity.x * elapsedTime;
		p.position.y += p.velocity.y * elapsedTime;
	}
}



/**
 * @brief 描画処理（光と粒を、加算で光らせて描く）
 *
 * @param なし
 *
 * @return なし
 */
void Effects::Render() {
	for (int i = 0; i < MAX_PARTICLES; i++) {
		const Particle& p = m_particles[i];
		if (!p.isActive) {
			continue;
		}
		float rate = 1.0f - p.life / p.maxLife;   // 0.0（出た瞬間）→ 1.0（消える）

		if (p.type == TYPE_FLASH) {
			// 白い光：広がりながら消える
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * (1.0f - rate)));
			DrawCircleAA(p.position.x, p.position.y, p.size * (0.4f + rate), 32, GetColor(255, 250, 230), TRUE);
		}
		else if (p.type == TYPE_SPARK) {
			// 火花：進む向きに伸びた線
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(255.0f * (1.0f - rate)));
			float tailX = p.position.x - p.velocity.x * 0.03f;
			float tailY = p.position.y - p.velocity.y * 0.03f;
			DrawLineAA(tailX, tailY, p.position.x, p.position.y, GetColor(255, 220, 150), p.size);
		}
		else {
			// 光の粒：ふわっと出て、ゆらゆら昇って、すっと消える
			float alpha = (rate < 0.2f) ? rate / 0.2f : (1.0f - rate) / 0.8f;
			float sway = std::sin(m_time * 3.0f + i) * 6.0f;   // 粒ごとにちがうゆれ方
			SetDrawBlendMode(DX_BLENDMODE_ADD, (int)(220.0f * alpha));
			DrawCircleAA(p.position.x + sway, p.position.y, p.size * 2.5f, 16, GetColor(120, 170, 255), TRUE);   // まわりのぼんやりした光
			DrawCircleAA(p.position.x + sway, p.position.y, p.size, 12, GetColor(255, 250, 235), TRUE);         // 芯
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}



/**
 * @brief ここから先は、揺れる画面に描く（EndWorld() までに描いたものが揺れる）
 *
 * @param なし
 *
 * @return なし
 */
void Effects::BeginWorld() {
	SetDrawScreen(m_screen);
	ClearDrawScreen();
}



/**
 * @brief 揺れる画面を、ずらして本当の画面（裏画面）へ写す
 *
 * @param なし
 *
 * @return なし
 */
void Effects::EndWorld() {
	SetDrawScreen(DX_SCREEN_BACK);

	if (m_shakeTimer <= 0.0f) {
		DrawGraph(0, 0, m_screen, FALSE);   // 揺れていない：そのまま写す
		return;
	}

	// 揺れている：残り時間に合わせて弱くしながら、ランダムにずらす
	float power = m_shakePower * (m_shakeTimer / m_shakeTime);
	int offsetX = (int)RandomRange(-power, power);
	int offsetY = (int)RandomRange(-power, power);
	// ずらしても画面の端が黒く見えないように、まわりを SHAKE_MARGIN だけ大きく写す
	DrawExtendGraph(
		offsetX - SHAKE_MARGIN, offsetY - SHAKE_MARGIN,
		Screen::WIDTH + offsetX + SHAKE_MARGIN, Screen::HEIGHT + offsetY + SHAKE_MARGIN,
		m_screen, FALSE);
}



/**
 * @brief 画面を揺らす（今の揺れより強いときだけ、上書きする）
 *
 * @param[in] power 最大のずれ[ピクセル]
 * @param[in] time  揺れる時間[秒]
 *
 * @return なし
 */
void Effects::Shake(float power, float time) {
	float nowPower = (m_shakeTimer > 0.0f) ? m_shakePower * (m_shakeTimer / m_shakeTime) : 0.0f;
	if (power < nowPower) {
		return;   // 今の揺れのほうが強い（小さい揺れで、大きい揺れを消さないように）
	}
	m_shakePower = power;
	m_shakeTime  = time;
	m_shakeTimer = time;
}



/**
 * @brief 当たったところに、白い光と火花を出す
 *
 * @param[in] position 当たった位置
 *
 * @return なし
 */
void Effects::SpawnHit(Vector2D position) {
	Spawn(TYPE_FLASH, position, Vector2D{ 0.0f, 0.0f }, 0.15f, 40.0f);
	for (int i = 0; i < 10; i++) {
		float angle = RandomRange(0.0f, DX_TWO_PI_F);   // 全方向
		float speed = RandomRange(300.0f, 650.0f);
		Vector2D velocity{ std::cos(angle) * speed, std::sin(angle) * speed };
		Spawn(TYPE_SPARK, position, velocity, RandomRange(0.2f, 0.35f), 2.0f);
	}
}



/**
 * @brief 祓ったところから、光の粒が昇っていく
 *
 * @param[in] position 祓った位置
 * @param[in] count    粒の数
 *
 * @return なし
 */
void Effects::SpawnPurify(Vector2D position, int count) {
	for (int i = 0; i < count; i++) {
		Vector2D start{ position.x + RandomRange(-30.0f, 30.0f), position.y + RandomRange(-30.0f, 30.0f) };
		Vector2D velocity{ RandomRange(-30.0f, 30.0f), RandomRange(-160.0f, -60.0f) };   // 上へ
		Spawn(TYPE_MOTE, start, velocity, RandomRange(0.8f, 1.4f), RandomRange(2.0f, 3.5f));
	}
}



/**
 * @brief 四角形の真ん中を取得する
 *
 * @param[in] rect 四角形
 *
 * @return 真ん中の位置
 */
Vector2D Effects::CenterOf(Rect rect) {
	return Vector2D{ rect.x + rect.width / 2.0f, rect.y + rect.height / 2.0f };
}



/**
 * @brief 空いている粒を1つ使う（全部使っていたら、出さない）
 *
 * @param[in] type     種類
 * @param[in] position 位置
 * @param[in] velocity 速度[1秒あたり]
 * @param[in] life     出ている時間[秒]
 * @param[in] size     大きさ
 *
 * @return なし
 */
void Effects::Spawn(int type, Vector2D position, Vector2D velocity, float life, float size) {
	for (Particle& p : m_particles) {
		if (p.isActive) {
			continue;
		}
		p.isActive = true;
		p.type     = type;
		p.position = position;
		p.velocity = velocity;
		p.life     = life;
		p.maxLife  = life;
		p.size     = size;
		return;
	}
}



/**
 * @brief minValue 〜 maxValue のランダムな数を取得する
 *
 * @param[in] minValue いちばん小さい値
 * @param[in] maxValue いちばん大きい値
 *
 * @return ランダムな数
 */
float Effects::RandomRange(float minValue, float maxValue) {
	return minValue + (maxValue - minValue) * (GetRand(1000) / 1000.0f);
}
