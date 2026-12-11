// =============================================================================
// AutoRecover_0049eef0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0049eef0.cpp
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

// INFERRED: the body at 0x49eef0 only runs the Network::Peer base constructor and stores vtable
extern "C" void __fastcall fn_004b4640(void* self); // RBX::Network::Peer::Peer()

struct Local_0049eef0;

extern "C" Local_0049eef0* __fastcall fn_0049eef0(Local_0049eef0* self, int unusedEdx)
{
    char* p = (char*)self;
    fn_004b4640(self);
    *(void**)(p + 0x00) = (void*)0x822e44;
    *(void**)(p + 0x10) = (void*)0x822e38;
    *(void**)(p + 0x14) = (void*)0x822e30;
    *(void**)(p + 0x20) = (void*)0x822e28;
    *(void**)(p + 0x24) = (void*)0x822e18;
    *(void**)(p + 0x44) = (void*)0x822e08;
    *(void**)(p + 0x64) = (void*)0x822df8;
    *(void**)(p + 0x84) = (void*)0x822de8;
    *(void**)(p + 0xa4) = (void*)0x822dd8;
    *(void**)(p + 0xc4) = (void*)0x822dc8;
    *(void**)(p + 0x130) = (void*)0x822d98;
    *(void**)(p + 0x134) = (void*)0x822d8c;
    return self;
}
