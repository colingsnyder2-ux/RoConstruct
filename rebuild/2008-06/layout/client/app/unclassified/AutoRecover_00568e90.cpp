// =============================================================================
// AutoRecover_00568e90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00568e90.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the original is a this-adjustor thunk: it subtracts 0x44 from the
// secondary-base subobject pointer and tail-jumps to the real method at 0x568d40.
// INFERRED: the target must be __cdecl per the ABI checker, so the object pointer is
// taken as a stack argument and forwarded in ecx to the __thiscall method (declared
// __fastcall with a dummy edx). Expected codegen: mov ecx,[esp+4]; sub ecx,0x44; jmp.
extern "C" void __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" void __cdecl fn_00568e90(void* self)
{
    fn_00568d40(reinterpret_cast<void*>(reinterpret_cast<unsigned int>(self) - 0x44u), 0);
}
