#include "block.h"
#include "../util/util.h"
#include <sstream>

uint256 CTransaction::GetHash() const {
    std::vector<uint8_t> data;
    // Simplified serialization
    data.insert(data.end(), (uint8_t*)&nVersion, (uint8_t*)&nVersion + 4);
    data.insert(data.end(), (uint8_t*)&nLockTime, (uint8_t*)&nLockTime + 4);
    return CHash256::Hash(data);
}

int64_t CTransaction::GetValueOut() const {
    int64_t total = 0;
    for (const auto& out : vout) {
        total += out.nValue;
    }
    return total;
}

uint256 CBlockHeader::GetHash() const {
    std::vector<uint8_t> data;
    data.insert(data.end(), (uint8_t*)&nVersion, (uint8_t*)&nVersion + 4);
    data.insert(data.end(), hashPrevBlock.begin(), hashPrevBlock.end());
    data.insert(data.end(), hashMerkleRoot.begin(), hashMerkleRoot.end());
    data.insert(data.end(), (uint8_t*)&nTime, (uint8_t*)&nTime + 4);
    data.insert(data.end(), (uint8_t*)&nBits, (uint8_t*)&nBits + 4);
    data.insert(data.end(), (uint8_t*)&nNonce, (uint8_t*)&nNonce + 4);
    return CHash256::Hash(data);
}

uint256 CBlock::CalcMerkleRoot() const {
    if (vtx.empty()) {
        return uint256{};
    }
    
    std::vector<uint256> leaves;
    for (const auto& tx : vtx) {
        leaves.push_back(tx.GetHash());
    }
    
    while (leaves.size() > 1) {
        std::vector<uint256> nextLevel;
        for (size_t i = 0; i < leaves.size(); i += 2) {
            std::vector<uint8_t> combined(leaves[i].begin(), leaves[i].end());
            if (i + 1 < leaves.size()) {
                combined.insert(combined.end(), leaves[i + 1].begin(), leaves[i + 1].end());
            } else {
                combined.insert(combined.end(), leaves[i].begin(), leaves[i].end());
            }
            nextLevel.push_back(CHash256::Hash(combined));
        }
        leaves = nextLevel;
    }
    
    return leaves[0];
}

bool CBlock::IsValid() const {
    if (vtx.empty()) return false;
    if (!vtx[0].IsCoinBase()) return false;
    
    for (size_t i = 1; i < vtx.size(); ++i) {
        if (vtx[i].IsCoinBase()) return false;
    }
    
    return true;
}
