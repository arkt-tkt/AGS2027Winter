#pragma once
#include <string>
#include "../Common/Geometry.h"

struct Button
{
	std::string label;
	std::string text;
	std::string id;
	Vector2 pos;
	Vector2 size = { 40, 40 };
	Vector2 textPos = { 8, 8 };
	unsigned int fill = 0x000000u;
	unsigned int outline = 0xffffffu;
	int alpha = 0x80;

	bool CheckHit(Vector2 point, Vector2 offset = { 0.0f, 0.0f }) const;
	void Draw(int fontHandle = -1, Vector2 offset = { 0.0f, 0.0f }) const;
};