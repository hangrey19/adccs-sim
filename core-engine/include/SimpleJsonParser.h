#pragma once
#include <string>
#include <map>

// SimpleJsonParser - parser JSON TOI GIAN, TU VIET TAY 

class SimpleJsonParser {
public:
    // Parse noi dung JSON (dang string, da doc san tu file) thanh map key->value.
    // Tach rieng khoi viec doc file de de unit test (khong phu thuoc he thong file).
    // Tra ve map rong neu noi dung khong parse duoc (vi du thieu dau { mo dau).
    static std::map<std::string, std::string> parseString(const std::string& content);
};
