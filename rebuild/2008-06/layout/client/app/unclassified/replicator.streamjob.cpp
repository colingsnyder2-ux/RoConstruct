// =============================================================================
// AutoRecover_005c3ab0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005c3ab0.cpp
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

#include <string>

// INFERRED: the owning class is unknown, so this local layout only keeps the member
// offsets the disassembly touches (vtable slots up to 0xc4, plus 0x130 and 0x134).
struct ScriptLikeObject {
    void* storage[0x130 / 4];
    void* member130;
    void* member134;
};

// INFERRED: the original stores the addresses of vtables (secondary base vtables).
extern "C" char g_00838c04[];
extern "C" char g_00838bf8[];
extern "C" char g_00838bf0[];
extern "C" char g_00838be8[];
extern "C" char g_00838bd8[];
extern "C" char g_00838bc8[];
extern "C" char g_00838bb8[];
extern "C" char g_00838ba8[];
extern "C" char g_00838b98[];
extern "C" char g_00838b88[];

// INFERRED: neither callee writes edx in the original, so declare one-arg __fastcall.
extern "C" void __fastcall fn_005c3960(void* self);
extern "C" void __fastcall fn_0055af90(void* self, const std::string& value);

extern "C" ScriptLikeObject* __fastcall fn_005c3ab0(ScriptLikeObject* self, int unusedEdx)
{
    fn_005c3960(self);

    self->storage[0x00 / 4] = g_00838c04;
    self->storage[0x10 / 4] = g_00838bf8;
    self->storage[0x14 / 4] = g_00838bf0;
    self->storage[0x20 / 4] = g_00838be8;
    self->storage[0x24 / 4] = g_00838bd8;
    self->storage[0x44 / 4] = g_00838bc8;
    self->storage[0x64 / 4] = g_00838bb8;
    self->storage[0x84 / 4] = g_00838ba8;
    self->storage[0xa4 / 4] = g_00838b98;
    self->storage[0xc4 / 4] = g_00838b88;
    self->member130 = 0;
    // INFERRED: EH cleanup state slot; the original zeroes it between the two members.
    volatile int state = 0;
    self->member134 = 0;

    {
        std::string name("Value");
        fn_0055af90(self, name);
    }
    return self;
}
