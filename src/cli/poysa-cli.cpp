#include <iostream>
#include <string>
#include <vector>
#include "../blockchain/chainparams.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: poysa-cli [options] <command> [arguments]\n";
        std::cerr << "\nCommon commands:\n";
        std::cerr << "  getblockchaininfo     Get blockchain information\n";
        std::cerr << "  getblockcount         Get block count\n";
        std::cerr << "  getbalance            Get wallet balance\n";
        std::cerr << "  getnewaddress         Generate new address\n";
        std::cerr << "  sendtoaddress         Send coins to address\n";
        return 1;
    }

    std::vector<std::string> args;
    std::string network = "mainnet";

    // Parse global options
    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "--testnet") {
            network = "testnet";
        } else if (arg == "--regtest") {
            network = "regtest";
        } else if (arg == "--help") {
            std::cout << "Poysa RPC Client v0.1.0\n";
            std::cout << "Usage: poysa-cli [options] <command> [arguments]\n";
            return 0;
        } else {
            args.push_back(arg);
        }
    }

    if (args.empty()) {
        std::cerr << "No command specified\n";
        return 1;
    }

    std::string command = args[0];

    // TODO: Connect to RPC server
    // TODO: Execute RPC command
    // TODO: Parse and display result

    std::cout << "Command: " << command << "\n";
    std::cout << "Network: " << network << "\n";

    return 0;
}
