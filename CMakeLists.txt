cmake_minimum_required(VERSION 3.16)
project(Poysa VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find required packages
find_package(OpenSSL REQUIRED)
find_package(Boost REQUIRED COMPONENTS system thread)
find_package(BerkeleyDB REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)
include_directories(${OPENSSL_INCLUDE_DIR})
include_directories(${Boost_INCLUDE_DIR})
include_directories(${BerkeleyDB_INCLUDE_DIR})

# Source files
set(POYSA_CORE_SOURCES
    src/blockchain/block.cpp
    src/blockchain/chain.cpp
    src/blockchain/chainparams.cpp
    src/consensus/validation.cpp
    src/consensus/pow.cpp
    src/crypto/hash.cpp
    src/crypto/ecdsa.cpp
    src/crypto/bip32.cpp
    src/crypto/script.cpp
    src/net/net.cpp
    src/net/protocol.cpp
    src/net/peer.cpp
    src/wallet/wallet.cpp
    src/wallet/keystore.cpp
    src/wallet/address.cpp
    src/wallet/transaction.cpp
    src/rpc/server.cpp
    src/rpc/protocol.cpp
    src/rpc/handlers.cpp
    src/util/util.cpp
    src/util/config.cpp
    src/util/logging.cpp
)

# Core library
add_library(poysa_core ${POYSA_CORE_SOURCES})
target_link_libraries(poysa_core
    PRIVATE
    OpenSSL::Crypto
    OpenSSL::SSL
    Boost::system
    Boost::thread
    ${BerkeleyDB_LIBRARIES}
)

# Daemon executable
add_executable(poysad src/cli/poysad.cpp)
target_link_libraries(poysad PRIVATE poysa_core)

# CLI executable
add_executable(poysa-cli src/cli/poysa-cli.cpp)
target_link_libraries(poysa-cli PRIVATE poysa_core)

# Transaction utility
add_executable(poysa-tx src/cli/poysa-tx.cpp)
target_link_libraries(poysa-tx PRIVATE poysa_core)

# Wallet utility
add_executable(poysa-wallet src/cli/poysa-wallet.cpp)
target_link_libraries(poysa-wallet PRIVATE poysa_core)

# Optional: GUI (Qt)
option(BUILD_GUI "Build GUI wallet" ON)
if(BUILD_GUI)
    find_package(Qt5 COMPONENTS Core Gui Widgets REQUIRED)
    add_executable(poysa-qt
        src/gui/main.cpp
        src/gui/mainwindow.cpp
        src/gui/walletview.cpp
        src/gui/transactionview.cpp
        src/gui/addressbook.cpp
    )
    target_link_libraries(poysa-qt PRIVATE
        poysa_core
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
    )
endif()

# Testing
enable_testing()
add_subdirectory(test)

# Installation
install(TARGETS poysad poysa-cli poysa-tx poysa-wallet
    RUNTIME DESTINATION bin
)
