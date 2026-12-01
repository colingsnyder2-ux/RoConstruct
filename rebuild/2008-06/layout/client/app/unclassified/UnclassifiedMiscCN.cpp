#include <new>
#include <vector>
#include <boost/shared_ptr.hpp>

namespace RBX {
class Instance;
}

typedef std::vector< boost::shared_ptr<RBX::Instance> > InstanceVector;

// INFERRED: this is the copy constructor of std::vector<boost::shared_ptr<RBX::Instance>>
// (proxy alloc, _Allocate, _Uninit_copy, with a try/catch that calls _Tidy).
extern "C" InstanceVector* __fastcall fn_005acb00(InstanceVector* self, int unusedEdx, const InstanceVector* other)
{
    return new (self) InstanceVector(*other);
}

#include <exception>

// INFERRED: derived std::exception subclass with no extra members; its dtor sets the vtable and tail-jumps to ~exception.
struct DerivedException : public std::exception {
    virtual ~DerivedException() {}
};

extern "C" void __fastcall fn_00568410(DerivedException* self, int unusedEdx)
{
    self->DerivedException::~DerivedException();
}

// 004a2030 ??$getset@P8Instance@RBX@@BE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ@?$PropDescripto: explicit template instantiation (generic_templates.py, member form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "reflection/property.h"
#include "util/Object.h"

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::GetSet> RBX::Reflection::PropDescriptor<RBX::Instance,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::getset<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > (__thiscall RBX::Instance::*)(void)const >(std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__thiscall RBX::Instance::*)(void)const ,int);

// INFERRED: file-local layout; offsets taken from the disassembly (multiple-inheritance vptrs at 0, 0x20, 0x10c).
struct Local_0043d6c0 {
    char pad[0x130];
    int field130;
    int field134;
    int field138;
};

extern "C" void __fastcall fn_0043c020(Local_0043d6c0* self, int unusedEdx, int a, int b);

extern "C" Local_0043d6c0* __fastcall fn_0043d6c0(Local_0043d6c0* self, int unusedEdx, int a, int b) {
    // edx passed through untouched: the original callee is plain __thiscall, so no edx setup is emitted.
    fn_0043c020(self, unusedEdx, a, b);
    self->field138 = 0;
    self->field134 = 0;
    self->field130 = 0;
    *(int*)self = 0x81497c;
    *(int*)((char*)self + 0x20) = 0x81491c;
    *(int*)((char*)self + 0x10c) = 0x814914;
    return self;
}

// INFERRED: sign(v) is 1 / -1 / 0; the constant at 0x81c3b8 is taken as -1.0f.
// INFERRED: signature (float* out, const float* in, int n) from the cdecl stack args.
static inline float signOf(float v)
{
    return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f);
}

extern "C" float* fn_004672e0(float* out, const float* in, int n)
{
    out[0] = in[0];
    out[1] = in[1];
    out[0] += signOf(in[0]) * (float)n;
    out[1] += signOf(in[1]) * (float)n;
    return out;
}

// INFERRED: object with a vtable; slot 5 (+0x14) is a bool(int key) query (e.g. isKeyDown).
struct KeyQuery {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool isKeyDown(int key);
};

extern "C" bool __fastcall fn_004674a0(KeyQuery* self, int unusedEdx)
{
    return self->isKeyDown(0x77) || self->isKeyDown(0x73) ||
           self->isKeyDown(0x61) || self->isKeyDown(0x64) ||
           self->isKeyDown(0x111) || self->isKeyDown(0x112) ||
           self->isKeyDown(0x114) || self->isKeyDown(0x113);
}

#include "selection-iterators/v8datamodel/Selection.h"

namespace RBX {

// INFERRED: the target is the compiler-generated thunk
// Selection::`vector deleting destructor'`adjustor{20}' (sub ecx,14h; jmp).
// Defining the destructor out of line in this unit makes the compiler emit
// the vftable and the thunk. This assumes the header declares the destructor
// without an inline body.
Selection::~Selection()
{
}

}
