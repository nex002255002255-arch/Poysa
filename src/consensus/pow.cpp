#include "pow.h"
#include <cstring>
#include <algorithm>

bool CPow::CheckProofOfWork(const uint256& hash, uint32_t nBits) {
    if (nBits == 0) return false;
    
    uint256 target = GetTarget(nBits);
    
    // Check if hash <= target
    return hash <= target;
}

uint256 CPow::GetTarget(uint32_t nBits) {
    uint256 target = {{0}};
    
    int nShift = (nBits >> 24) & 0xff;
    int nBase = nBits & 0x00ffffff;
    
    if (nShift <= 3) {
        target[0] = nBase >> (8 * (3 - nShift));
    } else {
        target[31 - nShift + 3] = nBase;
    }
    
    return target;
}

uint32_t CPow::CalculateNextDifficulty(const CBlock* pindexPrev,
                                       uint32_t nFirstBlockTime,
                                       uint32_t nLastBlockTime) {
    // Simplified difficulty adjustment
    // In real implementation, apply time window adjustments
    
    uint32_t nActualTimespan = nLastBlockTime - nFirstBlockTime;
    uint32_t nTargetTimespan = 2 * 7 * 24 * 60 * 60;  // 2 weeks
    
    if (nActualTimespan < nTargetTimespan / 4) {
        nActualTimespan = nTargetTimespan / 4;
    }
    if (nActualTimespan > nTargetTimespan * 4) {
        nActualTimespan = nTargetTimespan * 4;
    }
    
    // Return new difficulty
    return pindexPrev ? pindexPrev->nBits : 0x00000000ffff0000000000000000000000000000000000000000000000000000;
}

uint32_t CPow::DifficultyToBits(const uint256& target) {
    uint32_t nShift = 0;
    for (int i = 31; i >= 0; --i) {
        if (target[i] != 0) {
            nShift = (31 - i);
            break;
        }
    }
    
    int nBase = 0;
    if (nShift <= 3) {
        nBase = target[0] << (8 * (3 - nShift));
    } else {
        nBase = target[31 - nShift + 3];
    }
    
    return (nShift << 24) | nBase;
}
