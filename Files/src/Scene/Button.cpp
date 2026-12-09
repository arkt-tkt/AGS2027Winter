#include <DxLib.h>
#include "Button.h"

bool Button::CheckHit(Vector2 point, Vector2 offset) const
{
	Vector2 posOffset = pos + offset;

	return (
		point.x >= posOffset.x - size.x * 0.5f &&
		point.x <= posOffset.x + size.x * 0.5f &&
		point.y >= posOffset.y - size.y * 0.5f &&
		point.y <= posOffset.y + size.y * 0.5f);
}

void Button::Draw(int fontHandle, Vector2 offset) const
{
	if (fontHandle == -1) fontHandle = GetDefaultFontHandle();

	Vector2 posOffsetMinus = pos + offset - size * 0.5f;

	if (!(fill & 0xff000000))
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBoxAA(
			posOffsetMinus.x,
			posOffsetMinus.y,
			posOffsetMinus.x + size.x,
			posOffsetMinus.y + size.y,
			fill, TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0x0);
	}

	if (!(outline & 0xff000000))
	{
		DrawBoxAA(
			posOffsetMinus.x,
			posOffsetMinus.y,
			posOffsetMinus.x + size.x,
			posOffsetMinus.y + size.y,
			outline, FALSE);
	}

	Vector2 textPosOffset = posOffsetMinus + textPos;

	DrawStringFToHandle(textPosOffset.x, textPosOffset.y,
		(label).c_str(), outline, fontHandle);

	DrawStringFToHandle(textPosOffset.x, textPosOffset.y + textPos.y,
		("\n" + text).c_str(), outline, fontHandle);
}