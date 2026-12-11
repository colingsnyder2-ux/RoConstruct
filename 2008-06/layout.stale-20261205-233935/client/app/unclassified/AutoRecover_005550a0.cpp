// =============================================================================
// AutoRecover_005550a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005550a0.cpp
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

#include <set>

// Boost mutex lock helpers (private members called directly in the original).
extern "C" void __fastcall fn_00594ce0(void* mtx, int unusedEdx); // boost::mutex::do_lock
extern "C" void __fastcall fn_00594d00(void* mtx, int unusedEdx); // boost::mutex::do_unlock

// INFERRED: listener objects with a vtable; slot 1 takes a double.
struct StepListener
{
    virtual void slot0();
    virtual void step(double t);
};

// INFERRED: layout of the owning object; only the touched members are modelled.
struct StepOwner
{
    char pad0[0x280];
    char mutex[8];                       // boost::mutex at +0x280
    std::set<StepListener*> listeners;   // container at +0x288
};

namespace {
struct ScopedLock
{
    void* m;
    explicit ScopedLock(void* mtx) : m(mtx) { fn_00594ce0(m, 0); }
    ~ScopedLock() { fn_00594d00(m, 0); }
};
}

extern "C" void __fastcall fn_005550a0(StepOwner* self, int unusedEdx, double t)
{
    ScopedLock lock(self->mutex);
    for (std::set<StepListener*>::const_iterator it = self->listeners.begin();
         it != self->listeners.end(); ++it)
    {
        (*it)->step(t);
    }
}
