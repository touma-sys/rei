/**
 * @file   Player.cpp
 *
 * @brief  プレイヤー（移動・ジャンプ・重力）に関するソースファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */

// ヘッダファイルの読み込み ===============================================
#include "pch.h"
#include "Player.h"
#include "Game/System/Manager/ImageManager.h"
#include"Game/Stage/Stage.h"



// メンバ関数の定義 =======================================================
/**
 * @brief デフォルトコンストラクタ
 *
 * @param なし
 */
Player::Player()
:m_position{}
,m_velocity{}
, m_facing{1}
, m_isGrounded{false}
, m_hp{ MAX_HP }
, m_invincibleTimer{ 0.0f }
{
	
}



/**
 * @brief 初期化処理
 *
 * @param[in] startPosition 最初の位置
 *
 * @return なし
 */
void Player::Initialize(Vector2D startPosition) {
	m_position= startPosition;
	m_spirit.Initialize();   // 霊力を満タンにする
}



/**
 * @brief 更新処理（移動・ジャンプ・ダッシュ・重力・着地）
 *
 * @param[in] timeScale 前のフレームからの経過時間[秒]
 * @param[in] stage ステージ（地面と足場）
 *
 * @return なし
 */
void Player::Update(float timeScale, Stage& stage){
	float groundY = stage.GetGroundY();          // 地面の高さ（前は引数でもらっていた）
	float prevFootY = m_position.y + 40.0f;
	// 無敵時間を減らす
	if (m_invincibleTimer > 0.0f) {
		m_invincibleTimer -= timeScale;
	}
	// 怯み（ノックバック）中は、キー入力を受け付けない（何も押していないことにする）
	bool isFlinching = m_flinching.IsFlinching();
	m_flinching.Update(timeScale);
	bool canControl = !isFlinching;                       // 怯み中は操作できない
	InputManager& input = InputManager::GetInstance();    // 長いので短い名前で使う
	m_spirit.Update(timeScale);   // 霊力は、何もしなくてもゆっくり回復する
	

	// お札：押した瞬間に、霊力が足りれば投げる（場面が IsOfudaThrown() を見てお札を出す）
	m_isOfudaThrown = false;
	if (canControl && m_canUseOfuda && input.IsPressed(InputManager::ACTION_OFUDA) && m_spirit.Use(OFUDA_COST)) {
		m_isOfudaThrown = true;
		m_throwTimer = THROW_ANIM_TIME;   // しばらくお札投げの絵にする
	}
	if (m_throwTimer > 0.0f) {
		m_throwTimer -= timeScale;
	}

	// 左右のどちらかを押していたら「動いている」
	m_isMoving = canControl &&
		(input.IsDown(InputManager::ACTION_LEFT) || input.IsDown(InputManager::ACTION_RIGHT));
	m_technique.Update(canControl, m_spirit, timeScale);
	// 左右の移動
	if (canControl && input.IsDown(InputManager::ACTION_LEFT)) {
		m_position.x -= MOVE_SPEED * timeScale;
		m_facing = -1;
	}
	if (canControl && input.IsDown(InputManager::ACTION_RIGHT)) {
		m_position.x += MOVE_SPEED * timeScale;
		m_facing = +1;
	}

	// ジャンプ（地面か足場に立っているときだけ）
	if (canControl && input.IsDown(InputManager::ACTION_JUMP) && m_isGrounded) {
		m_velocity.y -= JUMP_POWER;
		m_isGrounded = false;
	}

	// 怯み中：後ろ側（向いている方向と反対）に下がる。最初が一番強く、だんだん弱くなる
	if (isFlinching) {
		m_position.x += m_flinching.GetKnockbackSpeed() * timeScale;
	}
	if (m_technique.IsDashing()) {
		// ダッシュ中：ダッシュの速度で動く（重力なし）
		Vector2D dashVelocity = m_technique.GetDashVelocity();
		m_position.x += dashVelocity.x * timeScale;
		m_position.y += dashVelocity.y * timeScale;
		m_velocity.y = 0.0f;
	}
	else {
		// ふだん：重力で落ちる
		m_velocity.y += GRAVITY * timeScale;
		if (m_velocity.y > MAX_FALL_SPEED) {
			m_velocity.y = MAX_FALL_SPEED;
		}
		m_position.y += m_velocity.y * timeScale;
	}
	m_isGrounded = false;
	if (m_position.y + 40 > groundY) {
		m_position.y = groundY - 40;
		m_isGrounded = true;
		m_velocity.y = 0.0f;
	}

	// 足場（上からだけ乗れる。下からはすり抜ける）
	float footY = m_position.y + 40.0f;   // 動かしたあとの足の高さ
	for (int i = 0; i < stage.GetPlatformCount(); i++) {
		Rect p = stage.GetPlatform(i);

		bool isFalling = m_velocity.y > 0.0f;                                     // ① 落ちている途中
		bool isOnX = m_position.x >= p.x && m_position.x <= p.x + p.width;   // ② 横の位置が足場の上
		bool isCrossing = prevFootY <= p.y && footY >= p.y;                       // ③ このフレームで上の面をまたいだ

		if (isFalling && isOnX && isCrossing) {
			m_position.y = p.y - 40;   // 足を上の面にぴったり合わせる
			m_isGrounded = true;
			m_velocity.y = 0.0f;
		}
	}
	// 画面の外に出ないようにする（移動・ダッシュ・ノックバックを全部すませたあと）
	ClampToScreen();

	// アニメーション
	UpdateAnimationState();
	m_animation.Update(timeScale);
}



