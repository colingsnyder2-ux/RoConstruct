// =============================================================================
// AutoRecover_004d7a80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004d7a80.cpp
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

// INFERRED: fn_006a0920 is an allocator (operator new style); only the size is pushed.
extern "C" void* fn_006a0920(int size);
extern "C" void* __fastcall fn_004d7a10(void* self, int unusedEdx, int a1);

// INFERRED: the code does `new T(this + 8)`, where T is a 0x28-byte object, and returns null if allocation fails.
extern "C" void* __fastcall fn_004d7a80(char* self, int unusedEdx)
{
    void* mem = fn_006a0920(0x28);
    if (mem)
    {
        return fn_004d7a10(mem, 0, (int)(self + 8));
    }
    return 0;
}
