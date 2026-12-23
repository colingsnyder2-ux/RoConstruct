// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the object is a boost::signals slot-like wrapper: [0]/[4] hold a
// shared_ptr<data_t>, and the 16-byte functor lives at +8.

struct Func16 {
    int a, b, c, d;
};

struct SlotObj {
    void* px;          // shared_ptr<data_t>::px
    void* pn;          // shared_ptr<data_t>::pn
    int   functor[4];  // function object at +8
};

extern "C" int  __fastcall fn_004e9fa0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
extern "C" void* __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" void  __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotObj* __fastcall fn_004ea490(SlotObj* self, int unusedEdx, const Func16* arg)
{
    self->px = 0;
    self->pn = 0;

    Func16 f = *arg;
    fn_004e9fa0(&self->functor[0], 0, f.a, f.b, f.c, f.d, 0);

    void* mem = (void*)::operator new(0x28);
    void* data = 0;
    if (mem)
        data = fn_0041ad40(mem, 0);
    fn_0041b0f0(self, 0, data);

    fn_00595840(self, 0);
    return self;
}

// 004eaa40: boost machinery instantiated for the functor whose typeid the binary names here
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewNew/PartChunk.h"
#include "reflection/property.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::Texture,RBX::Reflection::PropertyDescriptor const *>,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::Texture *>,boost::arg<1> > > F;
template boost::slot<boost::function<void (RBX::Reflection::PropertyDescriptor const *), std::allocator<void> > >::slot(const F&);