/**
 * @brief 描画処理
 *
 * @param なし
 *
 * @return なし
 */
void Player::Render() {
	// 無敵中は点滅させる（0.1秒ごとに表示／非表示）
	if (IsAlive() && m_invincibleTimer > 0.0f && (int)(m_invincibleTimer * 10.0f) % 2 == 0) {   // やられたあとは点滅しない
		return;
	}
	// ===== 画像の描画 =====
	// player.png は横4コマ×縦5段（1段目＝待機、2段目＝走り、3段目＝ダッシュ、4段目＝お札投げ、5段目＝被ダメージ）
	constexpr int   FRAME_W = 464;        // 1コマの幅
	constexpr int   FRAME_H = 460;        // 1コマの高さ
	constexpr float SCALE   = 0.25f;      // 縮小率（464px → 約116px）
	constexpr float FOOT_Y  = 202.0f;     // コマの中心から足元までの距離（元の画像で）

	int frameX = m_animation.GetFrame();   // 何コマ目か（横）
	int frameY = m_animation.GetRow();     // 何段目か（縦）

	// 描く場所（画像の中心）：横は今までの四角の真ん中、縦は足元が地面に付くように
	int drawX = (int)(m_position.x + 25.0f);
	int drawY = (int)(m_position.y + 40.0f - FOOT_Y * SCALE);

	// やられたとき：player_defeat.png（横4コマ×縦4段＝16コマ）の、倒れる進み具合に合ったコマを描く
	// （1コマの大きさと足元の位置は player.png と同じにしてあるので、描く場所はそのままでいい）
	const wchar_t* imageName = L"player";
	if (!IsAlive()) {
		constexpr int DEFEAT_COLUMNS = 4;    // 横のコマ数
		constexpr int DEFEAT_FRAMES  = 16;   // 全部のコマ数
		int frame = (int)(m_fallRate * DEFEAT_FRAMES);   // 0.0〜1.0 → 0〜15 コマ目
		if (frame > DEFEAT_FRAMES - 1) {
			frame = DEFEAT_FRAMES - 1;   // 倒れきったら、最後のコマで止める
		}
		frameX = frame % DEFEAT_COLUMNS;   // 横：あまり
		frameY = frame / DEFEAT_COLUMNS;   // 縦：わり算
		imageName = L"player_defeat";
	}

	// 元の絵は右向きなので、左を向いているときだけ左右反転する
	int isTurn = (m_facing < 0) ? TRUE : FALSE;

	int handle = ImageManager::GetInstance().Get(imageName);
	int bright = (int)(255.0f * m_brightness);   // やられたあと、だんだん暗くなる
	SetDrawBright(bright, bright, bright);
	DrawRectRotaGraph(drawX, drawY,
		frameX * FRAME_W, frameY * FRAME_H, FRAME_W, FRAME_H,
		SCALE, 0.0, handle, TRUE, isTurn);
	SetDrawBright(255, 255, 255);   // 明るさを元に戻す
}



