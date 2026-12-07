// =============================================================================
// AutoRecover_004de250.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004de250.cpp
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

struct Vec3 { float x, y, z; };

// INFERRED: layout of an MSVC9 std::vector<Ogre::Vector3>: +0 unknown (passed to the insert helper), +8 allocator, +0xc first, +0x10 last, +0x14 end of storage.
struct Vec3Vector {
    int field0;
    int field4;
    char alloc;
    char pad[3];
    Vec3* first;
    Vec3* last;
    Vec3* end;
};

extern "C" void fn_004dca70(Vec3* dest, int count, const Vec3* val, void* alloc, const Vec3* valty, int tag);
extern "C" int __fastcall fn_004de100(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// CRT import (called via the IAT, as in the binary at 004de250).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

extern "C" void __fastcall fn_004de250(Vec3Vector* self, int unusedEdx, const Vec3* val)
{
    Vec3* first = self->first;
    Vec3* last = self->last;
    unsigned cap = first ? (unsigned)(self->end - first) : 0;
    if ((unsigned)(last - first) < cap) {
        fn_004dca70(last, 1, val, &self->alloc, val, 0);
        self->last = last + 1;
        return;
    }
    if (first > last)
        _invalid_parameter_noinfo();
    int tmp[2];
    fn_004de100(self, 0, (int)tmp, self->field0, (int)last, (int)val);
}
