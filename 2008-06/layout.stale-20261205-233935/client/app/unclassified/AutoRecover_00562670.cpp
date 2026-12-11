// =============================================================================
// AutoRecover_00562670.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00562670.cpp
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

// INFERRED: layout from disassembly (string at 0, int at 0x1c).
struct ContentId {
    std::string id;
    int type;
};

struct CachedContent {
    int pad0;
    int pad1;
    std::string data; // +8
};

struct ContentProvider;

extern "C" CachedContent* __fastcall fn_00561980(ContentProvider* self, int unusedEdx, ContentId id, int a, const void* b);
extern "C" bool __fastcall fn_0055bb50(const ContentId* self, int unusedEdx);
extern "C" bool __fastcall fn_0055f7b0(ContentProvider* self, int unusedEdx, const char* url);
extern "C" bool __fastcall fn_00560200(ContentProvider* self, int unusedEdx, CachedContent* c);

extern "C" void __fastcall fn_00562670(ContentProvider* self, int unusedEdx, const ContentId* id, int* result, std::string* out)
{
    CachedContent* c = fn_00561980(self, 0, *id, 1, 0);
    if (!c) {
        if (fn_0055bb50(id, 0) && !fn_0055f7b0(self, 0, id->id.c_str())) {
            *result = 0;
            return;
        }
        *result = 2;
        return;
    }
    if (!fn_00560200(self, 0, c)) {
        *result = 2;
        return;
    }
    *out = c->data;
    *result = 1;
}
