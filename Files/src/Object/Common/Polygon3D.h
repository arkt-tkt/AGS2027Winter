#pragma once
#include <DxLib.h>
#include "../../Common/Geometry.h"
#include "../../Common/MathUtil.h"

struct Polygon3D
{
	Polygon3D();
	void Draw();

	Position3 pos_;
	Position3 size_ = { 10, 10, 0 };
	Vector3 rot_;
	int handle_ = -1;

private:
	VERTEX3D vertex_[6];

};