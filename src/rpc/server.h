#ifndef POYSA_RPC_SERVER_H
#define POYSA_RPC_SERVER_H

#include <string>
#include <map>
#include <vector>
#include <functional>
#include <memory>
#include <iostream>
#include "../wallet/wallet.h"
#include "../blockchain/block.h"

struct JSONRPCRequest {
    std::string jsonrpc;
    std::string method;
    std::map<std::string, std::string> params;
    std::string id;
};

struct JSONRPCResponse {
    std::string jsonrpc;
    std::string result;
    std::string error;
    std::string id;
};

using RPCHandler = std::function<std::string(const JSONRPCRequest&)>;

class CRPCServer {
private:
    std::map<std::string, RPCHandler> handlers;
    std::shared_ptr<CWallet> wallet;
    uint16_t port;
    bool isRunning;

public:
    CRPCServer(uint16_t rpcPort = 8332);
    ~CRPCServer();
    
    void SetWallet(std::shared_ptr<CWallet> w) { wallet = w; }
    
    bool Start();
    bool Stop();
    
    void RegisterHandler(const std::string& method, RPCHandler handler);
    JSONRPCResponse HandleRequest(const JSONRPCRequest& req);
    
    // Built-in RPC commands
    void RegisterDefaultHandlers();
};

#endif // POYSA_RPC_SERVER_H