/**
 * @brief 終了処理
 *
 * @param なし
 *
 * @return なし
 */
void Player::Finalize() {

}



/**
 * @brief 位置を取得する
 *
 * @param なし
 *
 * @return 位置
 */
Vector2D Player::GetPosition() {
	return m_position;
}



/**
 * @brief 当たり判定用の四角形を取得する
 *
 * @param なし
 *
 * @return 当たり判定用の四角形
 */
Rect Player::GetRect() {
	return Rect{ m_position.x- RADIUS, m_position.y- RADIUS, RADIUS*2, RADIUS*3 };

}



/**
 * @brief ダッシュ中かを取得する
 *
 * @param なし
 *
 * @return true：ダッシュ中 / false：ダッシュしていない
 */
bool Player::IsDashing() {
	return m_technique.IsDashing();

}



/**
 * @brief 向き（右:1 / 左:-1）を取得する
 *
 * @param なし
 *
 * @return 向き（右:1 / 左:-1）
 */
float Player::GetFacing() {
	return m_facing;
}



/**
 * @brief 何回目のダッシュかを取得する
 *
 * @param なし
 *
 * @return ダッシュの回数
 */
int Player::GetDashCount() {
	return m_technique.GetDashCount();
}



/**
 * @brief ダメージを受ける（無敵中・倒れているときは受けない）
 *
 * @param[in] damage 受けるダメージ
 * @param[in] fromX  ぶつかった相手の中心X（そこから離れる向きに飛ぶ）
 *
 * @return なし
 */
void Player::TakeDamage(int damage, float fromX) {
	if (m_invincibleTimer > 0.0f || m_hp <= 0) {
		return;
	}
	// 霊力が少ないと、霊への耐性が弱くなって、受けるダメージが1増える
	if (IsSpiritLow()) {
		damage += 1;
	}
	m_hp -= damage;
	if (m_hp < 0) {
		m_hp = 0;
	}
	m_invincibleTimer = INVINCIBLE_TIME;   // しばらく無敵

	// 怯み：ぶつかった相手から離れる向きに下がる（後ろから当たったら前へ飛ぶ）
	float pushDir = (m_position.x < fromX) ? -1.0f : 1.0f;   // 相手が右にいたら左へ、左にいたら右へ
	m_flinching.Start(pushDir);
	m_velocity.y = -PlayerFlinching::KNOCKBACK_JUMP;   // 少し浮く
	m_isGrounded = false;
}



/**
 * @brief 怯み中かを取得する（ノックバックで後ろに下がっている間）
 *
 * @param なし
 *
 * @return true：怯み中 / false：怯んでいない
 */
bool Player::IsFlinching() {
	return m_flinching.IsFlinching();
}



/**
 * @brief 生きているかを取得する
 *
 * @param なし
 *
 * @return true：生きている / false：倒れている
 */
bool Player::IsAlive() {
	return m_hp > 0;
}



/**
 * @brief 無敵中かを取得する
 *
 * @param なし
 *
 * @return true：無敵中 / false：無敵ではない
 */
bool Player::IsInvincible() {
	return m_invincibleTimer > 0.0f;
}



/**
 * @brief 今の体力を取得する
 *
 * @param なし
 *
 * @return 今の体力
 */
int Player::GetHP() {
	return m_hp;
}



/**
 * @brief 今の状態を調べて、変わったらアニメーションを再生し直す
 *
 * @param なし
 *
 * @return なし
 */
