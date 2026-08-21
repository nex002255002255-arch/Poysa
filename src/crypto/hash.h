#ifndef POYSA_CRYPTO_HASH_H
#define POYSA_CRYPTO_HASH_H

#include <vector>
#include <string>
#include <cstring>
#include <array>
#include <openssl/sha.h>
#include <openssl/ripemd.h>

using uint256 = std::array<uint8_t, 32>;
using uint160 = std::array<uint8_t, 20>;

class CHash256 {
public:
    static uint256 Hash(const std::vector<uint8_t>& data) {
        uint256 result;
        unsigned char hash[SHA256_DIGEST_LENGTH];
        SHA256_CTX ctx;
        SHA256_Init(&ctx);
        SHA256_Update(&ctx, data.data(), data.size());
        SHA256_Final(hash, &ctx);
        
        // Double hash
        SHA256_Init(&ctx);
        SHA256_Update(&ctx, hash, SHA256_DIGEST_LENGTH);
        SHA256_Final(hash, &ctx);
        
        std::memcpy(result.data(), hash, 32);
        return result;
    }
};

class CHash160 {
public:
    static uint160 Hash(const std::vector<uint8_t>& data) {
        uint160 result;
        unsigned char hash[SHA256_DIGEST_LENGTH];
        SHA256_CTX sha_ctx;
        SHA256_Init(&sha_ctx);
        SHA256_Update(&sha_ctx, data.data(), data.size());
        SHA256_Final(hash, &sha_ctx);
        
        unsigned char ripemd_hash[RIPEMD160_DIGEST_LENGTH];
        RIPEMD160_CTX ripemd_ctx;
        RIPEMD160_Init(&ripemd_ctx);
        RIPEMD160_Update(&ripemd_ctx, hash, SHA256_DIGEST_LENGTH);
        RIPEMD160_Final(ripemd_hash, &ripemd_ctx);
        
        std::memcpy(result.data(), ripemd_hash, 20);
        return result;
    }
};

#endif // POYSA_CRYPTO_HASH_H
