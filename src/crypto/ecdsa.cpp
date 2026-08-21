#include "ecdsa.h"
#include <stdexcept>

CECKey::CECKey() : pkey(nullptr) {
    pkey = EC_KEY_new_by_curve_name(NID_secp256k1);
    if (!pkey) {
        throw std::runtime_error("Failed to create EC_KEY");
    }
}

CECKey::~CECKey() {
    if (pkey) {
        EC_KEY_free(pkey);
    }
}

void CECKey::GenerateKey() {
    if (!EC_KEY_generate_key(pkey)) {
        throw std::runtime_error("Failed to generate key");
    }
}

std::vector<uint8_t> CECKey::GetPrivateKey() const {
    const BIGNUM* bn = EC_KEY_get0_private_key(pkey);
    if (!bn) return {};
    
    int size = BN_num_bytes(bn);
    std::vector<uint8_t> result(size);
    BN_bn2bin(bn, result.data());
    return result;
}

std::vector<uint8_t> CECKey::GetPublicKey() const {
    const EC_POINT* pub = EC_KEY_get0_public_key(pkey);
    if (!pub) return {};
    
    BN_CTX* ctx = BN_CTX_new();
    size_t size = EC_POINT_point2oct(EC_KEY_get0_group(pkey), pub,
                                      POINT_CONVERSION_COMPRESSED, nullptr, 0, ctx);
    std::vector<uint8_t> result(size);
    EC_POINT_point2oct(EC_KEY_get0_group(pkey), pub,
                       POINT_CONVERSION_COMPRESSED, result.data(), size, ctx);
    BN_CTX_free(ctx);
    return result;
}

bool CECKey::Sign(const uint256& hash, std::vector<uint8_t>& signature) {
    ECDSA_SIG* sig = ECDSA_do_sign(hash.data(), hash.size(), pkey);
    if (!sig) return false;
    
    int siglen = i2d_ECDSA_SIG(sig, nullptr);
    signature.resize(siglen);
    unsigned char* p = signature.data();
    i2d_ECDSA_SIG(sig, &p);
    ECDSA_SIG_free(sig);
    return true;
}

bool CECKey::Verify(const uint256& hash, const std::vector<uint8_t>& signature) {
    const unsigned char* p = signature.data();
    ECDSA_SIG* sig = d2i_ECDSA_SIG(nullptr, &p, signature.size());
    if (!sig) return false;
    
    int result = ECDSA_do_verify(hash.data(), hash.size(), sig, pkey);
    ECDSA_SIG_free(sig);
    return result == 1;
}
