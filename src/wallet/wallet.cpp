#include "wallet.h"
#include "../util/util.h"
#include <algorithm>
#include <iostream>
#include <fstream>

CWallet::CWallet() : balance(0), nextAddressIndex(0) {}

CWallet::~CWallet() {}

bool CWallet::GenerateFromSeed(const std::vector<uint8_t>& seed) {
    masterKey = CBIP32::GenerateMasterKey(seed);
    // Generate first 10 addresses
    for (int i = 0; i < 10; ++i) {
        GenerateNewAddress();
    }
    return true;
}

bool CWallet::GenerateNewMnemonic(std::vector<std::string>& words) {
    // BIP39 mnemonic generation (simplified - would need word list)
    // For now, return dummy words
    words = {"abandon", "ability", "able", "about", "above", "absent", "absorb", "abstract",
             "academy", "accept", "access", "accident"};
    return true;
}

std::string CWallet::GenerateNewAddress() {
    if (masterKey.privateKey.empty()) {
        return "";
    }
    
    // Derive child key: m/44'/0'/0'/0/nextAddressIndex
    std::string path = "m/44'/0'/0'/0/" + poysa::ToString(nextAddressIndex);
    HDKey childKey = CBIP32::DerivePath(masterKey, path);
    
    CAddress addr = CAddress::FromPublicKey(childKey.publicKey);
    CChainParams params;
    std::string addressStr = addr.Encode(params);
    
    addresses[addressStr] = addr;
    nextAddressIndex++;
    
    return addressStr;
}

std::string CWallet::GetAddress(int index) {
    if (index < 0 || index >= (int)nextAddressIndex) {
        return "";
    }
    int count = 0;
    for (const auto& pair : addresses) {
        if (count == index) return pair.first;
        count++;
    }
    return "";
}

std::vector<std::string> CWallet::GetAllAddresses() const {
    std::vector<std::string> result;
    for (const auto& pair : addresses) {
        result.push_back(pair.first);
    }
    return result;
}

bool CWallet::IsMyAddress(const std::string& address) const {
    return addresses.find(address) != addresses.end();
}

bool CWallet::AddTransaction(const CWalletTx& wtx) {
    uint256 hash = wtx.tx.GetHash();
    transactions[hash] = wtx;
    
    // Update balance
    for (const auto& out : wtx.tx.vout) {
        balance += out.nValue;
    }
    
    return true;
}

const CWalletTx* CWallet::GetTransaction(const uint256& hash) const {
    auto it = transactions.find(hash);
    if (it != transactions.end()) {
        return &it->second;
    }
    return nullptr;
}

std::vector<CWalletTx> CWallet::GetTransactions() const {
    std::vector<CWalletTx> result;
    for (const auto& pair : transactions) {
        result.push_back(pair.second);
    }
    return result;
}

int64_t CWallet::GetUnconfirmedBalance() const {
    int64_t unconfirmed = 0;
    for (const auto& pair : transactions) {
        if (pair.second.blockHeight == -1) {
            unconfirmed += pair.second.tx.GetValueOut();
        }
    }
    return unconfirmed;
}

bool CWallet::CreateTransaction(const std::vector<std::pair<std::string, int64_t>>& recipients,
                               CTransaction& txOut, std::string& error) {
    if (recipients.empty()) {
        error = "No recipients specified";
        return false;
    }
    
    int64_t totalOut = 0;
    for (const auto& pair : recipients) {
        totalOut += pair.second;
    }
    
    if (totalOut > balance) {
        error = "Insufficient balance";
        return false;
    }
    
    // Create outputs
    for (const auto& pair : recipients) {
        CAddress addr = CAddress::Decode(pair.first);
        CTxOut out;
        out.nValue = pair.second;
        out.scriptPubKey.insert(out.scriptPubKey.end(),
                               addr.GetHash160().begin(),
                               addr.GetHash160().end());
        txOut.vout.push_back(out);
    }
    
    return true;
}

bool CWallet::SignTransaction(CTransaction& tx, std::string& error) {
    // Placeholder for transaction signing
    return true;
}

bool CWallet::Save(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) return false;
    // Simplified serialization
    file.close();
    return true;
}

bool CWallet::Load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) return false;
    // Simplified deserialization
    file.close();
    return true;
}
