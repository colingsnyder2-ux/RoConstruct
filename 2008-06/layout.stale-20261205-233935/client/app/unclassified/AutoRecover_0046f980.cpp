// =============================================================================
// AutoRecover_0046f980.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0046f980.cpp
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

#include <string>
#include <stdlib.h>

// INFERRED: checked string iterator (_Mycont at +0, _Ptr at +4); -4 marks an unchecked iterator
struct StrIter {
    const std::string* cont;
    const char* ptr;
};

struct StrAccess : std::string {
    const char* myptr() const { return _Myptr(); }
};

extern "C" StrIter* __fastcall fn_0046f980(StrIter* self, int unusedEdx)
{
    if (self->cont != (const std::string*)-4) {
        if (self->cont == 0)
            _invalid_parameter_noinfo();
        if (!(self->ptr < static_cast<const StrAccess*>(self->cont)->myptr() + self->cont->size()))
            _invalid_parameter_noinfo();
    }
    ++self->ptr;
    return self;
}