void Player::UpdateAnimationState() {
	// 今の状態を決める（上ほど優先）
	int state = ANIM_IDLE;
	if (m_hp <= 0 || m_invincibleTimer > INVINCIBLE_TIME - DAMAGE_ANIM_TIME) {
		state = ANIM_DAMAGE;   // ダメージを受けた直後・やられたあと（最後のコマで止まる）
	}
	else if (m_technique.IsDashing()) {
		state = ANIM_DASH;
	}
	else if (m_throwTimer > 0.0f) {
		state = ANIM_THROW;
	}
	else if (m_isMoving) {
		state = ANIM_RUN;
	}

	// 状態が変わったときだけ、最初から再生する
	// （毎フレーム Play() すると、ずっと1コマ目から進まなくなる）
	if (state == m_animState) {
		return;
	}
	m_animState = state;

	switch (state) {
	case ANIM_IDLE:   m_animation.Play(ANIM_IDLE,   4, 0.20f,  true);  break;   // 待機：ゆっくりくり返す
	case ANIM_RUN:    m_animation.Play(ANIM_RUN,    4, 0.10f,  true);  break;   // 走り：くり返す
	case ANIM_DASH:   m_animation.Play(ANIM_DASH,   4, 0.05f,  true);  break;   // ダッシュ：速くくり返す
	case ANIM_THROW:  m_animation.Play(ANIM_THROW,  4, 0.075f, false); break;   // お札投げ：1回だけ
	case ANIM_DAMAGE: m_animation.Play(ANIM_DAMAGE, 4, 0.10f,  false); break;   // 被ダメージ：1回だけ
	}
}



/**
 * @brief 大技を受ける（体力2以上なら1に、体力1なら0にする。無敵中でも受ける）
 *
 * @param なし
 *
 * @return なし
 */
void Player::TakeUltimateDamage() {
	if (m_hp <= 0) {
		return;
	}

	if (m_hp > 1) {
		m_hp = 1;   // ミリで耐える
	}
	else {
		m_hp = 0;   // 体力1ならやられる
	}

	m_invincibleTimer = INVINCIBLE_TIME;              // しばらく無敵
	m_flinching.Start(-m_facing);                     // 大技は相手がいないので、向いている方向の反対（後ろ）に下がる
	m_velocity.y = -PlayerFlinching::KNOCKBACK_JUMP;  // 少し浮く
	m_isGrounded = false;
}



/**
 * @brief 地面に立っているかを取得する
 *
 * @param なし
 *
 * @return true：地面に立っている / false：空中
 */
bool Player::IsGrounded() {
	return m_isGrounded;
}



/**
 * @brief 最大の体力を取得する
 *
 * @param なし
 *
 * @return 最大の体力
 */
int Player::GetMaxHP() {
	return MAX_HP;
}



/**
 * @brief お札を使えるかを決める（チュートリアルで、まだ教えていないときは false にする）
 *
 * @param[in] isEnabled true：使える / false：使えない
 *
 * @return なし
 */
void Player::SetOfudaEnabled(bool isEnabled) {
	m_canUseOfuda = isEnabled;
}



/**
 * @brief このフレームでお札を投げたかを取得する（霊力が足りて、投げられたときだけ true）
 *
 * @param なし
 *
 * @return true：投げた / false：投げていない
 */
bool Player::IsOfudaThrown() {
	return m_isOfudaThrown;
}



/**
 * @brief 敵を祓ったときに呼ぶ（霊力が回復する）
 *
 * @param なし
 *
 * @return なし
 */
void Player::OnPurify() {
	m_spirit.Recover(PURIFY_RECOVERY);
}



/**
 * @brief 今の霊力を取得する
 *
 * @param なし
 *
 * @return 今の霊力
 */
float Player::GetSpirit() {
	return m_spirit.GetValue();
}



/**
 * @brief 最大の霊力を取得する
 *
 * @param なし
 *
 * @return 最大の霊力
 */
float Player::GetMaxSpirit() {
	return m_spirit.GetMax();
}



/**
 * @brief 霊力が少ないかを取得する（少ないと受けるダメージが1増える）
 *
 * @param なし
 *
 * @return true：少ない（LOW_SPIRIT より下） / false：足りている
 */
