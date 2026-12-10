#include "Polygon3D.h"
#include "../../Manager/SceneManager.h"

Polygon3D::Polygon3D()
{
	// ２ポリゴン分の頂点の座標と法線以外のデータをセット
	vertex_[0].dif = GetColorU8(255, 255, 255, 255);
	vertex_[0].spc = GetColorU8(0, 0, 0, 0);
	vertex_[0].u = 0.0f;
	vertex_[0].v = 0.0f;
	vertex_[0].su = 0.0f;
	vertex_[0].sv = 0.0f;

	vertex_[1].dif = GetColorU8(255, 255, 255, 255);
	vertex_[1].spc = GetColorU8(0, 0, 0, 0);
	vertex_[1].u = 1.0f;
	vertex_[1].v = 0.0f;
	vertex_[1].su = 0.0f;
	vertex_[1].sv = 0.0f;

	vertex_[2].dif = GetColorU8(255, 255, 255, 255);
	vertex_[2].spc = GetColorU8(0, 0, 0, 0);
	vertex_[2].u = 0.0f;
	vertex_[2].v = 1.0f;
	vertex_[2].su = 0.0f;
	vertex_[2].sv = 0.0f;

	vertex_[3].dif = GetColorU8(255, 255, 255, 255);
	vertex_[3].spc = GetColorU8(0, 0, 0, 0);
	vertex_[3].u = 1.0f;
	vertex_[3].v = 1.0f;
	vertex_[3].su = 0.0f;
	vertex_[3].sv = 0.0f;

	vertex_[4] = vertex_[2];
	vertex_[5] = vertex_[1];
}

void Polygon3D::Draw()
{
	MATRIX TransformMatrix;

	// 回転( x, y, z軸回転の順 )＋座標移動行列の作成
	TransformMatrix = MGetRotX(rot_.x); 
	TransformMatrix = MMult(TransformMatrix, MGetRotZ(rot_.z));
	TransformMatrix = MMult(TransformMatrix, MGetRotY(rot_.y));
	TransformMatrix = MMult(TransformMatrix, MGetTranslate(VGet(pos_.x, pos_.y, pos_.z)));

	// 行列を使ってワールド座標を算出
	vertex_[0].pos = VTransform(VGet(-size_.x / 2, size_.y / 2, 0.0f), TransformMatrix);
	vertex_[1].pos = VTransform(VGet(size_.x / 2, size_.y / 2, 0.0f), TransformMatrix);
	vertex_[2].pos = VTransform(VGet(-size_.x / 2, -size_.y / 2, 0.0f), TransformMatrix);
	vertex_[3].pos = VTransform(VGet(size_.x / 2, -size_.y / 2, 0.0f), TransformMatrix);

	vertex_[4].pos = vertex_[2].pos;
	vertex_[5].pos = vertex_[1].pos;

	// 行列を使って法線を算出
	vertex_[0].norm = VTransformSR(VGet(0.0f, 0.0f, -1.0f), TransformMatrix);
	vertex_[1].norm = vertex_[0].norm;
	vertex_[2].norm = vertex_[0].norm;
	vertex_[3].norm = vertex_[0].norm;
	vertex_[4].norm = vertex_[0].norm;
	vertex_[5].norm = vertex_[0].norm;

	DrawPolygon3D(vertex_, 2, handle_, TRUE);
}
