// =============================================================================
// AutoRecover_0077d650.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0077d650.cpp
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

// INFERRED: 0x6f6b90 is called cdecl (caller pops with "pop ecx"), so it is
// really the statically linked CRT free(), not StripMnemonics as the comment says.
extern "C" void fn_006f6b90(void* p);

namespace G3D
{

// INFERRED: minimal local declaration; the real class has more virtual members.
class MemoryManager {
public:
    virtual void free(void* ptr);
};

// Vendor implementation: ::free(ptr).
void MemoryManager::free(void* ptr)
{
    fn_006f6b90(ptr);
}

} // namespace G3D

// INFERRED: the target is unnamed, so it is also exported under the fixed
// fn_<address> convention. It is a thiscall that ignores ecx and pops one
// stack argument, which has the same bytes as a __stdcall with one argument.
extern "C" void __stdcall fn_0077d650(void* ptr)
{
    fn_006f6b90(ptr);
}
