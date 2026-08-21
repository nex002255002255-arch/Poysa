#ifndef POYSA_CRYPTO_ECDSA_H
#define POYSA_CRYPTO_ECDSA_H

#include <vector>
#include <string>
#include <openssl/ec.h>
#include <openssl/ecdsa.h>
#include <openssl/evp.h>
#include "hash.h"

class CECKey {
private:
    EC_KEY* pkey;

public:
    CECKey();
    ~CECKey();
    
    void GenerateKey();
    std::vector<uint8_t> GetPrivateKey() const;
    std::vector<uint8_t> GetPublicKey() const;
    bool Sign(const uint256& hash, std::vector<uint8_t>& signature);
    bool Verify(const uint256& hash, const std::vector<uint8_t>& signature);
};

#endif // POYSA_CRYPTO_ECDSA_H
