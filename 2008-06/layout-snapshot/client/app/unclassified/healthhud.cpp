// =============================================================================
// AutoRecover_00656640.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00656640.cpp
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

// INFERRED: the real class names are unknown. These local stand-ins give a
struct InstanceBase {
    virtual ~InstanceBase() {}
    char pad[0x100];
    InstanceBase* parent; // +0x104
};

struct TargetType : public InstanceBase {
    virtual void anchor() {}
};

// thiscall helper at 0x452b40, declared per the fixed convention.
// INFERRED: the return type is a pointer-sized value.
extern "C" void* __fastcall fn_00452b40(TargetType* self, int unusedEdx);

// Walks up the parent chain and calls fn_00452b40 on the first ancestor
// that is a TargetType (tail call). Returns null if none is found.
extern "C" void* fn_00656640(InstanceBase* node)
{
    while (node) {
        TargetType* t = dynamic_cast<TargetType*>(node);
        if (t)
            return fn_00452b40(t, 0);
        node = node->parent;
    }
    return 0;
}
