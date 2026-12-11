// =============================================================================
// AutoRecover_004299c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004299c0.cpp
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

struct StrVecRaw {
    void** proxy;
    int    pad4;   // INFERRED: unused by target
    char   alloc[4];
    char*  first;
    char*  last;
    char*  end;
};

// INFERRED: empty iterator/allocator tag structs passed by value, as in std::_Uninit_copy.
struct Tag {};

extern "C" void* fn_006a0920(int size) throw(...);
extern "C" bool __fastcall fn_00428e50(StrVecRaw* self, int unusedEdx, int count) throw(...);
extern "C" void __fastcall fn_004077d0(StrVecRaw* self) throw(...);
extern "C" char* fn_0048b720(char* first, char* last, char* dest, void* alloc, Tag t1, Tag t2) throw(...);
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

extern "C" StrVecRaw* __fastcall fn_004299c0(StrVecRaw* self, int unusedEdx, StrVecRaw* other)
{
    void** p = (void**)fn_006a0920(4);
    self->proxy = p ? (*p = self, p) : 0;
    try {
        int junk;
        if (fn_00428e50(self, junk, (int)(other->last - other->first) / 28)) {
            char* lastp = other->last;
            if (other->first > lastp)
                _invalid_parameter_noinfo();
            char* firstp = other->first;
            if (firstp > other->last)
                _invalid_parameter_noinfo();
            Tag t;
            self->last = fn_0048b720(firstp, lastp, self->first, self->alloc, t, t);
        }
    } catch (...) {
        fn_004077d0(self);
        throw;
    }
    return self;
}
