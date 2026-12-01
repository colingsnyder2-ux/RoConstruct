// =============================================================================
// AutoRecover_00552e60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552e60.cpp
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

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: no class header was found. The object has a data pointer at +0xC,
// and 0x546320 (labelled ConvexBody::getPolygonCount) is likely an identical
// size() routine folded together with it.
struct ElemContainer {
    int pad0;
    int pad1;
    int pad2;
    unsigned* first; // +0xC
};

extern "C" unsigned __fastcall fn_00546320(ElemContainer* self, int unusedEdx);

// INFERRED: this looks like a checked vector<T>::operator[] returning &first[index] for a 4-byte element.
extern "C" unsigned* __fastcall fn_00552e60(ElemContainer* self, int unusedEdx, unsigned index)
{
    if (!(index < fn_00546320(self, 0)))
        _invalid_parameter_noinfo();
    return self->first + index;
}
