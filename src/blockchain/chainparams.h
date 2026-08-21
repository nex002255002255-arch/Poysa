#ifndef POYSA_CHAINPARAMS_H
#define POYSA_CHAINPARAMS_H

#include <string>
#include <vector>
#include <cstdint>
#include "../util/util.h"

class CChainParams {
public:
    enum Network {
        MAINNET,
        TESTNET,
        REGTEST
    };

    // Coin parameters
    static constexpr int64_t COIN = 100000000;  // 1 POYSA = 100,000,000 Satoshis
    static constexpr int64_t MAX_MONEY = 21000000 * COIN;  // 21 million POYSA
    static constexpr int COINBASE_MATURITY = 100;

    // Block parameters
    static constexpr int BLOCK_TIME_TARGET = 600;  // 10 minutes
    static constexpr int DIFFICULTY_WINDOW = 2016;  // ~2 weeks
    static constexpr int RETARGET_INTERVAL = DIFFICULTY_WINDOW * BLOCK_TIME_TARGET;

    // Genesis block parameters
    static constexpr uint32_t GENESIS_VERSION = 1;
    static constexpr uint32_t GENESIS_TIMESTAMP = 1693497600;  // 2023-08-31 00:00:00 UTC
    static constexpr uint32_t GENESIS_BITS = 0x00000000ffff0000000000000000000000000000000000000000000000000000;
    static constexpr uint32_t GENESIS_NONCE = 0;
    static constexpr int64_t GENESIS_SUBSIDY = 50 * COIN;

    // Network magic numbers
    static constexpr uint32_t MAINNET_MAGIC = 0xD9B4BEF9;  // Different from Bitcoin
    static constexpr uint32_t TESTNET_MAGIC = 0x0709110B;
    static constexpr uint32_t REGTEST_MAGIC = 0xFABFB5DA;

    // Default ports
    static constexpr uint16_t MAINNET_P2P_PORT = 8333;
    static constexpr uint16_t MAINNET_RPC_PORT = 8332;
    static constexpr uint16_t TESTNET_P2P_PORT = 18333;
    static constexpr uint16_t TESTNET_RPC_PORT = 18332;
    static constexpr uint16_t REGTEST_P2P_PORT = 18444;
    static constexpr uint16_t REGTEST_RPC_PORT = 18443;

    // Address parameters
    static constexpr uint8_t MAINNET_PUBKEY_PREFIX = 0x00;  // P
    static constexpr uint8_t MAINNET_SCRIPT_PREFIX = 0x05;  // 3
    static constexpr uint8_t TESTNET_PUBKEY_PREFIX = 0x6f;  // m or n
    static constexpr uint8_t TESTNET_SCRIPT_PREFIX = 0xc4;  // 2

    // Halving intervals
    static constexpr int HALVING_INTERVAL = 210000;

    CChainParams(Network network = MAINNET);
    Network GetNetwork() const { return m_network; }
    std::string GetNetworkName() const;
    uint32_t GetMagic() const;
    uint16_t GetP2PPort() const;
    uint16_t GetRPCPort() const;
    uint8_t GetPubkeyPrefix() const;
    uint8_t GetScriptPrefix() const;
    std::string GetDNSSeed(size_t index) const;
    std::vector<std::string> GetDNSSeeds() const;

private:
    Network m_network;
};

#endif  // POYSA_CHAINPARAMS_H
