// INFERRED: no class header was supplied, so the function is declared on a raw `self` pointer
// with the member offsets taken from the disassembly. Callees use the fn_<addr> convention.

struct Heartbeat {
    float time; // INFERRED: first pushed-last value = accumulated time
    float step; // INFERRED: second value = the incoming step argument
};

// Notifier<RunService, Heartbeat>::raise (this = self + 0x150)
extern "C" void __fastcall fn_005549e0(void* notifier, int unusedEdx, Heartbeat hb);
// SignalDescriptor::findSignalInstance (this = descriptor at 0x973bb8, arg = signal source at self + 0x14)
extern "C" void* __fastcall fn_0056b620(void* descriptor, int unusedEdx, const void* source);
// signal2<void, float, float>::operator() (this = signalInstance + 0x10)
// INFERRED: the first stack argument is a pointer to the caller's step argument (edx also holds it).
extern "C" void __fastcall fn_00556eb0(void* signal, int unusedEdx, const float* p, float a, float b);

extern "C" void __fastcall fn_005571b0(char* self, int unusedEdx, float step)
{
    double& total = *(double*)(self + 0x1b8);
    total += step;

    Heartbeat hb;
    hb.time = (float)total;
    hb.step = step;
    fn_005549e0(self + 0x150, 0, hb);

    void* inst = fn_0056b620((void*)0x973bb8, 0, self + 0x14);
    if (inst)
        fn_00556eb0((char*)inst + 0x10, 0, &step, step, step);
}

// 00557330 boost::call_once (boost 1.34 win32 once, named-mutex variant)
#include <windows.h>
#include <sstream>

namespace boost {

// INFERRED: signature from mangled name ?call_once@boost@@YAXP6AXXZAAJ@Z
void call_once(void (__cdecl* func)(void), long& flag)
{
    if (InterlockedCompareExchange(&flag, 1, 1) == 0) {
        std::ostringstream strm;
        strm << "2AC1A572DB6944B0A65C38C4140AF2F4" << std::hex << GetCurrentProcessId() << (const void*)&flag;
        HANDLE mutex = CreateMutexA(0, 0, strm.str().c_str());
        WaitForSingleObject(mutex, INFINITE);
        try {
            if (InterlockedCompareExchange(&flag, 1, 1) == 0) {
                func();
                InterlockedExchange(&flag, 1);
            }
        } catch (...) {
            ReleaseMutex(mutex);
            CloseHandle(mutex);
            throw;
        }
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
}

}

// 00652310 ?_Buynode@?$_Tree@V?$_Tmap_traits@PAVTeam@RBX@@V?$map@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "v8datamodel/Team.h"
#include "util/Object.h"

template class std::_Tree<std::_Tmap_traits<RBX::Team *,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> > >,std::less<RBX::Team *>,std::allocator<std::pair<RBX::Team * const,std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> > > > >,0> >;

// 00597f30: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/TextureId.h"
#include "reflection/reflection.h"
#include "util/Name.h"

namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<TextureId>::setVariant(DescribedBase* instance, const Value& value) const
{
	getset->setValue(instance, value.get<TextureId>());
}

}
}

// INFERRED: RBX::Reflection::Value::sub_00584750 (placeholder name for 00584750 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <G3D/CoordinateFrame.h>
#include "reflection/type.h"
#include "AppUnit49C_2008/Streaming2008.h"

RBX::Reflection::Value& RBX::Reflection::Value::sub_00584750(const G3D::CoordinateFrame& cf)
{
	_type = &Type::singleton<G3D::CoordinateFrame>();
	value = cf;
	return *this;
}

// 005aa860: explicit instantiation of the class the body at 005aa860 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/Color3.h>
#include "lua/LuaBridge.h"
#include <g3d/color3.h>
#include "LuaBridge2008/LuaInstanceBridge2008.h"

template class RBX::Lua::Bridge<G3D::Color3, true>;
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005aabf0: explicit instantiation of the class the body at 005aabf0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "LuaBridge2008/LuaEnumBridge2008.h"

template class RBX::Lua::Bridge<RBX::Lua::AllEnumDescriptorsPtr, true>;
template bool RBX::Lua::Bridge<RBX::Lua::AllEnumDescriptorsPtr, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005aacc0: explicit instantiation of the class the body at 005aacc0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Lua::Bridge<RBX::Lua::EnumDescriptorPtr, true>;
template bool RBX::Lua::Bridge<RBX::Lua::EnumDescriptorPtr, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005aade0: explicit instantiation of the class the body at 005aade0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/signal.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
