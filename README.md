# Poysa - Production-Ready Cryptocurrency

Poysa is a production-ready cryptocurrency built on Bitcoin Core architecture, featuring complete blockchain, P2P networking, wallet, mining/consensus, RPC/API, CLI, and GUI implementations.

## Features

- **Blockchain**: Complete blockchain implementation with UTXO model
- **Consensus**: Proof of Work (SHA-256) mining algorithm
- **P2P Network**: Full peer-to-peer networking stack
- **Wallet**: HD wallet with BIP32/BIP39/BIP44 support
- **Mining**: CPU and pool mining support
- **RPC/API**: Complete JSON-RPC 2.0 interface
- **CLI**: Command-line tools for wallet and node management
- **GUI**: User-friendly graphical wallet interface
- **Testnet**: Separate test network for development
- **Regtest**: Local regression testing mode

## Native Currency

- **Coin Name**: POYSA
- **Ticker**: POYSA
- **Total Supply**: 21,000,000 POYSA
- **Block Time**: 10 minutes (600 seconds)
- **Block Reward**: Initial 50 POYSA (halves every 210,000 blocks)
- **Smallest Unit**: 1 Satoshi = 0.00000001 POYSA

## Quick Start

### Building from Source

#### Prerequisites
- C++17 compiler (GCC 9+ or Clang 10+)
- CMake 3.16+
- OpenSSL 1.1.1+
- Berkeley DB 4.8+
- Boost 1.70+
- Qt 5.9+ (for GUI)

#### Linux/macOS
```bash
git clone https://github.com/nex002255002255-arch/Poysa.git
cd Poysa
./autogen.sh
./configure
make -j$(nproc)
sudo make install
```

#### Windows
```bash
git clone https://github.com/nex002255002255-arch/Poysa.git
cd Poysa
mkdir build && cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
```

### Running a Node

```bash
# Start mainnet node
poysad --datadir=/path/to/datadir

# Start testnet node
poysad --testnet --datadir=/path/to/datadir

# Start regtest node
poysad --regtest --datadir=/path/to/datadir
```

### RPC Commands

```bash
# Get blockchain info
poysa-cli getblockchaininfo

# Get wallet info
poysa-cli getwalletinfo

# Get new address
poysa-cli getnewaddress

# Send transaction
poysa-cli sendtoaddress <address> <amount>
```

## Architecture

### Blockchain Layer
- Genesis block with hardcoded parameters
- Block validation and chain verification
- UTXO database (LevelDB backend)
- Mempool for pending transactions
- Difficulty adjustment (retargeting every 2016 blocks)

### Network Layer
- Bitcoin protocol implementation
- P2P message handling (version, ping, addr, inv, getdata, etc.)
- Connection management and peer discovery
- DNS seeding
- UPnP/NAT-PMP support

### Wallet Layer
- HD wallet derivation (BIP32)
- Mnemonic seed generation (BIP39)
- Address generation and management
- Transaction signing and creation
- UTXO selection and coin control

### Consensus Layer
- Proof of Work verification
- Block header validation
- Transaction script validation (Script interpreter)
- Difficulty calculation and retargeting

### RPC/API Layer
- JSON-RPC 2.0 protocol
- Authentication and access control
- 100+ RPC commands
- WebSocket support for real-time updates

## Directory Structure

```
src/
├── blockchain/
│   ├── block.h/cpp          # Block structure and validation
│   ├── chain.h/cpp          # Blockchain management
│   ├── chainparams.h/cpp    # Network parameters
│   ├── txdb.h/cpp           # Transaction database
│   └── utxo.h/cpp           # UTXO set management
├── consensus/
│   ��── pow.h/cpp            # Proof of Work logic
│   ├── params.h             # Consensus parameters
│   └── validation.h/cpp     # Block/transaction validation
├── crypto/
│   ├── hash.h/cpp           # SHA-256, RIPEMD-160
│   ├── ecdsa.h/cpp          # ECDSA signing
│   ├── bip32.h/cpp          # BIP32 key derivation
│   └── script.h/cpp         # Script interpreter
├── net/
│   ├── net.h/cpp            # Network core
│   ├── protocol.h/cpp       # Bitcoin protocol messages
│   ├── peer.h/cpp           # Peer management
│   └── dnsseed.h/cpp        # DNS seed functionality
├── wallet/
│   ├── wallet.h/cpp         # Wallet core
│   ├── keystore.h/cpp       # Key storage
│   ├── transaction.h/cpp    # Transaction creation
│   └── address.h/cpp        # Address generation
├── rpc/
│   ├── server.h/cpp         # RPC server
│   ├── protocol.h/cpp       # JSON-RPC protocol
│   └── handlers.h/cpp       # RPC command handlers
├── cli/
│   ├── poysad.cpp           # Daemon implementation
│   ├── poysa-cli.cpp        # CLI client
│   ├── poysa-tx.cpp         # Transaction utility
│   └── poysa-wallet.cpp     # Wallet utility
├── gui/
│   ├── main.cpp             # Qt application entry
│   ├── mainwindow.h/cpp     # Main window
│   ├── walletview.h/cpp     # Wallet UI
│   ├── transactionview.h/cpp # Transaction display
│   └── addressbook.h/cpp    # Address book
└── util/
    ├── util.h/cpp           # Utility functions
    ├── logging.h/cpp        # Logging system
    ├── config.h/cpp         # Configuration handling
    └── strencodings.h/cpp   # String encodings
```

## License

This project is licensed under the MIT License - see LICENSE file for details.

## Support

- **Documentation**: https://github.com/nex002255002255-arch/Poysa/wiki
- **Issues**: https://github.com/nex002255002255-arch/Poysa/issues
- **Discussions**: https://github.com/nex002255002255-arch/Poysa/discussions

---

**Status**: Production Development 🚀
