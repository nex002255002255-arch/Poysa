#ifndef POYSA_WALLET_WALLET_H
#define POYSA_WALLET_WALLET_H

#include <string>
#include <map>
#include <vector>
#include <memory>
#include "address.h"
#include "../crypto/bip32.h"
#include "../blockchain/block.h"

struct CWalletTx {
    CTransaction tx;
    uint256 blockHash;
    int blockHeight;
    int64_t timeReceived;
    bool isCoinbase;
};

class CWallet {
private:
    HDKey masterKey;
    std::map<std::string, CAddress> addresses;
    std::map<uint256, CWalletTx> transactions;
    int64_t balance;
    int nextAddressIndex;

public:
    CWallet();
    ~CWallet();
    
    // Seed and key management
    bool GenerateFromSeed(const std::vector<uint8_t>& seed);
    bool GenerateNewMnemonic(std::vector<std::string>& words);
    
    // Address management
    std::string GenerateNewAddress();
    std::string GetAddress(int index);
    std::vector<std::string> GetAllAddresses() const;
    bool IsMyAddress(const std::string& address) const;
    
    // Transaction management
    bool AddTransaction(const CWalletTx& wtx);
    const CWalletTx* GetTransaction(const uint256& hash) const;
    std::vector<CWalletTx> GetTransactions() const;
    
    // Balance queries
    int64_t GetBalance() const { return balance; }
    int64_t GetUnconfirmedBalance() const;
    
    // Transaction creation
    bool CreateTransaction(const std::vector<std::pair<std::string, int64_t>>& recipients,
                          CTransaction& txOut, std::string& error);
    
    // Signing
    bool SignTransaction(CTransaction& tx, std::string& error);
    
    // Persistence
    bool Save(const std::string& filename);
    bool Load(const std::string& filename);
};

#endif // POYSA_WALLET_WALLET_H
