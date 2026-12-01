// =============================================================================
// AutoRecover_0049d480.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0049d480.cpp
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

#include <new>
#include <stdexcept>
#include <string>
#include <boost/shared_ptr.hpp>

// INFERRED: no native headers were shown, so every type here is a file-local
// stand-in and every callee is an fn_<addr> extern. Layout follows the disassembly.
struct Local_0049d480_Player;
struct Local_0049d480_Impersonator { void* a; void* prev; };

struct Local_0049d480_World {
    char pad[0x1a0];
    Local_0049d480_Player* localPlayer;               // +0x1a0
    boost::detail::shared_count localPlayerCount;     // +0x1a4
};

extern "C" {
void __fastcall fn_00409d50(void* self, int unusedEdx, const std::string* msg); // runtime_error ctor
void __fastcall fn_0042bc10(Local_0049d480_Impersonator* self, int unusedEdx, int identity);
boost::shared_ptr<Local_0049d480_Player>* __cdecl fn_004093b0(Local_0049d480_Impersonator* ret);
void* __cdecl fn_0042bbb0();
void* __fastcall fn_005a7570(void* tss, int unusedEdx);
void __fastcall fn_005a76b0(void* tss, int unusedEdx, void* p);
void __fastcall fn_005a6ff0(void* tss, int unusedEdx, void* p);
void __fastcall fn_00494830(Local_0049d480_Player* self, int unusedEdx, int userId);
void __fastcall fn_0055a8f0(Local_0049d480_Player* self, int unusedEdx, void* parent);
void __fastcall fn_0040db00(void* self, int unusedEdx, const void* desc);
void __fastcall fn_00496e20(void* notifier, int unusedEdx, bool autoJoin);
}

extern "C" boost::shared_ptr<Local_0049d480_Player>* __fastcall
fn_0049d480(Local_0049d480_World* self, int unusedEdx,
            boost::shared_ptr<Local_0049d480_Player>* out, int userId)
{
    if (self->localPlayer)
        throw std::runtime_error("Local player already exists");

    Local_0049d480_Impersonator imp;
    // INFERRED: pass the incoming EDX through so no dummy-argument setup is emitted.
    fn_0042bc10(&imp, unusedEdx, 6);

    boost::shared_ptr<Local_0049d480_Player>* p = fn_004093b0(&imp);
    self->localPlayer = p->get();
    // INFERRED: shared_ptr layout is px at +0, shared_count at +4 (boost 1.34).
    self->localPlayerCount =
        *reinterpret_cast<boost::detail::shared_count*>(reinterpret_cast<char*>(p) + 4);

    // inlined ~Impersonator: restore previous security context
    void* tss = fn_0042bbb0();
    void* cur = fn_005a7570(tss, unusedEdx);
    if (cur != imp.prev) {
        fn_005a76b0(tss, unusedEdx, imp.prev);
        if (cur)
            fn_005a6ff0(tss, unusedEdx, cur);
    }

    fn_00494830(self->localPlayer, unusedEdx, userId);
    fn_0055a8f0(self->localPlayer, unusedEdx, self);
    fn_0040db00(self, unusedEdx, 0);

    bool joined = false;
    if (self->localPlayer)
        joined = false; // INFERRED: virtual query on the player, result passed to raise
    fn_00496e20((char*)self + 0x150, unusedEdx, joined);

    new (out) boost::shared_ptr<Local_0049d480_Player>(
        *(boost::shared_ptr<Local_0049d480_Player>*)&self->localPlayer);
    return out;
}
