#include "chainparams.h"

CChainParams::CChainParams(Network network) : m_network(network) {}

std::string CChainParams::GetNetworkName() const {
    switch (m_network) {
        case MAINNET:
            return "mainnet";
        case TESTNET:
            return "testnet";
        case REGTEST:
            return "regtest";
        default:
            return "unknown";
    }
}

uint32_t CChainParams::GetMagic() const {
    switch (m_network) {
        case MAINNET:
            return MAINNET_MAGIC;
        case TESTNET:
            return TESTNET_MAGIC;
        case REGTEST:
            return REGTEST_MAGIC;
        default:
            return 0;
    }
}

uint16_t CChainParams::GetP2PPort() const {
    switch (m_network) {
        case MAINNET:
            return MAINNET_P2P_PORT;
        case TESTNET:
            return TESTNET_P2P_PORT;
        case REGTEST:
            return REGTEST_P2P_PORT;
        default:
            return 0;
    }
}

uint16_t CChainParams::GetRPCPort() const {
    switch (m_network) {
        case MAINNET:
            return MAINNET_RPC_PORT;
        case TESTNET:
            return TESTNET_RPC_PORT;
        case REGTEST:
            return REGTEST_RPC_PORT;
        default:
            return 0;
    }
}

uint8_t CChainParams::GetPubkeyPrefix() const {
    switch (m_network) {
        case MAINNET:
            return MAINNET_PUBKEY_PREFIX;
        case TESTNET:
            return TESTNET_PUBKEY_PREFIX;
        default:
            return 0;
    }
}

uint8_t CChainParams::GetScriptPrefix() const {
    switch (m_network) {
        case MAINNET:
            return MAINNET_SCRIPT_PREFIX;
        case TESTNET:
            return TESTNET_SCRIPT_PREFIX;
        default:
            return 0;
    }
}

std::vector<std::string> CChainParams::GetDNSSeeds() const {
    std::vector<std::string> seeds;
    // Add DNS seed nodes here
    return seeds;
}
