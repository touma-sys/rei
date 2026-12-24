/**
 * @file   GameMath.h
 *
 * @brief  ゲーム共通の計算（ベクトル・四角形・当たり判定）に関するヘッダファイル
 *
 * @author 制作者名
 *
 * @date   2026/12/01
 */
// 多重インクルードの防止 =================================================
#pragma once
#include<cmath>
#include <DxLib.h>
// ヘッダファイルの読み込み==

// 定数の定義 =============

// 構造体の定義 =======
/**
 * @brief 四角形（当たり判定用）
 */
struct Rect
{
    float x;
    float y;
    float width;
    float height;
};

/**
 * @brief 2次元ベクトル
 */
    struct Vector2D
{
    float x; ///< X成分
    float y; ///< Y成分
};
// インライン関数の定義======
/**
 * @brief [ラジアン] から [度] への単位変換
 *
 * @param[in] radians 角度 [ラジアン]
 *
 * @return 変換後の角度[度]
 */
inline constexpr float ToDegrees(float radians)
{
    return radians * (180.0f / DX_PI_F);
}
/**
 * @brief 四角形どうしが重なっているか調べる
 *
 * @param[in] a 四角形1
 * @param[in] b 四角形2
 *
 * @return true：重なっている / false：重なっていない
 */
inline bool IsOverlap(Rect a, Rect b)
{
    // 重なっていたら true、重なっていなければ false を返す
    if (a.x+a.width<b.x)return false;
    if (a.x >b.x + b.width)return false;
    if (a.y+a.height<b.y)return false;
    if (a.y > b.y + b.height)return false;
    return true;
}
/**
 * @brief [度] から [ラジアン] への単位変換
 *
 * @param[in] degrees 角度[度]
 *
 * @return 変換後の角度[ラジアン]
 */
inline constexpr float ToRadians(float degrees)
{
    return degrees * (DX_PI_F / 180.0f);
}
/**
 * @brief 角度を -π 〜 π の範囲にそろえる
 *
 * @param[in] radians 角度[ラジアン]
 *
 * @return そろえた角度[ラジアン]
 */
inline  float NomalizeAnglePI(float radians)
{
    return std::atan2(std::sin(radians), std::cos(radians));
}

/**
 * @brief 角度を 0 〜 2π の範囲にそろえる
 *
 * @param[in] radians 角度[ラジアン]
 *
 * @return そろえた角度[ラジアン]
 */
inline float NomalizeAngle2PI(float radians) {
    float angle = NomalizeAnglePI(radians);
    if (angle < 0.0f)
    {
        angle += DX_TWO_PI_F;

    }
    return angle;
}