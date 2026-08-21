#ifndef POYSA_CONSENSUS_POW_H
#define POYSA_CONSENSUS_POW_H

#include <cstdint>
#include <vector>
#include "../blockchain/block.h"
#include "../util/util.h"

class CPow {
public:
    // Check if block hash meets target difficulty
    static bool CheckProofOfWork(const uint256& hash, uint32_t nBits);
    
    // Get target from difficulty bits
    static uint256 GetTarget(uint32_t nBits);
    
    // Calculate next difficulty (retargeting)
    static uint32_t CalculateNextDifficulty(const CBlock* pindexPrev,
                                            uint32_t nFirstBlockTime,
                                            uint32_t nLastBlockTime);
    
    // Convert difficulty to bits
    static uint32_t DifficultyToBits(const uint256& target);
};

#endif // POYSA_CONSENSUS_POW_H
