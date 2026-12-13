// =============================================================================
// AutoRecover_004dbaa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AutoRecover_004dbaa0.cpp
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

// INFERRED: boost::signals slot-like object: shared_ptr<data_t> at +0, sub-object at +8.
#include <new>
#include <boost/signals/slot.hpp>
struct SlotObj {
    void* px;
    void* pn;
};

extern "C" int __fastcall fn_004db9e0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" SlotObj* __fastcall fn_004dbaa0(SlotObj* self, int unusedEdx, int* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004db9e0((char*)self + 8, 0, arg[0], arg[1], 0);
    void* d = (void*)::operator new(0x28);
    if (d)
        ::new (d) boost::signals::detail::slot_base::data_t;
    ((boost::shared_ptr<boost::signals::detail::slot_base::data_t>*)self)->reset((boost::signals::detail::slot_base::data_t*)(d));
    fn_00595840(self, 0);
    return self;
}
