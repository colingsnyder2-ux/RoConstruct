#include <new>
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>

// INFERRED: boost::any_cast<shared_ptr<T> >(any&) returning by value through a hidden
// first argument.  C linkage cannot return a C++ class, so the hidden out pointer is explicit.
struct InferredHeld;
typedef boost::shared_ptr<InferredHeld> Shared_0061f730;

extern "C" void fn_0061f730(Shared_0061f730* out, boost::any* operand)
{
    Shared_0061f730* held = boost::any_cast<Shared_0061f730>(operand);
    if (!held)
        boost::throw_exception(boost::bad_any_cast());
    new (out) Shared_0061f730(*held);
}

// 005aa660: explicit instantiation of the class the body at 005aa660 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "lua/LuaBridge.h"
#include <boost/signals/connection.hpp>
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

template class RBX::Lua::Bridge<boost::signals::connection, true>;
template bool RBX::Lua::Bridge<boost::signals::connection, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005aad90: explicit instantiation of the class the body at 005aad90 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);

namespace Wml {
template <class Real> class ConvexHull2 {
public:
    struct SortedVertex {
        bool operator!=(const SortedVertex& rhs) const;
    };
};

// INFERRED: operator!= is !(*this == rhs); fn_00540ed0 is operator==.
template <>
bool ConvexHull2<float>::SortedVertex::operator!=(const SortedVertex& rhs) const
{
    return !(fn_00540ed0((void*)this, 0, (int)&rhs) & 0xFF);
}
}

struct Fn541090Self {
    int field0;
    int field4; // INFERRED: only member touched, cleared at +4
};

extern "C" void __fastcall fn_00541090(Fn541090Self* self, int unusedEdx)
{
    // INFERRED: the original has a never-taken `xor eax,eax; jne self` loop
    // (likely an assert/debug stub). Not reproduced here.
    self->field4 = 0;
}

struct TreeSelf;
struct TreeOut;

// INFERRED: types opaque; names from callee conventions in the disassembly.
extern "C" void* __fastcall fn_00543580(TreeSelf* self, int unusedEdx, TreeSelf* arg1, int arg2);
extern "C" void __fastcall fn_0054e320(TreeOut* self, int unusedEdx, void* arg1);

extern "C" TreeOut* __fastcall fn_00541c70(TreeSelf* self, int unusedEdx, TreeOut* out, int key)
{
    fn_0054e320(out, 0, fn_00543580(self, 0, self, key));
    return out;
}

// INFERRED: takes one int argument and returns it plus 0x15 (cdecl)
extern "C" int fn_00541d90(int value)
{
    return value + 0x15;
}

// INFERRED: returns arg + 8 (cdecl, pointer-offset accessor); argument type unknown.
extern "C" char* fn_00541da0(char* self)
{
    return self + 8;
}
