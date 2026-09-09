#include "SimpleJsonParser.h"
#include <cctype>

namespace {

void skipWhitespace(const std::string& s, size_t& pos) {
    while (pos < s.size() && std::isspace(static_cast<unsigned char>(s[pos]))) {
        pos++;
    }
}

// Doc 1 chuoi trong dau nhay kep "..." bat dau tai s[pos] == '"'.
// Sau khi goi, pos tro toi vi tri NGAY SAU dau nhay kep dong.
// Khong xu ly ky tu escape (\") - du dung cho pham vi config don gian cua du an.
std::string readQuotedString(const std::string& s, size_t& pos) {
    pos++;  // bo qua dau " mo dau
    size_t start = pos;
    while (pos < s.size() && s[pos] != '"') {
        pos++;
    }
    std::string result = s.substr(start, pos - start);
    if (pos < s.size()) {
        pos++;  // bo qua dau " dong (neu tim thay, tranh out-of-range khi JSON loi)
    }
    return result;
}

// Doc 1 gia tri KHONG co dau nhay (so, bool, null...) cho toi khi gap dau
// phan cach (',' hoac '}') hoac xuong dong.
std::string readRawValue(const std::string& s, size_t& pos) {
    size_t start = pos;
    while (pos < s.size() && s[pos] != ',' && s[pos] != '}' && s[pos] != '\n') {
        pos++;
    }
    std::string result = s.substr(start, pos - start);
    // Cat khoang trang thua o cuoi (vi du "9999 " -> "9999")
    while (!result.empty() && std::isspace(static_cast<unsigned char>(result.back()))) {
        result.pop_back();
    }
    return result;
}

}  // namespace

std::map<std::string, std::string> SimpleJsonParser::parseString(const std::string& content) {
    std::map<std::string, std::string> result;
    size_t pos = 0;
    size_t n = content.size();

    skipWhitespace(content, pos);
    if (pos >= n || content[pos] != '{') {
        return result;  // khong phai JSON object hop le - tra ve rong
    }
    pos++;  // bo qua dau { mo dau

    while (pos < n) {
        skipWhitespace(content, pos);
        if (pos >= n || content[pos] == '}') {
            break;  // het field, gap dau } dong
        }

        if (content[pos] != '"') {
            break;  // ky vong key luon o dang "key" - JSON khong hop le, dung parse
        }
        std::string key = readQuotedString(content, pos);

        skipWhitespace(content, pos);
        if (pos < n && content[pos] == ':') {
            pos++;  // bo qua dau :
        }
        skipWhitespace(content, pos);

        std::string value;
        if (pos < n && content[pos] == '"') {
            value = readQuotedString(content, pos);
        } else {
            value = readRawValue(content, pos);
        }

        result[key] = value;

        skipWhitespace(content, pos);
        if (pos < n && content[pos] == ',') {
            pos++;  // bo qua dau , truoc field tiep theo
        }
    }

    return result;
}
