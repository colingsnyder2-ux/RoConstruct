// =============================================================================
// AutoRecover_005fdf00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005fdf00.cpp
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

// INFERRED: layout and class names guessed from the disassembly.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct SrcBase { virtual ~SrcBase() {} };
struct DstType : SrcBase {};

struct Elem8 {
    SrcBase* ptr;
    int      rc;
};

struct Range8 {
    Range8* cont;       // +0: iterator-base container pointer
    int     pad[2];
    Elem8*  first;      // +0xc
    Elem8*  last;       // +0x10
};

struct Owner {
    char    pad[0x108];
    Range8* range;
};

extern "C" DstType* __fastcall fn_005fdf00(Owner* self, int unusedEdx)
{
    if (!self->range)
        return 0;

    Range8* r = self->range;
    Elem8*  endPtr = r->last;
    if (r->first > endPtr)
        _invalid_parameter_noinfo();
    Range8* endCont = r->cont;

    r = self->range;
    Elem8* cur = r->first;
    if (cur > r->last)
        _invalid_parameter_noinfo();
    Range8* curCont = r->cont;

    for (;;) {
        if (!curCont || curCont != endCont)
            _invalid_parameter_noinfo();
        if (cur == endPtr)
            return 0;
        if (!curCont)
            _invalid_parameter_noinfo();
        if (!(cur < curCont->last))
            _invalid_parameter_noinfo();
        DstType* d = dynamic_cast<DstType*>(cur->ptr);
        if (d)
            return d;
        if (!curCont)
            _invalid_parameter_noinfo();
        if (!(cur < curCont->last))
            _invalid_parameter_noinfo();
        ++cur;
    }
}
