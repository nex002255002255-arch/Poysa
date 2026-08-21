#include "util.h"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>

namespace poysa {

std::string HexStr(const std::vector<uint8_t>& v) {
    std::ostringstream oss;
    for (uint8_t byte : v) {
        oss << std::hex << std::setw(2) << std::setfill('0') << (int)byte;
    }
    return oss.str();
}

std::vector<uint8_t> ParseHex(const std::string& hex) {
    std::vector<uint8_t> result;
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byteString = hex.substr(i, 2);
        uint8_t byte = (uint8_t)strtol(byteString.c_str(), nullptr, 16);
        result.push_back(byte);
    }
    return result;
}

std::string FormatMoney(int64_t amount) {
    int64_t whole = amount / 100000000;
    int64_t decimal = amount % 100000000;
    std::ostringstream oss;
    oss << whole << "." << std::setw(8) << std::setfill('0') << decimal;
    return oss.str();
}

int64_t ParseMoney(const std::string& str) {
    size_t dot_pos = str.find('.');
    if (dot_pos == std::string::npos) {
        return std::stoll(str) * 100000000;
    }
    int64_t whole = std::stoll(str.substr(0, dot_pos));
    std::string decimal_str = str.substr(dot_pos + 1);
    decimal_str.resize(8, '0');
    int64_t decimal = std::stoll(decimal_str);
    return whole * 100000000 + decimal;
}

bool ParseInt64(const std::string& str, int64_t& out) {
    try {
        out = std::stoll(str);
        return true;
    } catch (...) {
        return false;
    }
}

bool ParseUInt32(const std::string& str, uint32_t& out) {
    try {
        out = (uint32_t)std::stoul(str);
        return true;
    } catch (...) {
        return false;
    }
}

}  // namespace poysa
