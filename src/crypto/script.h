#ifndef POYSA_CRYPTO_SCRIPT_H
#define POYSA_CRYPTO_SCRIPT_H

#include <vector>
#include <string>
#include <cstdint>
#include "hash.h"

enum class OpCode : uint8_t {
    OP_0 = 0x00,
    OP_DUP = 0x76,
    OP_HASH160 = 0xa9,
    OP_EQUALVERIFY = 0x88,
    OP_CHECKSIG = 0xac,
    OP_EQUAL = 0x87,
    OP_IF = 0x63,
    OP_ELSE = 0x67,
    OP_ENDIF = 0x68,
};

class CScript {
private:
    std::vector<uint8_t> script;

public:
    CScript() = default;
    CScript(const std::vector<uint8_t>& data) : script(data) {}
    
    void Push(const std::vector<uint8_t>& data);
    void PushOpCode(OpCode op);
    
    // Standard script types
    static CScript CreateP2PKH(const uint160& pubkeyHash);
    static CScript CreateP2SH(const uint160& scriptHash);
    static CScript CreateP2PK(const std::vector<uint8_t>& pubkey);
    
    const std::vector<uint8_t>& GetData() const { return script; }
    std::string ToString() const;
};

#endif // POYSA_CRYPTO_SCRIPT_H
