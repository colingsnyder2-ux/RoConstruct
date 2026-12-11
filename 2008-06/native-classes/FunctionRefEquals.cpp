// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/luafunction-threadref
// RBX::Lua::FunctionRef::operator== : the 2008-06 exe has NO out-of-line definition (no ??8 registry entry; FunctionRef fns are
// 00594400 ctor / 00594470 dtor / 005944e0 copy ctor), and no vtable for Reflection::TypedPropertyDescriptor<FunctionRef> (only its
// type descriptor at 00959850 exists, no COL), so the only user, TypedPropertyDescriptor<FunctionRef>::equalValues from the layout
// ScriptContext obj, is dead code absent from the original. INFERRED: inline-equivalent compare (same thread state and function id).
#include "script/ThreadRef.h"
namespace RBX { namespace Lua {
bool FunctionRef::operator==(const FunctionRef& other) const
{
    return thread() == other.thread() && functionId == other.functionId;
}
} }
