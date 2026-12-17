#pragma once
#include <string>
#include "../Common/Geometry.h"

struct Button
{
public:
	enum class DRAW_PATT
	{
		LEFT_UP,
		CENTER,
		MAX
	};

	std::string label;
	std::string text;
	std::string id;
	Vector2 pos;
	Vector2 size = { 40, 40 };
	Vector2 textPos = { 8, 8 };
	unsigned int fill = 0x000000u;
	unsigned int outline = 0xffffffu;
	int alpha = 0x80;
	int font = -1;
	int subFont = -1;

	bool CheckHit(Vector2 point, Vector2 offset = { 0.0f, 0.0f }) const;
	void Draw(Vector2 offset = { 0.0f, 0.0f });

	void ChangeDrawPattern(DRAW_PATT pat);

private:
	using DrawPtr = void (Button::*)(Vector2) const;

	void _DrawLeftUp(Vector2 offset) const;
	void _DrawCenter(Vector2 offset) const;

	DrawPtr draw_ = &Button::_DrawLeftUp;

};