#ifndef POYSA_CRYPTO_BIP32_H
#define POYSA_CRYPTO_BIP32_H

#include <vector>
#include <string>
#include <cstring>
#include <openssl/hmac.h>
#include "hash.h"
#include "ecdsa.h"

struct HDKey {
    std::vector<uint8_t> chainCode;
    std::vector<uint8_t> privateKey;
    std::vector<uint8_t> publicKey;
    uint32_t depth;
    uint32_t parentFingerprint;
    uint32_t childNumber;
};

class CBIP32 {
public:
    // Generate master key from seed
    static HDKey GenerateMasterKey(const std::vector<uint8_t>& seed);
    
    // Derive child key
    static HDKey DeriveChildKey(const HDKey& parent, uint32_t childIndex, bool hardened = false);
    
    // Derive path like m/44'/0'/0'/0/0
    static HDKey DerivePath(const HDKey& master, const std::string& path);
    
private:
    static std::vector<uint8_t> HMACsha512(const std::vector<uint8_t>& key,
                                           const std::vector<uint8_t>& data);
};

#endif // POYSA_CRYPTO_BIP32_H
