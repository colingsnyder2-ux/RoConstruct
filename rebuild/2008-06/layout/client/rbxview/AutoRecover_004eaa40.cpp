// =============================================================================
// AutoRecover_004eaa40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/AutoRecover_004eaa40.cpp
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

// INFERRED: layout is a boost::signals slot: shared_ptr<slot_base::data_t> at +0/+4,
// followed by the stored function object at +8 (built by fn_004ea380).
#include <new>
#include <boost/signals/slot.hpp>
struct SlotArg {
    int first;
    int second;
};

struct SlotData; // boost::signals::detail::slot_base::data_t

struct SlotObject {
    SlotData* px;   // shared_ptr::px
    void*     pn;   // shared_ptr::pn
    // function object starts at +8
    char      func[1];
};

extern "C" int  __fastcall fn_004ea380(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
// shared_ptr<data_t>::reset(data_t*)

extern "C" SlotObject* __fastcall fn_004eaa40(SlotObject* self, int unusedEdx, SlotArg* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004ea380(self->func, 0, arg->first, arg->second, 0);

    void* mem = (void*)::operator new(0x28);
    void* data = 0;
    if (mem) {
        ::new (mem) boost::signals::detail::slot_base::data_t;
        data = mem;
    }
    ((boost::shared_ptr<boost::signals::detail::slot_base::data_t>*)self)->reset((boost::signals::detail::slot_base::data_t*)(data));
    fn_00595840(self, 0);
    return self;
}
