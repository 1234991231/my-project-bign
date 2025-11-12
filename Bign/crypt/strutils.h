#ifndef STRUTILS_H
#define STRUTILS_H

#include "types.h"
#include <cstring>

std::wstring utf8_to_wstring(const std::string& str);
std::string wstring_to_utf8(const std::wstring& str);
std::string utf16_to_utf8(const char16_t* u16);

std::string stringmap_to_string(const stringmap& map, const std::string& keyvalsep, const std::string& sep);
std::string to_upper(std::string& str);
std::string to_lower(std::string& str);

inline bool starts_with(const std::string& str, const char* prefix, size_t prefix_len) {
    return str.compare(0, prefix_len, prefix) == 0;
}

inline bool starts_with(const std::string& str, const char* prefix) {
    return starts_with(str, prefix, std::strlen(prefix));
}

// C++20 `ends_with` equivalent.
// See https://en.cppreference.com/w/cpp/string/basic_string/ends_with
inline bool ends_with(const std::string& str, const std::string& suffix) {
    return suffix.size() <= str.size() && std::equal(suffix.rbegin(), suffix.rend(), str.rbegin());
}

inline bool ends_with(const std::string& str, const char* suffix, size_t suffix_len) {
    if (suffix_len > str.size()) return false;
    const char* suffix_it = suffix + suffix_len;
    const char* str_it = str.c_str() + str.size();
    while (suffix_it != suffix) if (*(--suffix_it) != *(--str_it)) return false;
    return true;
}

inline bool ends_with(const std::string& str, const char* suffix) {
    return ends_with(str, suffix, std::strlen(suffix));
}

stringarray split_string(const std::string& s, const std::string& delimiter);
stringarray split_string(const std::string& s, char delimiter);

#endif //STRUTILS_H
