#include "script.h"
#include "../util/util.h"

void CScript::Push(const std::vector<uint8_t>& data) {
    if (data.size() <= 75) {
        script.push_back((uint8_t)data.size());
    } else if (data.size() <= 0xff) {
        script.push_back(0x4c);
        script.push_back((uint8_t)data.size());
    } else if (data.size() <= 0xffff) {
        script.push_back(0x4d);
        script.push_back((uint8_t)(data.size() & 0xff));
        script.push_back((uint8_t)((data.size() >> 8) & 0xff));
    }
    script.insert(script.end(), data.begin(), data.end());
}

void CScript::PushOpCode(OpCode op) {
    script.push_back((uint8_t)op);
}

CScript CScript::CreateP2PKH(const uint160& pubkeyHash) {
    CScript script;
    script.PushOpCode(OpCode::OP_DUP);
    script.PushOpCode(OpCode::OP_HASH160);
    script.Push(std::vector<uint8_t>(pubkeyHash.begin(), pubkeyHash.end()));
    script.PushOpCode(OpCode::OP_EQUALVERIFY);
    script.PushOpCode(OpCode::OP_CHECKSIG);
    return script;
}

CScript CScript::CreateP2SH(const uint160& scriptHash) {
    CScript script;
    script.PushOpCode(OpCode::OP_HASH160);
    script.Push(std::vector<uint8_t>(scriptHash.begin(), scriptHash.end()));
    script.PushOpCode(OpCode::OP_EQUAL);
    return script;
}

CScript CScript::CreateP2PK(const std::vector<uint8_t>& pubkey) {
    CScript script;
    script.Push(pubkey);
    script.PushOpCode(OpCode::OP_CHECKSIG);
    return script;
}

std::string CScript::ToString() const {
    return poysa::HexStr(script);
}
