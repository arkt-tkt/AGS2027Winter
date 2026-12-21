#pragma once
#include <DxLib.h>
#include <map>
#include <vector>
#include "Geometry.h"

namespace DxLibUtil
{
	// Geometry → DxLib 変換
	FLOAT2 Vec2ToFLT2(const Vector2& v);
	// DxLib → Geometry 変換
	Vector2 FLT2ToVec2(const FLOAT2& f);

	// Geometry → DxLib 変換
	VECTOR Vec3ToVEC(const Vector3& v);
	// DxLib → Geometry 変換
	Vector3 VECToVec3(const VECTOR& v);

	// Geometry → DxLib 変換 (転置含む)
	MATRIX Mat4x4ToMAT(const Matrix4x4& m);
	// DxLib → Geometry 変換 (転置含む)
	Matrix4x4 MATToMat4x4(const MATRIX& m);

	// GetRotation関数のオーバーロード
	Quaternion GetRotation(const MATRIX& m);

	// 暗黙でないゼロベクトル
	VECTOR VZero();
	// X方向のみの単位ベクトル
	VECTOR VGetIdentX();
	// Y方向のみの単位ベクトル
	VECTOR VGetIdentY();
	// Z方向のみの単位ベクトル
	VECTOR VGetIdentZ();
	// 単位ベクトル
	VECTOR VGetIdent();

	// 弧度からラジアン度に変換
	VECTOR VDegToRad(const VECTOR& In);
	// ラジアン度から弧度に変換
	VECTOR VRadToDeg(const VECTOR& In);

	// 線形補間
	VECTOR VLerp(const VECTOR& In1, const VECTOR& In2, float lerp);
	// 線形補間(ラジアン)
	VECTOR VLerpRad(const VECTOR& In1, const VECTOR& In2, float lerp);

	// VECTOR 型の単項マイナス演算
	VECTOR VMinus(const VECTOR& In);
	// VECTOR 型の単項マイナス演算
	VECTOR VInverse(const VECTOR& In);

	// VECTOR 型の等価演算
	bool VEqual(const VECTOR& In1, const VECTOR& In2);

	// オイラー角からXYZ順の回転行列を取得
	MATRIX MGetRotXYZ(const VECTOR& euler);

	// 親子のオイラー角を合成する
	MATRIX Multiplication(const VECTOR& childEuler, const VECTOR& parentEuler);
	// 親子の回転行列を合成する
	MATRIX Multiplication(const MATRIX& child, const MATRIX& parent);

	// MATRIX 型の等価演算
	bool MEqual(const MATRIX& In1, const MATRIX& In2);

	VECTOR GetScreenPosToWorldPos(const VECTOR& worldPos, int scr_x, int scr_y);

	// 多角形の頂点座標を返す
	std::vector<std::pair<int, int>> GetPolygonalCorners(int x, int y, int max_length,
		const std::vector<float>& length_rate, unsigned int color = 0xffffffu);

	// 色線形補間
	unsigned int LerpColor(const unsigned int& a, const unsigned int& b, float t);

	// map を用いた色線形補完
	// map には少なくとも[0.0]と[1.0]に対応する要素が入っているべきである
	unsigned int LerpColorMap(const std::map<float, unsigned int>& map, float rate);

	// 重み付き色ブレンド
	unsigned int BlendColor(const std::map<unsigned int, float>& color_weight,
		unsigned int base_color = 0u);

	// unsigned int → COLOR_F 変換
	COLOR_F UInt2ColorF(const unsigned int& color_code);

	// 文字列を中央揃えで描画する(やや動作遅め)
	void DrawStringC(int x, int y, const char* string, unsigned int color, int handle_id = -1);
};

using namespace DxLibUtil;
