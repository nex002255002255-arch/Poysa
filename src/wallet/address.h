#ifndef POYSA_WALLET_ADDRESS_H
#define POYSA_WALLET_ADDRESS_H

#include <string>
#include <vector>
#include "../crypto/hash.h"
#include "../blockchain/chainparams.h"
#include "../util/util.h"

class CAddress {
private:
    uint160 hash160;
    uint8_t addressType;  // 0 = P2PKH, 1 = P2SH
    
    static constexpr const char* BASE58_CHARS = 
        "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";

public:
    CAddress() = default;
    CAddress(const uint160& h, uint8_t type = 0) : hash160(h), addressType(type) {}
    
    static CAddress FromPublicKey(const std::vector<uint8_t>& pubkey);
    static CAddress FromScript(const std::vector<uint8_t>& script);
    static CAddress Decode(const std::string& addressStr);
    
    std::string Encode(const CChainParams& params) const;
    const uint160& GetHash160() const { return hash160; }
    uint8_t GetType() const { return addressType; }
    
    static std::string Base58Encode(const std::vector<uint8_t>& data);
    static std::vector<uint8_t> Base58Decode(const std::string& str);
};

#endif // POYSA_WALLET_ADDRESS_H
