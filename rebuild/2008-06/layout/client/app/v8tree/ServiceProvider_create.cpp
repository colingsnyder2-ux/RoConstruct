// =============================================================================
// AutoRecover_00492e00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00492e00.cpp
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

// INFERRED: Src/Dst are opaque polymorphic types; real names unknown (TDs 0x92907c / 0x92e15c).
// Src has a parent pointer at +0x104 (vptr + 0x100 bytes of unknown members).
struct Dst;
struct Src {
    virtual ~Src() {}
    char pad[0x100];
    Src* parent; // +0x104
};
struct Dst : Src {
};

namespace RBX
{
class RunService;
class ServiceProvider {
public:
    template<class T> T* create() const;
};
template<> RunService* ServiceProvider::create<RunService>() const;
}
// ServiceProvider::create<RunService>() const @0x4530f0 (identity registry, body-exact)

// INFERRED: cdecl; walks the parent chain to the first Dst ancestor-or-self, then tail-calls fn_004530f0.
extern "C" void* fn_00492e00(Src* node)
{
    for (; node; node = node->parent) {
        Dst* d = dynamic_cast<Dst*>(node);
        if (d)
            return reinterpret_cast<RBX::ServiceProvider*>(d)->create<RBX::RunService>();
    }
    return 0;
}
