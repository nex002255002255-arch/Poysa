#ifndef POYSA_BLOCKCHAIN_BLOCK_H
#define POYSA_BLOCKCHAIN_BLOCK_H

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include "../crypto/hash.h"
#include "../util/util.h"

struct CTxOut {
    int64_t nValue;
    std::vector<uint8_t> scriptPubKey;
};

struct CTxIn {
    uint256 prevout;
    uint32_t prevoutIndex;
    std::vector<uint8_t> scriptSig;
    uint32_t nSequence;
};

class CTransaction {
public:
    int32_t nVersion;
    std::vector<CTxIn> vin;
    std::vector<CTxOut> vout;
    uint32_t nLockTime;
    
    CTransaction() : nVersion(1), nLockTime(0) {}
    
    uint256 GetHash() const;
    bool IsCoinBase() const { return vin.size() == 1 && vin[0].prevout == uint256{}; }
    int64_t GetValueOut() const;
};

class CBlockHeader {
public:
    int32_t nVersion;
    uint256 hashPrevBlock;
    uint256 hashMerkleRoot;
    uint32_t nTime;
    uint32_t nBits;
    uint32_t nNonce;
    
    CBlockHeader() : nVersion(1), nTime(0), nBits(0), nNonce(0) {}
    
    uint256 GetHash() const;
};

class CBlock : public CBlockHeader {
public:
    std::vector<CTransaction> vtx;
    
    CBlock() = default;
    
    uint256 GetHash() const { return CBlockHeader::GetHash(); }
    uint256 CalcMerkleRoot() const;
    bool IsValid() const;
};

#endif // POYSA_BLOCKCHAIN_BLOCK_H
