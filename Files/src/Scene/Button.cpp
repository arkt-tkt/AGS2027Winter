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

void Button::Draw(Vector2 offset)
{
	if (font == -1) font = GetDefaultFontHandle();
	if (subFont == -1) subFont = font;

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
	auto txtPosY = GetFontSizeToHandle(font);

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
		(label).c_str(), outline, font);

	if (font == subFont)
	{
		DrawRotaStringFToHandle(textPosOffset.x, textPosOffset.y + txtPosY,
			0.8, 0.8, 0.0, 0.0, 0.0,
			outline, subFont, 0u, 0, (text).c_str());
	}
	else
	{
		DrawStringFToHandle(textPosOffset.x, textPosOffset.y + txtPosY,
			(text).c_str(), outline, subFont);
	}
}

void Button::_DrawCenter(Vector2 offset) const
{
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
	int height = GetFontAscentToHandle(font);
	int width = GetDrawStringWidthToHandle((label).c_str(), -1, font);
	height = Round(height * 1.2f);

	if (text.size() == 0)
	{
		DrawStringToHandle(
			Round((pos + offset).x - width / 2.0f),
			Round((pos + offset).y - height * 0.5f),
			(label).c_str(), outline, font);
	}
	else
	{
		DrawStringToHandle(
			Round((pos + offset).x - width / 2.0f),
			Round((pos + offset).y - height * 1.25f),
			(label).c_str(), outline, font);

		width = GetDrawStringWidthToHandle((text).c_str(), -1, subFont);
		DrawStringToHandle(
			Round((pos + offset).x - width / 2.0f),
			Round((pos + offset).y + height * 0.25f),
			(text).c_str(), outline, subFont);
	}
}
