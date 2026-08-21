#include "server.h"
#include "../util/util.h"
#include <sstream>

CRPCServer::CRPCServer(uint16_t rpcPort)
    : port(rpcPort), isRunning(false) {}

CRPCServer::~CRPCServer() {
    Stop();
}

bool CRPCServer::Start() {
    isRunning = true;
    std::cout << "RPC Server started on port " << port << std::endl;
    // TODO: Implement actual HTTP RPC server
    return true;
}

bool CRPCServer::Stop() {
    isRunning = false;
    return true;
}

void CRPCServer::RegisterHandler(const std::string& method, RPCHandler handler) {
    handlers[method] = handler;
}

JSONRPCResponse CRPCServer::HandleRequest(const JSONRPCRequest& req) {
    JSONRPCResponse resp;
    resp.jsonrpc = "2.0";
    resp.id = req.id;
    
    auto it = handlers.find(req.method);
    if (it != handlers.end()) {
        try {
            resp.result = it->second(req);
        } catch (const std::exception& e) {
            resp.error = e.what();
        }
    } else {
        resp.error = "Method not found";
    }
    
    return resp;
}

void CRPCServer::RegisterDefaultHandlers() {
    // getblockchaininfo
    RegisterHandler("getblockchaininfo", [this](const JSONRPCRequest& req) -> std::string {
        std::ostringstream oss;
        oss << "{\"chain\":\"main\",\"blocks\":0,\"difficulty\":0.0}";
        return oss.str();
    });
    
    // getwalletinfo
    RegisterHandler("getwalletinfo", [this](const JSONRPCRequest& req) -> std::string {
        if (!wallet) return "{\"error\":\"Wallet not loaded\"}";
        std::ostringstream oss;
        oss << "{\"balance\":" << wallet->GetBalance() << "}";
        return oss.str();
    });
    
    // getbalance
    RegisterHandler("getbalance", [this](const JSONRPCRequest& req) -> std::string {
        if (!wallet) return "0";
        return poysa::ToString(wallet->GetBalance());
    });
    
    // getnewaddress
    RegisterHandler("getnewaddress", [this](const JSONRPCRequest& req) -> std::string {
        if (!wallet) return "";
        return wallet->GenerateNewAddress();
    });
    
    // getaddressinfo
    RegisterHandler("getaddressinfo", [this](const JSONRPCRequest& req) -> std::string {
        if (req.params.empty()) return "{\"error\":\"No address provided\"}";
        std::string addr = req.params.begin()->second;
        std::ostringstream oss;
        oss << "{\"address\":\"" << addr << "\",\"isvalid\":true}";
        return oss.str();
    });
    
    // sendtoaddress
    RegisterHandler("sendtoaddress", [this](const JSONRPCRequest& req) -> std::string {
        if (req.params.size() < 2) return "{\"error\":\"Missing parameters\"}";
        // TODO: Implement transaction creation and sending
        return "{\"txid\":\"0x0000000000000000\"} ";
    });
    
    // listunspent
    RegisterHandler("listunspent", [this](const JSONRPCRequest& req) -> std::string {
        return "[]";
    });
    
    // getblockcount
    RegisterHandler("getblockcount", [this](const JSONRPCRequest& req) -> std::string {
        return "0";
    });
}
