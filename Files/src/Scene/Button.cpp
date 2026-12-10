#include <DxLib.h>
#include "../Common/MathUtil.h"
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

void Button::Draw(Vector2 offset) const
{
	(this->*draw_)(offset);
}

void Button::ChangeDrawPattern(DRAW_PATT pat)
{
	switch (pat)
	{
	case DRAW_PATT::LEFT_UP:
		draw_ = &Button::_DrawLeftUp;
		break;
	case DRAW_PATT::CENTER:
		draw_ = &Button::_DrawCenter;
		break;
	}
}

void Button::_DrawLeftUp(Vector2 offset) const
{
	auto tmpFont = font;
	if (tmpFont == -1) tmpFont = GetDefaultFontHandle();

	Vector2 posOffsetMinus = pos + offset - size * 0.5f;

	if (alpha > 0u)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBoxAA(
			posOffsetMinus.x,
			posOffsetMinus.y,
			posOffsetMinus.x + size.x,
			posOffsetMinus.y + size.y,
			fill, TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0x0);

		DrawBoxAA(
			posOffsetMinus.x,
			posOffsetMinus.y,
			posOffsetMinus.x + size.x,
			posOffsetMinus.y + size.y,
			outline, FALSE);
	}

	Vector2 textPosOffset = posOffsetMinus + textPos;

	DrawStringFToHandle(textPosOffset.x, textPosOffset.y,
		(label).c_str(), outline, tmpFont);

	DrawStringFToHandle(textPosOffset.x, textPosOffset.y + textPos.y,
		("\n" + text).c_str(), outline, tmpFont);
}

void Button::_DrawCenter(Vector2 offset) const
{
	auto tmpFont = font;
	if (tmpFont == -1) tmpFont = GetDefaultFontHandle();

	Vector2 posOffsetMinus = pos + offset - size * 0.5f;

	if (alpha > 0u)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBoxAA(
			posOffsetMinus.x,
			posOffsetMinus.y,
			posOffsetMinus.x + size.x,
			posOffsetMinus.y + size.y,
			fill, TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0x0);

		DrawBoxAA(
			posOffsetMinus.x,
			posOffsetMinus.y,
			posOffsetMinus.x + size.x,
			posOffsetMinus.y + size.y,
			outline, FALSE);
	}

	using namespace MathUtil;
	int height = GetFontAscentToHandle(tmpFont);
	int width = GetDrawStringWidthToHandle((label).c_str(), -1, tmpFont);
	height = Round(height * 1.2f);

	if (text.size() == 0)
	{
		DrawStringToHandle(
			Round((pos + offset).x - width / 2.0f),
			Round((pos + offset).y - height * 0.5f),
			(label).c_str(), outline, tmpFont);
	}
	else
	{
		DrawStringToHandle(
			Round((pos + offset).x - width / 2.0f),
			Round((pos + offset).y - height * 1.25f),
			(label).c_str(), outline, tmpFont);

		width = GetDrawStringWidthToHandle((text).c_str(), -1, tmpFont);
		DrawStringToHandle(
			Round((pos + offset).x - width / 2.0f),
			Round((pos + offset).y + height * 0.25f),
			(text).c_str(), outline, tmpFont);
	}
}
