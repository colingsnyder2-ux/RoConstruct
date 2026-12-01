#include <stddef.h>
#include <new>

// INFERRED: fn_006a0920 is the CRT allocator (operator new); the disassembly pushes one
// argument (0x28) and pops 4 bytes afterwards, so it is declared with a single parameter.
extern "C" void* fn_006a0920(size_t size);

// INFERRED: layout stand-in for any::holder<boost::function<void(shared_ptr<Instance>)>>,
// size 0x28. Its copy constructor is the real __thiscall helper at 0x004b1dc0
// (sets the vptr and copies the function). It is declared as a constructor so the
// compiler emits a true __thiscall call (no edx setup).
// NOTE: the constructor's symbol is not fn_004b1dc0; it is declared here only so the
// call is a real __thiscall.
struct HolderFn
{
    char data[0x28];
    static void* operator new(size_t) { return fn_006a0920(0x28); }
    // INFERRED: the unwind path of the new-expression frees through the normal operator delete.
    static void operator delete(void* p) { ::operator delete(p); }
    HolderFn(const void* value);
};

// any::holder<function<...>>::clone() const  { return new holder(held); }
extern "C" HolderFn* __fastcall fn_004b1e30(HolderFn* self, int unusedEdx)
{
    return new HolderFn((const char*)self + 8);
}

#include <stdlib.h>

// INFERRED: stand-in for RBX::Reflection::SignalDesc<RBX::RunService, void(float)>.
// Its constructor is a __thiscall member, so ecx = object and edx is never loaded.
struct SignalDescStub {
    // ??0?$SignalDesc@VRunService@RBX@@$$A6AXM@Z@Reflection@RBX@@QAE@PBD0@Z (0x0041bd20)
    void ctor(const char* name, const char* arg);
};

// INFERRED: global object at 0x96ce90
extern SignalDescStub g_0096ce90;

// INFERRED: compiler-generated atexit destructor stub for the global above
extern "C" void fn_007fa760();

extern "C" void fn_007eef20()
{
    g_0096ce90.ctor("DocumentComplete", "url");
    atexit(fn_007fa760);
}

// 00419fe0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('assign', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,DHTMLWindow>,boost::_bi::list1<boost::_bi::value<boost::shared_ptr<DHTMLWindow> > > > F;
template void boost::function0<void, std::allocator<boost::function_base> >::assign_to<F>(const F&);

// 0041c3e0: explicit instantiation of the class the body at 0041c3e0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/reflection.h"
#include "reflection/Metadata.h"

template class RBX::Reflection::BoundFuncDesc<class DHTMLWindow,void __cdecl(void),0>;
