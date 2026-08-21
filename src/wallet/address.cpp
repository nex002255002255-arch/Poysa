#include "address.h"
#include <algorithm>
#include <cstring>
#include <openssl/bn.h>

CAddress CAddress::FromPublicKey(const std::vector<uint8_t>& pubkey) {
    uint160 hash = CHash160::Hash(pubkey);
    return CAddress(hash, 0);  // P2PKH
}

CAddress CAddress::FromScript(const std::vector<uint8_t>& script) {
    uint160 hash = CHash160::Hash(script);
    return CAddress(hash, 1);  // P2SH
}

std::string CAddress::Base58Encode(const std::vector<uint8_t>& data) {
    BIGNUM* num = BN_new();
    BN_bin2bn(data.data(), data.size(), num);
    
    std::string result;
    while (BN_cmp(num, BN_value_one()) > 0) {
        BIGNUM* remainder = BN_new();
        BIGNUM* quotient = BN_new();
        BIGNUM* divisor = BN_new();
        BN_set_word(divisor, 58);
        
        BN_div(quotient, remainder, num, divisor, nullptr);
        result += BASE58_CHARS[BN_get_word(remainder)];
        
        BN_copy(num, quotient);
        BN_free(remainder);
        BN_free(quotient);
        BN_free(divisor);
    }
    
    for (uint8_t byte : data) {
        if (byte == 0) result += '1';
        else break;
    }
    
    std::reverse(result.begin(), result.end());
    BN_free(num);
    return result;
}

std::vector<uint8_t> CAddress::Base58Decode(const std::string& str) {
    BIGNUM* num = BN_new();
    BN_zero(num);
    BIGNUM* base = BN_new();
    BN_set_word(base, 58);
    
    for (char c : str) {
        const char* pos = std::strchr(BASE58_CHARS, c);
        if (!pos) {
            BN_free(num);
            BN_free(base);
            return {};
        }
        int digit = pos - BASE58_CHARS;
        BN_mul_word(num, 58);
        BN_add_word(num, digit);
    }
    
    int size = BN_num_bytes(num);
    std::vector<uint8_t> result(size);
    BN_bn2bin(num, result.data());
    
    for (char c : str) {
        if (c == '1') result.insert(result.begin(), 0);
        else break;
    }
    
    BN_free(num);
    BN_free(base);
    return result;
}

std::string CAddress::Encode(const CChainParams& params) const {
    std::vector<uint8_t> payload;
    if (addressType == 0) {
        payload.push_back(params.GetPubkeyPrefix());
    } else {
        payload.push_back(params.GetScriptPrefix());
    }
    payload.insert(payload.end(), hash160.begin(), hash160.end());
    
    uint256 checksum = CHash256::Hash(payload);
    payload.insert(payload.end(), checksum.begin(), checksum.begin() + 4);
    
    return Base58Encode(payload);
}

CAddress CAddress::Decode(const std::string& addressStr) {
    std::vector<uint8_t> decoded = Base58Decode(addressStr);
    if (decoded.size() < 25) return CAddress();
    
    uint160 hash160;
    std::copy(decoded.begin() + 1, decoded.begin() + 21, hash160.begin());
    
    return CAddress(hash160, decoded[0]);
}
