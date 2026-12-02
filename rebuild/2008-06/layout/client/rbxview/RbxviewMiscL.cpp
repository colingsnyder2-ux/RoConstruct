// =============================================================================
// RbxviewMiscL.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/RbxviewMiscL.cpp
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

// 004ea9a0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewNew/PartChunk.h"
#include "v8tree/Instance.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::Texture,boost::shared_ptr<RBX::Instance> >,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::Texture *>,boost::arg<1> > > F;
template boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);

// INFERRED: layout is a boost::signals slot: shared_ptr<slot_base::data_t> at +0/+4,
// followed by the stored function object at +8 (built by fn_004ea380).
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
extern "C" int  fn_006a0920(int a1);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
extern "C" void __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" void __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotObject* __fastcall fn_004eaa40(SlotObject* self, int unusedEdx, SlotArg* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004ea380(self->func, 0, arg->first, arg->second, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem) {
        fn_0041ad40(mem, 0);
        data = mem;
    }
    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}
