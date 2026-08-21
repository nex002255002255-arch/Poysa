#ifndef POYSA_NET_PROTOCOL_H
#define POYSA_NET_PROTOCOL_H

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include "../blockchain/block.h"

enum class MessageType : uint32_t {
    MSG_ERROR = 0,
    MSG_TX = 1,
    MSG_BLOCK = 2,
    MSG_FILTERED_BLOCK = 3
};

struct CMessageHeader {
    uint32_t magic;
    char command[12];
    uint32_t length;
    uint32_t checksum;
};

struct CInv {
    MessageType type;
    uint256 hash;
};

struct CNetMessage {
    std::string command;
    std::vector<uint8_t> payload;
    
    CNetMessage() = default;
    CNetMessage(const std::string& cmd, const std::vector<uint8_t>& data)
        : command(cmd), payload(data) {}
};

// Standard Bitcoin protocol messages
class CNetProtocol {
public:
    // Message handlers
    static CNetMessage CreateVersionMessage(uint32_t nVersion, uint32_t nTime,
                                           const std::string& strUserAgent);
    static CNetMessage CreatePingMessage();
    static CNetMessage CreatePongMessage(uint64_t nNonce);
    static CNetMessage CreateInvMessage(const std::vector<CInv>& invs);
    static CNetMessage CreateGetDataMessage(const std::vector<CInv>& invs);
    static CNetMessage CreateBlockMessage(const CBlock& block);
    static CNetMessage CreateTxMessage(const CTransaction& tx);
    static CNetMessage CreateAddrMessage(const std::vector<std::string>& addresses);
    
    // Message parsing
    static bool ParseVersionMessage(const std::vector<uint8_t>& payload);
    static bool ParseBlockMessage(const std::vector<uint8_t>& payload, CBlock& block);
    static bool ParseTxMessage(const std::vector<uint8_t>& payload, CTransaction& tx);
};

#endif // POYSA_NET_PROTOCOL_H