bool Player::IsSpiritLow() {
	return m_spirit.GetValue() < LOW_SPIRIT;
}



/**
 * @brief 霊力ゲージそのものを取得する（必殺技が霊力を使うため）
 *
 * @param なし
 *
 * @return 霊力ゲージ（参照なので、受け取った側が減らすとプレイヤーの霊力が減る）
 */
SpiritGauge& Player::GetSpiritGauge() {
	return m_spirit;
}



/**
 * @brief やられたあとの更新（操作は受けつけない。吹き飛んだ勢いで下がり、重力で地面に落ちるだけ）
 *
 * @param[in] elapsedTime 前のフレームからの経過時間[秒]（止まる・スローのときは小さい）
 * @param[in] stage       ステージ（地面と足場）
 *
 * @return なし
 */
void Player::UpdateDefeat(float elapsedTime, Stage& stage) {
	float groundY   = stage.GetGroundY();
	float prevFootY = m_position.y + 40.0f;

	// 吹き飛んだ勢いで下がる（だんだん弱くなる）
	m_flinching.Update(elapsedTime);
	if (m_flinching.IsFlinching()) {
		m_position.x += m_flinching.GetKnockbackSpeed() * elapsedTime;
	}

	// 重力で落ちる
	m_velocity.y += GRAVITY * elapsedTime;
	if (m_velocity.y > MAX_FALL_SPEED) {
		m_velocity.y = MAX_FALL_SPEED;
	}
	m_position.y += m_velocity.y * elapsedTime;

	// 地面
	if (m_position.y + 40 > groundY) {
		m_position.y = groundY - 40;
		m_velocity.y = 0.0f;
	}

	// 足場（上からだけ乗れる。Update() と同じ判定）
	float footY = m_position.y + 40.0f;
	for (int i = 0; i < stage.GetPlatformCount(); i++) {
		Rect p = stage.GetPlatform(i);
		bool isFalling  = m_velocity.y > 0.0f;
		bool isOnX      = m_position.x >= p.x && m_position.x <= p.x + p.width;
		bool isCrossing = prevFootY <= p.y && footY >= p.y;
		if (isFalling && isOnX && isCrossing) {
			m_position.y = p.y - 40;
			m_velocity.y = 0.0f;
		}
	}

	// 吹き飛んでも、画面の外には出ない
	ClampToScreen();

	// アニメーション（被ダメージの絵を最後のコマまで進めて止める）
	UpdateAnimationState();
	m_animation.Update(elapsedTime);
}



/**
 * @brief やられたときの見た目を決める（PlayerDefeat から毎フレームもらう）
 *
 * @param[in] fallRate   倒れ具合（0.0＝立っている → 1.0＝倒れきった）
 * @param[in] brightness 絵の明るさ（1.0＝ふつう → 小さいほど暗い）
 *
 * @return なし
 */
void Player::SetDefeatLook(float fallRate, float brightness) {
	m_fallRate   = fallRate;
	m_brightness = brightness;
}



/**
 * @brief 画面の外に出ていたら、画面の中に戻す（左右と上。下は地面があるのでいらない）
 *
 * @param なし
 *
 * @return なし
 */
void Player::ClampToScreen() {
	// 左右：絵の中心（m_position.x + DRAW_OFFSET_X）が、端から SCREEN_MARGIN の内側にあるようにする
	float minX = SCREEN_MARGIN - DRAW_OFFSET_X;
	float maxX = Screen::WIDTH - SCREEN_MARGIN - DRAW_OFFSET_X;
	if (m_position.x < minX) {
		m_position.x = minX;
	}
	if (m_position.x > maxX) {
		m_position.x = maxX;
	}

	// 上：頭が画面の上から出ないようにする。上に向かう勢いも止める（天井にぶつかった感じ）
	if (m_position.y < SCREEN_TOP_Y) {
		m_position.y = SCREEN_TOP_Y;
		if (m_velocity.y < 0.0f) {
			m_velocity.y = 0.0f;
		}
	}
}
