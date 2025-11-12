#include "strutils.h"
#include <codecvt>
#include <locale>
#include <algorithm>
#include <sstream>

std::wstring utf8_to_wstring(const std::string& str)
{
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> myconv;
    return myconv.from_bytes(str);
}

std::string wstring_to_utf8(const std::wstring& str)
{
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> myconv;
    return myconv.to_bytes(str);
}

std::string utf16_to_utf8(const char16_t* u16)
{
    return std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.to_bytes(u16);
}

std::string ucs2_to_utf8(const std::wstring& ucs2)
{
    // Calculate length:

    std::wstring::size_type length_ucs2 = ucs2.length();
    std::string::size_type length_utf8 = 0;
    std::wstring::size_type pos;
    for (pos = 0; pos < length_ucs2; pos++)
    {
        if (ucs2[pos] < 0x0080)
            length_utf8++;
        else if (ucs2[pos] < 0x0800)
            length_utf8 += 2;
        else
            length_utf8 += 3;
    }

    // Perform conversion:

    std::string utf8(length_utf8, ' ');
    std::string::size_type pos_utf8 = 0;
    for (pos = 0; pos < length_ucs2; pos++)
    {
        if (ucs2[pos] < 0x0080)
        {
            utf8[pos_utf8++] = (char)ucs2[pos];
        }
        else if (ucs2[pos] < 0x0800)
        {
            utf8[pos_utf8++] = 0xc0 + (ucs2[pos] >> 6);
            utf8[pos_utf8++] = 0x80 + (ucs2[pos] & 0x3f);
        }
        else
        {
            utf8[pos_utf8++] = 0xe0 + (ucs2[pos] >> 12);
            utf8[pos_utf8++] = 0x80 + ((ucs2[pos] >> 6) & 0x3f);
            utf8[pos_utf8++] = 0x80 + (ucs2[pos] & 0x3f);
        }
    }

    return utf8;
}

const char trailing_bytes_for_utf8[256] =
{
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2, 3,3,3,3,3,3,3,3,4,4,4,4,5,5,5,5
};

const unsigned char bitmask_leadbyte_for_utf8[6] =
{
    0x7f,
    0x1f,
    0x0f,
    0x07,
    0x03,
    0x01
};

std::wstring utf8_to_ucs2(const std::string& utf8)
{
    // Calculate length:

    std::wstring::size_type length_ucs2 = 0;
    std::string::size_type length_utf8 = utf8.length();
    std::string::size_type pos = 0;
    while (pos < length_utf8)
    {
        unsigned char c = utf8[pos++];
        int trailing_bytes = trailing_bytes_for_utf8[c];
        length_ucs2++;
        pos += trailing_bytes;
    }
    if (pos != length_utf8)
    {
        // error in utf8 string
        length_ucs2--;
    }
    if (pos <= 0)
        return std::wstring();

    // Perform conversion:

    std::wstring ucs2(length_ucs2, L'?');
    pos = 0;
    std::wstring::size_type ucs2_pos = 0;
    while (pos < length_utf8 && ucs2_pos < length_ucs2)
    {
        unsigned char c = utf8[pos++];
        int trailing_bytes = trailing_bytes_for_utf8[c];
        unsigned int ucs4 = (c & bitmask_leadbyte_for_utf8[trailing_bytes]);
        for (int i = 0; i < trailing_bytes; i++)
        {
            c = (unsigned char)utf8[pos + i];
            if (c < 0xc0)
            {
                ucs4 = (ucs4 << 6) + (c & 0x3f);
            }
            else
            {
                // error in utf8 string
                ucs4 = L'?';
                break;
            }
        }
        if (ucs4 > 0 && ucs4 <= 0xffff)
            ucs2[ucs2_pos] = ucs4;
        else
            ucs2[ucs2_pos] = L'?';

        ucs2_pos++;
        pos += trailing_bytes;
    }
    return ucs2;
}

std::string stringmap_to_string(const stringmap& map, const std::string& keyvalsep, const std::string& sep)
{
    std::string res;
    if (!map.empty()) {
        stringmap::const_iterator it = map.begin();
        while (true) {
            res += it->first + keyvalsep + it->second;
            it++;
            if (it == map.end())
                break;
            else
                res += sep;
        }
    }
    return res;
}

std::string to_upper(std::string& str)
{
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

std::string to_lower(std::string& str)
{
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

stringarray split_string(const std::string& s, const std::string& delimiter) {
    stringarray res;
    size_t start = 0, end, delimiterlen = delimiter.length();
    std::string token;

    while ((end = s.find(delimiter, start)) != std::string::npos) {
        token = s.substr(start, end - start);
        start = end + delimiterlen;
        res.push_back(token);
    }

    res.push_back(s.substr(start));
    return res;
}

stringarray split_string(const std::string& s, char delimiter) {
    stringarray res;
    std::stringstream ss(s);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        res.push_back(token);
    }

    return res;
}
