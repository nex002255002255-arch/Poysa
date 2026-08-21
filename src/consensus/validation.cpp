#include "validation.h"
#include <sstream>

bool CBlockValidator::ValidateBlockHeader(const CBlockHeader& header, std::string& error) {
    if (header.nVersion == 0) {
        error = "Invalid block version";
        return false;
    }
    
    if (!CPow::CheckProofOfWork(header.GetHash(), header.nBits)) {
        error = "Block does not meet proof of work requirements";
        return false;
    }
    
    return true;
}

bool CBlockValidator::ValidateBlock(const CBlock& block, std::string& error) {
    if (!ValidateBlockHeader(block, error)) {
        return false;
    }
    
    if (!block.IsValid()) {
        error = "Block structure is invalid";
        return false;
    }
    
    if (block.hashMerkleRoot != block.CalcMerkleRoot()) {
        error = "Merkle root mismatch";
        return false;
    }
    
    for (const auto& tx : block.vtx) {
        if (!ValidateTransaction(tx, error)) {
            return false;
        }
    }
    
    return true;
}

bool CBlockValidator::ValidateTransaction(const CTransaction& tx, std::string& error) {
    if (tx.vin.empty() || tx.vout.empty()) {
        error = "Transaction has no inputs or outputs";
        return false;
    }
    
    for (const auto& out : tx.vout) {
        if (!ValidateOutput(out, error)) {
            return false;
        }
    }
    
    return true;
}

bool CTransactionValidator::ValidateInput(const CTxIn& input, std::string& error) {
    if (input.nSequence == 0) {
        error = "Invalid sequence number";
        return false;
    }
    return true;
}

bool CTransactionValidator::ValidateOutput(const CTxOut& output, std::string& error) {
    if (output.nValue < 0) {
        error = "Negative output value";
        return false;
    }
    if (output.scriptPubKey.empty()) {
        error = "Empty script pubkey";
        return false;
    }
    return true;
}
