// 004dbaa0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewG3D2008/ViewG3D2008.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::ViewG3D,bool>,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewG3D *>,boost::arg<1> > > F;
template boost::slot<boost::function<void (bool), std::allocator<void> > >::slot(const F&);

extern "C" char g_00826be0[];   // INFERRED: unnamed global at 0x00826be0 in the original
struct Local_004d8700 {
    int f(int a, int b, int c);
};

// INFERRED: convertToValue(const std::string&, CoordinateFrame&) takes a single stack arg here (pointer to the 2-dword local)
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004d8700* __fastcall fn_004d8700(Local_004d8700* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826be0);
        return self;
    }
    *(int*)self = 0;
    return self;
}

extern "C" char g_00826be8[];   // INFERRED: unnamed global at 0x00826be8 in the original
// INFERRED: the callee takes (const std::string&, CoordinateFrame&) style args; modeled as the analog's
// pointer-to-local with the two string-ish dwords stored in the local, matching the verified analog.
struct Local_004d8760 {
    int f(int a, int b, int c);
};

extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004d8760* __fastcall fn_004d8760(Local_004d8760* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826be8);
        return self;
    }
    *(int*)self = 0;
    return self;
}

// INFERRED: the original defines a static SignalDesc in RunStateOwner.cpp.
// A header for this template is not available, so a minimal local declaration is used.
// Its constructor is emitted at 0x556960 and the destructor at 0x7fc810 (the atexit handler).

namespace RBX {
class RunService;
namespace Reflection {
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg0);
    ~SignalDesc();
};
}

// INFERRED: the object lives at 0x973b40 as a static of type SignalDesc<RunService, void(float)>
static Reflection::SignalDesc<RunService, void(float)> event_Heartbeat("Heartbeat", "interval");
}

#include <stdlib.h>

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct T;
typedef T* E;

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: layout of the checked std::vector<T*> (secure-SCL iterators hold container ptr + element ptr)
struct VecLayout {
    VecLayout* cont;   // +0x00 : container proxy / self reference used by checked iterators
    int pad[2];        // +0x04
    E* first;          // +0x0c
    E* last;           // +0x10
};

struct IterLayout {
    VecLayout* cont;
    E* ptr;
};

// INFERRED: std::vector<T*>::insert(const_iterator where, const value_type& val)
// returning an 8-byte checked iterator through a hidden return pointer; the
// inner insert(where, 1, val) (_Insert_n) is the out-of-line fn_004c7a90.
extern "C" IterLayout* __fastcall fn_00679120(VecLayout* self, int unusedEdx,
                                              IterLayout* ret,
                                              VecLayout* whereCont,
                                              E* wherePtr,
                                              const E* val)
{
    E* first = self->first;
    E* last = self->last;
    int off;
    if ((((char*)last - (char*)first) & 0xfffffffc) == 0) {
        off = 0;
    } else {
        if (first > last)
            _invalid_parameter_noinfo();
        if (!whereCont || whereCont != self->cont)
            _invalid_parameter_noinfo();
        off = (int)((char*)wherePtr - (char*)first) >> 2;
    }

    fn_004c7a90(self, 0, (int)whereCont, (int)wherePtr, 1, (int)val);

    E* nfirst = self->first;
    if (nfirst > self->last)
        _invalid_parameter_noinfo();
    VecLayout* cont = self->cont;
    VecLayout* c = cont;
    if (!c)
        _invalid_parameter_noinfo();
    E* p = nfirst + off;
    if (p > c->last || p < (c ? c->first : ((VecLayout*)0)->first))
        _invalid_parameter_noinfo();

    ret->ptr = p;
    ret->cont = cont;
    return ret;
}

// INFERRED: this is an MSVC 2008 std::_Sort introsort loop on 4-byte elements.
// The disassembly pushes 3 args and pops them with add esp,0xc, so it is plain cdecl.

struct SortPair {
    int* first;
    int* second;
};

// _Unguarded_partition(pair* out, first, last)
extern "C" int fn_006789e0(SortPair* out, int* first, int* last);
// _Insertion_sort-like helper (first, last, 0)
extern "C" int fn_00678950(int* first, int* last, int zero);
// make_heap-like helper (first, last, 0, 0)
extern "C" int fn_00678910(int* first, int* last, int a3, int a4);
// sort_heap-like helper (first, last)
extern "C" int fn_00678d70(int* first, int* last);

extern "C" void fn_006791e0(int* first, int* last, int ideal)
{
    while ((last - first) > 32)
    {
        if (ideal <= 0)
        {
            if ((last - first) > 1)
                fn_00678910(first, last, 0, 0);
            fn_00678d70(first, last);
            return;
        }

        SortPair mid;
        fn_006789e0(&mid, first, last);

        ideal /= 2;
        ideal += ideal / 2;

        if ((mid.first - first) < (last - mid.second))
        {
            fn_006791e0(first, mid.first, ideal);
            first = mid.second;
        }
        else
        {
            fn_006791e0(mid.second, last, ideal);
            last = mid.first;
        }
    }

    if ((last - first) > 1)
        fn_00678950(first, last, 0);
}

extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5);
extern "C" int __fastcall fn_006790b0(void* self, int unusedEdx, int a1, int a2);

struct Node {
    Node* owner;
};

struct Obj {
    Node* node;
};

// INFERRED: __thiscall ctor, one stack arg forwarded to fn_006790b0 with a 0.0f float; node alloc size 4 with back pointer
extern "C" Obj* __fastcall fn_006798b0(Obj* self, int unusedEdx, int arg1)
{
    Node* n = (Node*)fn_006a0920(4, 0, 0, 0, 0);
    if (n)
        n->owner = (Node*)self;
    self->node = n;
    float zero = 0.0f;
    fn_006790b0(self, 0, arg1, (int)&zero);
    return self;
}
