#pragma once
#include <string>

// 個人的汎用関数用namespace
namespace Utility
{
	// Shift-JIS -> UTF-8 変換
	std::string SJIStoUTF8(const std::string& sjis);
	// UTF-8 -> Shift-JIS 変換
	std::string UTF8toSJIS(const std::string& utf8);

	// basic -> wide 変換
	std::wstring GetWideStringFromString(const std::string& str);
	// wide -> basic 変換
	std::string GetStringFromWideString(const std::wstring& wstr);
}