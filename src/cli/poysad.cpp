#include <iostream>
#include <string>
#include "../blockchain/chainparams.h"
#include "../util/util.h"

int main(int argc, char* argv[]) {
    std::string network = "mainnet";
    std::string datadir = ".poysa";

    // Parse command-line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "--testnet") {
            network = "testnet";
        } else if (arg == "--regtest") {
            network = "regtest";
        } else if (arg == "--datadir" && i + 1 < argc) {
            datadir = argv[++i];
        } else if (arg == "--help") {
            std::cout << "Poysa Daemon v0.1.0\n\n";
            std::cout << "Usage: poysad [options]\n\n";
            std::cout << "Options:\n";
            std::cout << "  --testnet          Use testnet\n";
            std::cout << "  --regtest          Use regression test network\n";
            std::cout << "  --datadir <dir>    Data directory (default: .poysa)\n";
            std::cout << "  --help             Show this help message\n";
            return 0;
        }
    }

    // Determine network
    CChainParams::Network net = CChainParams::MAINNET;
    if (network == "testnet") {
        net = CChainParams::TESTNET;
    } else if (network == "regtest") {
        net = CChainParams::REGTEST;
    }

    CChainParams chainParams(net);

    std::cout << "Poysa Daemon v0.1.0\n";
    std::cout << "Starting on " << chainParams.GetNetworkName() << " network...\n";
    std::cout << "Data directory: " << datadir << "\n";
    std::cout << "P2P port: " << chainParams.GetP2PPort() << "\n";
    std::cout << "RPC port: " << chainParams.GetRPCPort() << "\n\n";

    // TODO: Initialize blockchain
    // TODO: Start P2P network
    // TODO: Start RPC server
    // TODO: Start wallet
    // TODO: Start mining (if enabled)

    std::cout << "Poysa daemon started successfully.\n";
    std::cout << "Press Ctrl+C to stop.\n";

    // TODO: Main event loop
    while (true) {
        // Event processing
    }

    return 0;
}
