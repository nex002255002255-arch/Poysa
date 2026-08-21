#include "bip32.h"
#include <stdexcept>
#include <sstream>
#include <algorithm>

std::vector<uint8_t> CBIP32::HMACsha512(const std::vector<uint8_t>& key,
                                        const std::vector<uint8_t>& data) {
    unsigned char result[64];
    unsigned int len = 64;
    HMAC(EVP_sha512(), key.data(), key.size(), data.data(), data.size(),
         result, &len);
    return std::vector<uint8_t>(result, result + 64);
}

HDKey CBIP32::GenerateMasterKey(const std::vector<uint8_t>& seed) {
    if (seed.empty()) {
        throw std::runtime_error("Seed cannot be empty");
    }
    
    std::vector<uint8_t> key = {'B', 'i', 't', 'c', 'o', 'i', 'n', ' ', 's', 'e', 'e', 'd'};
    std::vector<uint8_t> hmac = HMACsha512(key, seed);
    
    HDKey masterKey;
    masterKey.depth = 0;
    masterKey.parentFingerprint = 0;
    masterKey.childNumber = 0;
    masterKey.privateKey.assign(hmac.begin(), hmac.begin() + 32);
    masterKey.chainCode.assign(hmac.begin() + 32, hmac.end());
    
    return masterKey;
}

HDKey CBIP32::DeriveChildKey(const HDKey& parent, uint32_t childIndex, bool hardened) {
    HDKey child;
    child.depth = parent.depth + 1;
    child.childNumber = hardened ? (0x80000000 | childIndex) : childIndex;
    
    std::vector<uint8_t> data;
    if (hardened) {
        data.push_back(0x00);
        data.insert(data.end(), parent.privateKey.begin(), parent.privateKey.end());
    } else {
        data = parent.publicKey;
    }
    
    uint32_t index = hardened ? (0x80000000 | childIndex) : childIndex;
    data.push_back((index >> 24) & 0xFF);
    data.push_back((index >> 16) & 0xFF);
    data.push_back((index >> 8) & 0xFF);
    data.push_back(index & 0xFF);
    
    std::vector<uint8_t> hmac = HMACsha512(parent.chainCode, data);
    child.chainCode.assign(hmac.begin() + 32, hmac.end());
    
    // Private key derivation (simplified)
    child.privateKey.assign(hmac.begin(), hmac.begin() + 32);
    
    return child;
}

HDKey CBIP32::DerivePath(const HDKey& master, const std::string& path) {
    if (path.empty() || path[0] != 'm') {
        throw std::runtime_error("Invalid derivation path");
    }
    
    HDKey current = master;
    std::istringstream ss(path.substr(2));
    std::string token;
    
    while (std::getline(ss, token, '/')) {
        if (token.empty()) continue;
        
        bool hardened = token.back() == '\'';;
        if (hardened) token.pop_back();
        
        uint32_t index = std::stoul(token);
        current = DeriveChildKey(current, index, hardened);
    }
    
    return current;
}
