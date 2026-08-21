#ifndef POYSA_NET_NET_H
#define POYSA_NET_NET_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <thread>
#include "protocol.h"
#include "../blockchain/block.h"

class CPeer {
public:
    std::string address;
    uint16_t port;
    std::string userAgent;
    uint32_t version;
    bool connected;
    
    CPeer(const std::string& addr = "", uint16_t p = 0)
        : address(addr), port(p), version(0), connected(false) {}
};

class CNetManager {
private:
    std::vector<CPeer> peers;
    bool isRunning;
    uint32_t networkMagic;
    uint16_t listenPort;
    std::map<std::string, CNetMessage> messageQueue;

public:
    CNetManager(uint32_t magic = 0xD9B4BEF9, uint16_t port = 8333);
    ~CNetManager();
    
    // Network management
    bool Start();
    bool Stop();
    bool AddPeer(const std::string& address, uint16_t port);
    bool RemovePeer(const std::string& address);
    
    // Peer management
    std::vector<CPeer> GetPeers() const { return peers; }
    int GetPeerCount() const { return peers.size(); }
    
    // Message handling
    bool SendMessage(const std::string& peerAddress, const CNetMessage& msg);
    bool BroadcastMessage(const CNetMessage& msg);
    CNetMessage ReceiveMessage(const std::string& peerAddress);
    
    // Block and transaction relay
    bool RelayBlock(const CBlock& block);
    bool RelayTransaction(const CTransaction& tx);
    
    // DNS seeding
    bool QueryDNSSeeds();
};

#endif // POYSA_NET_NET_H
