// =============================================================================
// AutoRecover_005cbf50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005cbf50.cpp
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

// INFERRED: type descriptors at 0x92907c (source) and 0x949680 (target) are unnamed RTTI data.
extern "C" char fn_005cbf50_srcType;
extern "C" char fn_005cbf50_dstType;
extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

// INFERRED: object with a parent pointer at +0x104.
struct Node {
    char pad[0x104];
    Node* parent;
};

// Walks the parent chain and returns the first ancestor that dynamic_casts to the target type, else null.
extern "C" void* __fastcall fn_005cbf50(Node* self, int unusedEdx)
{
    Node* n = self->parent;
    while (n) {
        void* r = __RTDynamicCast(n, 0, &fn_005cbf50_srcType, &fn_005cbf50_dstType, 0);
        if (r)
            return r;
        n = n->parent;
    }
    return 0;
}
