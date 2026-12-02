// =============================================================================
// RbxviewMiscG.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/RbxviewMiscG.cpp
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

// 004ea540: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewNew/PartChunk.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,RBX::ViewNew::PartChunk>,boost::_bi::list1<boost::_bi::value<RBX::ViewNew::PartChunk *> > > F;
template boost::slot<boost::function<void (), std::allocator<void> > >::slot(const F&);

// INFERRED: layout of a boost::signals slot: shared_ptr<data_t> at +0 (px, pn),
// followed by the stored function object at +8.
struct SlotFunctionArg {
    int first;   // [arg + 0]
    int second;  // [arg + 4]
};

struct SlotObject {
    void* px;   // +0
    void* pn;   // +4
    // +8: function object, constructed by fn_004e9e80
};

extern "C" int __fastcall fn_004e9e80(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
// data_t::data_t()  (boost::signals::detail::slot_base::data_t)
extern "C" int __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" int __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" SlotObject* __fastcall fn_004ea720(SlotObject* self, int unusedEdx, SlotFunctionArg* arg)
{
    self->px = 0;
    self->pn = 0;

    fn_004e9e80((char*)self + 8, 0, arg->first, arg->second, 0);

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
