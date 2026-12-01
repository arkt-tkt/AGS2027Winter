#include <Windows.h>
#include "../External/nlohmann/json.hpp"
#include "Utility.h"

using json = nlohmann::json;

// Shift-JIS -> UTF-8 変換
std::string Utility::SJIStoUTF8(const std::string& sjis)
{
    if (sjis.empty()) return "";

    // Shift-JIS -> UTF-16
    int wide_len = MultiByteToWideChar(CP_ACP, 0, sjis.c_str(), -1, nullptr, 0);
    std::wstring wide(wide_len, 0);
    MultiByteToWideChar(CP_ACP, 0, sjis.c_str(), -1, &wide[0], wide_len);

    // UTF-16 -> UTF-8
    int utf8_len = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string utf8(utf8_len - 1, 0); // 終端のnull文字を除く
    WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, &utf8[0], utf8_len, nullptr, nullptr);

    return utf8;
}

// UTF-8 -> Shift-JIS 変換
std::string Utility::UTF8toSJIS(const std::string& utf8)
{
    if (utf8.empty()) return "";

    // UTF-8 -> UTF-16
    int wide_len = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    std::wstring wide(wide_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, &wide[0], wide_len);

    // UTF-16 -> Shift-JIS
    int sjis_len = WideCharToMultiByte(CP_ACP, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string sjis(sjis_len - 1, 0); // 終端のnull文字を除く
    WideCharToMultiByte(CP_ACP, 0, wide.c_str(), -1, &sjis[0], sjis_len, nullptr, nullptr);

    return sjis;
}

std::wstring Utility::GetWideStringFromString(const std::string& str)
{
    // MultiByteToWideChar関数はマルチバイト文字列をワイド文字列に変換しますが、2回呼び出す必要がある関数です。
    // 
    // 1回目の呼び出しで、ワイド文字列のサイズを取得します。この時はサイズが分からないため、受け取るための引数にnullptrを指定して、文字列長を得ます。
    // 文字列長が分かったら、ワイド文字列の領域を確保しておきます。
    // 2回目の呼び出しで、実際に文字列を代入します。

    std::wstring wstr;

    int count = MultiByteToWideChar(
        CP_ACP,
        MB_COMPOSITE | MB_ERR_INVALID_CHARS,
        str.c_str(),
        str.length(),
        nullptr, // ここにnullptrを指定すると、文字列長の取得が目的であることを示す
        0
    );

    wstr.resize(count); // 必要な文字列長を確保

    MultiByteToWideChar(
        CP_ACP,
        MB_COMPOSITE | MB_ERR_INVALID_CHARS,
        str.c_str(),
        str.length(),
        wstr.data(), // 代入したい文字列のアドレス
        wstr.size() // 代入したい文字列の領域長
    );

    return wstr;
}

std::string Utility::GetStringFromWideString(const std::wstring& wstr)
{
    // 使い方はGetWideStringFromString関数のコメントを確認して下さい。

    std::string str;

    int count = WideCharToMultiByte(
        CP_ACP,
        0, // MultiByteToWideCharとは異なり、ここには何も入れない
        wstr.c_str(),
        wstr.length(),
        nullptr,
        0,
        nullptr,
        nullptr
    );

    str.resize(count);

    WideCharToMultiByte(
        CP_ACP,
        0,
        wstr.c_str(),
        wstr.length(),
        str.data(),
        str.size(),
        nullptr,
        nullptr
    );

    return str;
}
