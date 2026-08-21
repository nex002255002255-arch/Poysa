#include "protocol.h"
#include "../util/util.h"
#include <cstring>

CNetMessage CNetProtocol::CreateVersionMessage(uint32_t nVersion, uint32_t nTime,
                                              const std::string& strUserAgent) {
    std::vector<uint8_t> payload;
    
    // Add version
    payload.insert(payload.end(), (uint8_t*)&nVersion, (uint8_t*)&nVersion + 4);
    
    // Add timestamp
    payload.insert(payload.end(), (uint8_t*)&nTime, (uint8_t*)&nTime + 4);
    
    // Add user agent length and string
    uint32_t uaLen = strUserAgent.length();
    payload.insert(payload.end(), (uint8_t*)&uaLen, (uint8_t*)&uaLen + 4);
    payload.insert(payload.end(), strUserAgent.begin(), strUserAgent.end());
    
    return CNetMessage("version", payload);
}

CNetMessage CNetProtocol::CreatePingMessage() {
    std::vector<uint8_t> payload;
    uint64_t nNonce = 0x1234567890ABCDEF;
    payload.insert(payload.end(), (uint8_t*)&nNonce, (uint8_t*)&nNonce + 8);
    return CNetMessage("ping", payload);
}

CNetMessage CNetProtocol::CreatePongMessage(uint64_t nNonce) {
    std::vector<uint8_t> payload;
    payload.insert(payload.end(), (uint8_t*)&nNonce, (uint8_t*)&nNonce + 8);
    return CNetMessage("pong", payload);
}

CNetMessage CNetProtocol::CreateInvMessage(const std::vector<CInv>& invs) {
    std::vector<uint8_t> payload;
    uint32_t count = invs.size();
    payload.insert(payload.end(), (uint8_t*)&count, (uint8_t*)&count + 4);
    
    for (const auto& inv : invs) {
        uint32_t type = (uint32_t)inv.type;
        payload.insert(payload.end(), (uint8_t*)&type, (uint8_t*)&type + 4);
        payload.insert(payload.end(), inv.hash.begin(), inv.hash.end());
    }
    
    return CNetMessage("inv", payload);
}

CNetMessage CNetProtocol::CreateGetDataMessage(const std::vector<CInv>& invs) {
    return CNetMessage("getdata", CreateInvMessage(invs).payload);
}

CNetMessage CNetProtocol::CreateBlockMessage(const CBlock& block) {
    std::vector<uint8_t> payload;
    // Simplified block serialization
    payload.insert(payload.end(), (uint8_t*)&block.nVersion, (uint8_t*)&block.nVersion + 4);
    payload.insert(payload.end(), block.hashPrevBlock.begin(), block.hashPrevBlock.end());
    payload.insert(payload.end(), block.hashMerkleRoot.begin(), block.hashMerkleRoot.end());
    return CNetMessage("block", payload);
}

CNetMessage CNetProtocol::CreateTxMessage(const CTransaction& tx) {
    std::vector<uint8_t> payload;
    // Simplified transaction serialization
    payload.insert(payload.end(), (uint8_t*)&tx.nVersion, (uint8_t*)&tx.nVersion + 4);
    uint32_t inputCount = tx.vin.size();
    payload.insert(payload.end(), (uint8_t*)&inputCount, (uint8_t*)&inputCount + 4);
    return CNetMessage("tx", payload);
}

CNetMessage CNetProtocol::CreateAddrMessage(const std::vector<std::string>& addresses) {
    std::vector<uint8_t> payload;
    uint32_t count = addresses.size();
    payload.insert(payload.end(), (uint8_t*)&count, (uint8_t*)&count + 4);
    return CNetMessage("addr", payload);
}

bool CNetProtocol::ParseVersionMessage(const std::vector<uint8_t>& payload) {
    if (payload.size() < 4) return false;
    return true;
}

bool CNetProtocol::ParseBlockMessage(const std::vector<uint8_t>& payload, CBlock& block) {
    if (payload.size() < 80) return false;
    return true;
}

bool CNetProtocol::ParseTxMessage(const std::vector<uint8_t>& payload, CTransaction& tx) {
    if (payload.size() < 10) return false;
    return true;
}
