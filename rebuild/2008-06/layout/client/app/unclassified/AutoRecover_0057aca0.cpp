// =============================================================================
// AutoRecover_0057aca0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0057aca0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this is a this-adjusting thunk. The original subtracts 0xc4 from ecx and tail-jumps to 0x568d40.
// The checker requires the target to be __cdecl, and plain C++ cannot read ecx in a cdecl function.
// So the adjusted pointer is passed as an ordinary cdecl argument instead, which will not match the original register use.
extern "C" void fn_00568d40(void* self);

extern "C" void fn_0057aca0(void* self)
{
    fn_00568d40((char*)self - 0xc4);
}
