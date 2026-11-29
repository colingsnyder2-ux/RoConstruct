// =============================================================================
// AutoRecover_00583850.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00583850.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: This is the compiler-generated `adjustor{20}` thunk for the vector

// INFERRED: primary vector deleting destructor, modelled with the same
// convention so the call can become a tail call.
extern "C" void* __cdecl fn_005837e0(void* self, unsigned int flags);

// INFERRED: named target expressed with the fixed fn_<address> convention,
// because an `adjustor{20}` thunk has no definable C++ member name.
extern "C" void* __cdecl fn_00583850(void* self, unsigned int flags)
{
    // sub ecx, 0x14 ; jmp 0x5837e0
    return fn_005837e0((void*)((char*)self - 0x14), flags);
}
