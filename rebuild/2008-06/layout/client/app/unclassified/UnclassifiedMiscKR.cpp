// =============================================================================
// AutoRecover_00679120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00679120.cpp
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

#include <stdlib.h>

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct T;
typedef T* E;

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: layout of the checked std::vector<T*> (secure-SCL iterators hold container ptr + element ptr)
struct VecLayout {
    VecLayout* cont;   // +0x00 : container proxy / self reference used by checked iterators
    int pad[2];        // +0x04
    E* first;          // +0x0c
    E* last;           // +0x10
};

struct IterLayout {
    VecLayout* cont;
    E* ptr;
};

// INFERRED: std::vector<T*>::insert(const_iterator where, const value_type& val)
// returning an 8-byte checked iterator through a hidden return pointer; the
// inner insert(where, 1, val) (_Insert_n) is the out-of-line fn_004c7a90.
extern "C" IterLayout* __fastcall fn_00679120(VecLayout* self, int unusedEdx,
                                              IterLayout* ret,
                                              VecLayout* whereCont,
                                              E* wherePtr,
                                              const E* val)
{
    E* first = self->first;
    E* last = self->last;
    int off;
    if ((((char*)last - (char*)first) & 0xfffffffc) == 0) {
        off = 0;
    } else {
        if (first > last)
            _invalid_parameter_noinfo();
        if (!whereCont || whereCont != self->cont)
            _invalid_parameter_noinfo();
        off = (int)((char*)wherePtr - (char*)first) >> 2;
    }

    fn_004c7a90(self, 0, (int)whereCont, (int)wherePtr, 1, (int)val);

    E* nfirst = self->first;
    if (nfirst > self->last)
        _invalid_parameter_noinfo();
    VecLayout* cont = self->cont;
    VecLayout* c = cont;
    if (!c)
        _invalid_parameter_noinfo();
    E* p = nfirst + off;
    if (p > c->last || p < (c ? c->first : ((VecLayout*)0)->first))
        _invalid_parameter_noinfo();

    ret->ptr = p;
    ret->cont = cont;
    return ret;
}
