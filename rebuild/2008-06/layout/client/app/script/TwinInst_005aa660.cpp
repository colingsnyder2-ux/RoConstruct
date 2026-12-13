// 005aa660: explicit instantiation of the class the body at 005aa660 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "lua/LuaBridge.h"
#include <boost/signals/connection.hpp>
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

template class RBX::Lua::Bridge<boost::signals::connection, true>;
template bool RBX::Lua::Bridge<boost::signals::connection, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005aad90: explicit instantiation of the class the body at 005aad90 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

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

// INFERRED: the call site pushes one argument and cleans it with "add esp, 4",
// so the callee behaves as a cdecl function taking one argument. This differs
// from the 3-stack-arg __thiscall declaration given in the prompt.
extern "C" int fn_0054c640(void* a1);

extern "C" int __fastcall fn_005423f0(void* self, int unusedEdx)
{
    // INFERRED: the field at +0x18 is a pointer; its real type is unknown.
    void* field = *(void**)((char*)self + 0x18);
    return fn_0054c640(field);
}

#include <stdlib.h>

// INFERRED: the CRT header did not declare this, so declare it as a dllimport (the call goes through an IAT slot).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator++ (element size 0x28).
// Layout: [0] = container pointer, [4] = current element pointer.
struct FnCont_00542930 {
    int pad[4];
    char* endPtr; // +0x10
};

struct FnIter_00542930 {
    void* cont;
    char* ptr;
};

// INFERRED: the call-site pushes no stack args, so the declared stack params are dropped.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" FnCont_00542930* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" FnIter_00542930* __fastcall fn_00542930(FnIter_00542930* self, int unusedEdx)
{
    if (!fn_00402410(self, 0)) {
        _invalid_parameter_noinfo();
    }
    if (!(self->ptr < fn_00402400(self, 0)->endPtr)) {
        _invalid_parameter_noinfo();
    }
    self->ptr += 0x28;
    return self;
}

// INFERRED: the function takes one int-sized argument and returns it plus 0x1d (cdecl).
extern "C" int fn_00542e00(int value)
{
    return value + 0x1d;
}

// INFERRED: takes a pointer argument and returns it offset by 0x14 bytes (cdecl).
extern "C" char* fn_00543630(char* base)
{
    return base + 0x14;
}

// INFERRED: the target takes one pointer argument and returns the address
// of the member at offset 0xc. The real types are unknown, so it is typed
// as a byte pointer.
extern "C" char* fn_00543640(char* self)
{
    return self + 0xc;
}
