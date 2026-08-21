#include "net.h"
#include <iostream>
#include <algorithm>

CNetManager::CNetManager(uint32_t magic, uint16_t port)
    : isRunning(false), networkMagic(magic), listenPort(port) {}

CNetManager::~CNetManager() {
    Stop();
}

bool CNetManager::Start() {
    isRunning = true;
    // TODO: Start listening thread
    return true;
}

bool CNetManager::Stop() {
    isRunning = false;
    peers.clear();
    return true;
}

bool CNetManager::AddPeer(const std::string& address, uint16_t port) {
    for (const auto& peer : peers) {
        if (peer.address == address && peer.port == port) {
            return false;  // Peer already exists
        }
    }
    peers.emplace_back(address, port);
    return true;
}

bool CNetManager::RemovePeer(const std::string& address) {
    auto it = std::find_if(peers.begin(), peers.end(),
                          [&address](const CPeer& p) { return p.address == address; });
    if (it != peers.end()) {
        peers.erase(it);
        return true;
    }
    return false;
}

bool CNetManager::SendMessage(const std::string& peerAddress, const CNetMessage& msg) {
    // TODO: Implement actual network sending
    messageQueue[peerAddress] = msg;
    return true;
}

bool CNetManager::BroadcastMessage(const CNetMessage& msg) {
    for (const auto& peer : peers) {
        SendMessage(peer.address, msg);
    }
    return true;
}

CNetMessage CNetManager::ReceiveMessage(const std::string& peerAddress) {
    auto it = messageQueue.find(peerAddress);
    if (it != messageQueue.end()) {
        CNetMessage msg = it->second;
        messageQueue.erase(it);
        return msg;
    }
    return CNetMessage();
}

bool CNetManager::RelayBlock(const CBlock& block) {
    CNetMessage msg = CNetProtocol::CreateBlockMessage(block);
    return BroadcastMessage(msg);
}

bool CNetManager::RelayTransaction(const CTransaction& tx) {
    CNetMessage msg = CNetProtocol::CreateTxMessage(tx);
    return BroadcastMessage(msg);
}

bool CNetManager::QueryDNSSeeds() {
    // TODO: Implement DNS seed querying
    return true;
}
