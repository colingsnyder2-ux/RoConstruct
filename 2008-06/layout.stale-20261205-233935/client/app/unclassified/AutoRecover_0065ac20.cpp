// =============================================================================
// AutoRecover_0065ac20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0065ac20.cpp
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

// INFERRED: this is std::vector<pod8>::_Ufill(E* dest, size_t count, const E& val),
// which returns dest + count. The class name is not known, so self is a void*.
// INFERRED: the disassembly pushes only 6 args (add esp,0x18), so this
// declaration has 6 params. The convention and name are unchanged.
// INFERRED: the 5th argument is a pointer-sized struct passed by value, and the
// 6th is an empty tag struct passed by value.

struct E { int v[2]; };
struct Tag { };
struct PtrWrap { const E* p; };

extern "C" int fn_0067ca20(E* dest, unsigned int count, const E* val, void* alloc, PtrWrap val2, Tag tag);

extern "C" E* __fastcall fn_0065ac20(void* self, int unusedEdx, E* dest, unsigned int count, const E& val)
{
    PtrWrap w;
    w.p = &val;
    fn_0067ca20(dest, count, &val, (char*)self + 8, w, Tag());
    return dest + count;
}
