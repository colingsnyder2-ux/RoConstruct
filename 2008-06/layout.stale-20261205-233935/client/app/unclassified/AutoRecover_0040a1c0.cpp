// =============================================================================
// AutoRecover_0040a1c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0040a1c0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <exception>
#include <string>
#include <boost/shared_ptr.hpp>

namespace RBX
{
// INFERRED: minimal local declaration; matches mangled names in the disassembly comments
// INFERRED: exe ?print@StandardOut@RBX@@QAAXW4MessageType@2@PBDZZ: MessageType is RBX-scope, not nested
enum MessageType { MESSAGE_OUTPUT, MESSAGE_INFO, MESSAGE_WARNING, MESSAGE_ERROR };
class StandardOut {
public:
    static boost::shared_ptr<StandardOut> singleton();
    void print(MessageType type, const char* fmt, ...);
};
}

// INFERRED: two-dword by-value argument pair
struct EventArgs {
    int a;
    int b;
};

struct EventTarget;

// INFERRED: arg3 has a vtable whose slot 0 takes (adjusted this, EventArgs by value)
struct EventSlot {
    virtual void invoke(EventTarget* target, EventArgs args) = 0;
};

// INFERRED: this is a secondary base at offset 0xc4 of the owner; null-preserving adjust
extern "C" void __fastcall fn_0040a1c0(char* self, int unusedEdx, int arg1, int arg2, EventSlot* slot)
{
    EventTarget* target = self ? (EventTarget*)(self - 0xc4) : 0;
    EventArgs args;
    args.a = arg1;
    args.b = arg2;
    try {
        slot->invoke(target, args);
    } catch (std::exception& e) {
        std::string msg(e.what());
        boost::shared_ptr<RBX::StandardOut> out = RBX::StandardOut::singleton();
        out->print(RBX::MESSAGE_WARNING, "Exception caught in onEvent. %s", msg.c_str());
    }
}
