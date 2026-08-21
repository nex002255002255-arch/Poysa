#include "chain.h"
#include <algorithm>

CBlockChain::CBlockChain() : pindexBest(nullptr), nBestHeight(-1) {}

CBlockChain::~CBlockChain() {
    blockIndex.clear();
}

bool CBlockChain::AcceptBlock(const CBlock& block, std::string& error) {
    std::string validationError;
    if (!CBlockValidator::ValidateBlock(block, validationError)) {
        error = validationError;
        return false;
    }
    
    uint256 blockHash = block.GetHash();
    auto newIndex = std::make_unique<CBlockIndex>();
    newIndex->blockHash = blockHash;
    newIndex->header = block;
    newIndex->fValid = true;
    
    // Find previous block
    auto prevIt = blockIndex.find(block.hashPrevBlock);
    if (prevIt != blockIndex.end()) {
        newIndex->pindexPrev = prevIt->second.get();
        newIndex->nHeight = prevIt->second->nHeight + 1;
    } else {
        newIndex->nHeight = 0;  // Genesis block
    }
    
    blockIndex[blockHash] = std::move(newIndex);
    
    // Update best chain
    CBlockIndex* pindex = blockIndex[blockHash].get();
    if (pindex->nHeight > nBestHeight) {
        nBestHeight = pindex->nHeight;
        pindexBest = pindex;
        hashBestChain = blockHash;
    }
    
    return true;
}

bool CBlockChain::ConnectBlock(const CBlock& block, CBlockIndex* pindex, std::string& error) {
    // TODO: Implement transaction connection logic
    return true;
}

bool CBlockChain::DisconnectBlock(CBlockIndex* pindex, std::string& error) {
    // TODO: Implement disconnection logic
    return true;
}

CBlockIndex* CBlockChain::FindBlockByHeight(int height) const {
    for (auto& pair : blockIndex) {
        if (pair.second->nHeight == height) {
            return pair.second.get();
        }
    }
    return nullptr;
}

CBlockIndex* CBlockChain::FindBlockByHash(const uint256& hash) const {
    auto it = blockIndex.find(hash);
    if (it != blockIndex.end()) {
        return it->second.get();
    }
    return nullptr;
}

bool CBlockChain::ValidateChain(std::string& error) const {
    for (auto& pair : blockIndex) {
        if (!pair.second->fValid) {
            error = "Invalid block found in chain";
            return false;
        }
    }
    return true;
}
