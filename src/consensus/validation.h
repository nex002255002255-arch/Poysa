#ifndef POYSA_CONSENSUS_VALIDATION_H
#define POYSA_CONSENSUS_VALIDATION_H

#include "../blockchain/block.h"
#include "pow.h"
#include <string>

class CBlockValidator {
public:
    static bool ValidateBlockHeader(const CBlockHeader& header, std::string& error);
    static bool ValidateBlock(const CBlock& block, std::string& error);
    static bool ValidateTransaction(const CTransaction& tx, std::string& error);
};

class CTransactionValidator {
public:
    static bool ValidateInput(const CTxIn& input, std::string& error);
    static bool ValidateOutput(const CTxOut& output, std::string& error);
};

#endif // POYSA_CONSENSUS_VALIDATION_H
