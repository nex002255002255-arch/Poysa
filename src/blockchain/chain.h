#ifndef POYSA_BLOCKCHAIN_CHAIN_H
#define POYSA_BLOCKCHAIN_CHAIN_H

#include <vector>
#include <map>
#include <memory>
#include "block.h"
#include "../consensus/validation.h"

struct CBlockIndex {
    uint256 blockHash;
    CBlockHeader header;
    CBlockIndex* pindexPrev;
    CBlockIndex* pindexNext;
    int nHeight;
    uint32_t nChainWork;
    bool fValid;
    
    CBlockIndex() : pindexPrev(nullptr), pindexNext(nullptr),
                    nHeight(0), nChainWork(0), fValid(false) {}
};

class CBlockChain {
private:
    std::map<uint256, std::unique_ptr<CBlockIndex>> blockIndex;
    CBlockIndex* pindexBest;
    int nBestHeight;
    uint256 hashBestChain;

public:
    CBlockChain();
    ~CBlockChain();
    
    // Block management
    bool AcceptBlock(const CBlock& block, std::string& error);
    bool ConnectBlock(const CBlock& block, CBlockIndex* pindex, std::string& error);
    bool DisconnectBlock(CBlockIndex* pindex, std::string& error);
    
    // Chain queries
    CBlockIndex* FindBlockByHeight(int height) const;
    CBlockIndex* FindBlockByHash(const uint256& hash) const;
    int GetHeight() const { return nBestHeight; }
    uint256 GetBestBlockHash() const { return hashBestChain; }
    CBlockIndex* GetBestBlock() const { return pindexBest; }
    
    // Validation
    bool ValidateChain(std::string& error) const;
};

#endif // POYSA_BLOCKCHAIN_CHAIN_H
