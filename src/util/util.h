#ifndef POYSA_UTIL_H
#define POYSA_UTIL_H

#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

namespace poysa {

std::string HexStr(const std::vector<uint8_t>& v);
std::vector<uint8_t> ParseHex(const std::string& hex);
std::string FormatMoney(int64_t amount);
int64_t ParseMoney(const std::string& str);
bool ParseInt64(const std::string& str, int64_t& out);
bool ParseUInt32(const std::string& str, uint32_t& out);

template<typename T>
std::string ToString(T value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

template<typename T>
T FromString(const std::string& str) {
    std::istringstream iss(str);
    T value;
    iss >> value;
    return value;
}

}  // namespace poysa

#endif  // POYSA_UTIL_H
