#include "util/NativeContentProvider.h"
#include "script/ScriptContext.h"
#include "lauxlib.h"
#include "script/ScriptEvent.h"
#include "util/RunStateOwner.h"
#include "util/StandardOut.h"

namespace RBX {
namespace Lua {
const char* safe_lua_tostring(lua_State* thread, int index)
{
    const char* value = lua_tolstring(thread, index, 0);
    if (!value) {
        std::string message("String expected");
        throw std::runtime_error(message);
    }
    return value;
}
}

inline ScriptContext& ScriptContext::getContext(lua_State* thread)
{
    lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
    lua_gettable(thread, LUA_GLOBALSINDEX);
    ScriptContext* context = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
    lua_pop(thread, 1);
    return *context;
}

// 005a92d0: global 'time' (openState 005aefa0). getContext inlined (lightuserdata 0x43, LUA_GLOBALSINDEX gettable,
// touserdata -1, settop -2), then lua_pushnumber of runService (+0x1a0) gameTime (+0x1b8).
int ScriptContext::time(lua_State* L)
{
    lua_pushnumber(L, getContext(L).runService->gameTime());
    return 1;
}

// security/SecurityContext.h declares Context::identity public: the target reads it directly (mov ecx,[eax] after
// current() 00493760).
// 005add30: global 'printidentity' (openState 005aefa0). lua_isstring(L, -1) (00611eb0) selects
// "%s %d" (008346e0) with lua_tostring(L, -1), else "Current identity is %d" (008346c8); both MESSAGE_OUTPUT with
// Security::Context::current() 00493760 identity (+0).
int ScriptContext::printidentity(lua_State* L)
{
    if (lua_isstring(L, -1))
        StandardOut::singleton()->print(MESSAGE_OUTPUT, "%s %d", lua_tostring(L, -1), Security::Context::current().identity);
    else
        StandardOut::singleton()->print(MESSAGE_OUTPUT, "Current identity is %d", Security::Context::current().identity);
    return 0;
}

int ScriptContext::loadfile(lua_State* thread)
{
    Security::Context::current().requirePermission(Security::Administrator, "loadfile");
    ContentId id(Lua::safe_lua_tostring(thread, -1));
    const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
    int results;
    if (luaL_loadfile(thread, file.c_str()) == 0) results = 1;
    else {
        lua_pushnil(thread);
        lua_insert(thread, -2);
        results = 2;
    }
    return results;
}

int ScriptContext::dofile(lua_State* thread)
{
    Security::Context::current().requirePermission(Security::Administrator, "dofile");
    const char* path = luaL_optstring(thread, 1, 0);
    int top = lua_gettop(thread);
    ContentId id(path);
    const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
    if (luaL_loadfile(thread, file.c_str()) != 0) lua_error(thread);
    lua_call(thread, 0, LUA_MULTRET);
    return lua_gettop(thread) - top;
}

// Near miss in the batch 42 scratch measurement: the timeout check
// matches once exeState is read as volatile (the target loads it with mov/test; exeState is shared with the watchdog
// through InterlockedExchange 005ab66b), the rest differs only in register allocation (thread in ebx, the lua_resume
// result kept in ebp; the candidate spills it).
// 005ae0d0: donor ScriptContext::resume(thread, narg) with the 2008 timeout check inside the impersonator scope:
// exeState (+0x1c8) set and Security::Context::current() identity GameScript (2) -> std::runtime_error("Game script
// timout") 008346a8; lua_resume 00622400; Yield queues the thread on yieldEvent (+0x1a8, queueWaiter 006217d0) unless
// RobloxExtraSpace yieldCaptured (L-0xc, +8); errors go to reportError 005ac610.
ScriptContext::Result ScriptContext::resume(lua_State* thread, int narg)
{
    int n;
    {
        ScriptImpersonator impersonate(thread);
        if (exeState)
        {
            if (Security::Context::current().identity == Security::GameScript)
                throw std::runtime_error("Game script timout");
        }
        n = lua_resume(thread, narg);
    }

    switch (n)
    {
        case 0:
            return Success;

        case 1:
            if (!RobloxExtraSpace::get(thread)->yieldCaptured)
                yieldEvent->queueWaiter(thread);

            return Yield;

        default:
            reportError(thread);
            return Error;
    }
}
}

// 005a9120 ?getThreadCount@ScriptContext@RBX@@QBEIXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
unsigned int RBX::ScriptContext::getThreadCount() const
{
    void* p = globalState;
    if (p != 0) {
        return **(int**)((char*)p - 0xc);
    }
    return 0;
}

// 005aed40: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

void ScriptContext::call(const Lua::FunctionRef& f, boost::function1<unsigned int, lua_State*, std::allocator<boost::function_base> > pushArguments, boost::function2<void, lua_State*, unsigned int, std::allocator<boost::function_base> > readResults)
{
	if (f.empty())
		throw std::runtime_error("Cannot call a nil function");
	Lua::lua_pushfunction(f.thread(), f);
	resume(f.thread(), pushArguments, readResults);
}

}

// 2008-06 native RBX::ScriptContext::addScript 005b06c0 (script/ScriptContext.cpp unit, inactive).
// Identity: decorated name ?addScript@ScriptContext@RBX@@QAEXPAVScript@2@@Z in work/2008-06/identity-registry.json
// (identity-closure); the body calls std::set<Script*>::insert on this+0x15c (scripts; COMDAT-folded with the
// set<PartInstance*> insert 005e8c40), reads Script::disabled at script+0x158, builds shared_from(script) (folded
// 00618a40) and calls startScript 005affa0 (ScriptContextRecovery_005affa0.cpp). Caller: Workspace script
// registration (AppUnit5A0_2008Workspace.cpp context->addScript). Body follows the donor tools/rbxgs
// script/ScriptContext.cpp.
#include "script/Script.h"

using namespace RBX;

// 005b06c0
void ScriptContext::addScript(Script* script)
{
	if (scripts.insert(script).second == true)
	{
		if (!script->isDisabled())
			startScript(shared_from(script));
	}
}

// 2008-06 native RBX::ScriptContext::startScript 005affa0 (donor tools/rbxgs script/ScriptContext.cpp shape).
#include "LuaBridge2008/LuaBridge2008.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include "script/ThreadRef.h"
#include "util/standardout.h"
#include "lua/lua.hpp"
#include "lualib.h"
#include <stdexcept>
#include <G3D/format.h>

using namespace RBX;

void ScriptContext::startScript(boost::shared_ptr<Script> script)
{
	if (scriptsDisabled)
	{
		pendingScripts.push_back(script);
		return;
	}

	boost::shared_ptr<const std::string> code = script->requestCode();

	if (!code)
	{
		pendingScripts.push_back(script);
		return;
	}

	openState();
	lua_State* thread = lua_newthread(globalState);

	if (!thread)
	{
		throw std::runtime_error(G3D::format("Unable to create a new thread for %s", script->getName().c_str()));
	}

	Lua::ScopedPopper popper(globalState, 1);

	// INFERRED: the target inlines ScriptContext::sandboxThread here
	lua_newtable(thread);
	lua_newtable(thread);
	lua_pushliteral(thread, "__index");
	lua_pushvalue(thread, LUA_GLOBALSINDEX);
	lua_settable(thread, -3);
	lua_setmetatable(thread, -2);
	lua_replace(thread, LUA_GLOBALSINDEX);
	setThreadIdentity(thread, Security::GameScript);

	script->assoc.get<Lua::ThreadRef::NodePtr>() = Lua::ThreadRef::Node::create(thread);

	Lua::ObjectBridge::push(thread, script);
	lua_setfield(thread, LUA_GLOBALSINDEX, "script");

	std::string name = std::string("=") + script->getFullName();

	int loadResult = luaL_loadbuffer(thread, code->c_str(), code->length(), name.c_str());
	if (loadResult)
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, Lua::tostringOrEmpty(thread, -1));
		lua_pop(thread, 1);
	}
	else
	{
		resume(thread, 0);
	}

	lua_settop(thread, 0);
}

// 2008-06 script/ScriptContext.cpp reflection static: dynamic initializer 007f4f50.  Name and arguments from the 2007
// donor script/ScriptContext.cpp; the 2008 initializer pushes "ScriptsDisabled", "State", +0x1ac, 005b06a0, flags 1.
#include "reflection/reflection.h"

namespace RBX {
	Reflection::BoundProp<bool, true> ScriptContext::propScriptsDisabled("ScriptsDisabled", "State", &ScriptContext::scriptsDisabled, &ScriptContext::onChangedScriptEnabled, Reflection::PropertyDescriptor::UI);   // 00976b7c
}

#include <boost/date_time/posix_time/posix_time.hpp>

RBX::ScriptContext::ScriptContext()
    : globalState(NULL), scripts(std::less<Script*>()),
      nextPendingScripts(boost::posix_time::second_clock::local_time()),
      scriptsDisabled(false), exeTime0(0), exeTime1(0), exeState(0)
{
    setName("Script Context");
}
RBX::ScriptContext::~ScriptContext() {}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::date_time::counted_time_rep<boost::posix_time::millisec_posix_time_system_config>;
template class boost::scoped_ptr<RBX::Lua::YieldingThreads>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Script *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::shared_ptr<RBX::Script> > >;
template class std::_Tree<std::_Tset_traits<RBX::Script *,std::less<RBX::Script *>,std::allocator<RBX::Script *>,0> >;
template class std::_Vector_val<RBX::Lua::YieldingThreads::WaitingThread,std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >;
template class std::allocator<RBX::Script *>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<RBX::Script *,std::less<RBX::Script *>,std::allocator<RBX::Script *>,0> >::_Node *>;

namespace RBX {
int ScriptContext::stats(lua_State* L)
{
    Security::Context::current().requirePermission((Security::Permissions)1, "Stats");
    lua_pushlightuserdata(L, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
    lua_gettable(L, LUA_GLOBALSINDEX);
    Instance* instance = (Instance*)lua_touserdata(L, -1);
    lua_pop(L, 1);
    Lua::SharedPtrBridge<Reflection::DescribedBase>::push(L, shared_from(ServiceProvider::create<Stats::StatsService>(instance)));
    return 1;
}
}

// INFERRED: sub_005a88d0 (placeholder name for 005a88d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Instance>& sub_005a88d0(lua_State* L, unsigned int index)
{
	return Lua::Bridge<boost::shared_ptr<Instance>, true>::getObject(L, index);
}

}

// 005aba10: real name from the identity registry; body byte-proved against the native headers (named lane)

struct S;

int __cdecl invoke(S* s, int x)
{
	return (*reinterpret_cast<int (__cdecl **)(int)>(s))(x);
}

// Inactive 2008-06 native recovery: RBX::Lua instance bridge (ObjectBridge).
// Body shapes follow the donor reconstruction; counted rows are proven by tests/record_native_lua_bridge2008.py.
// NATIVE_LUABRIDGE_PENDING guards code that needs declarations the shared native headers lack
// (RBX::Instances / Instance::setParent2 in v8tree/Instance.h, and the donor LuaArguments.h that needs Instances).
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#ifdef NATIVE_LUABRIDGE_PENDING
#include "script/LuaArguments.h"
#endif
#include "util/Sound.h"
#include "util/TextureId.h"
#include "v8tree/Instance.h"
#ifdef NATIVE_LUABRIDGE_PENDING
#include "v8datamodel/DataModel.h"
#include "gui/Gui.h"
#include "v8datamodel/Stats.h"
#include "security/SecurityContext.h"
#endif
#include "G3D/format.h"
#include "G3D/Vector3.h"


using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;
using namespace RBX::Soundscape;

// 00443530 ?equalValues@?$TypedPropertyDescriptor@H@Reflection@RBX@@UBE_NPBVDescribedBase@23@0@Z: the target reads a
// first ([esp+4] before [esp+8]); the in-class property.h body (getValue(b) == getValue(a)) reads b first. Specialized
// before the `template class TypedPropertyDescriptor<int>` instantiation below (inline, like the header body), as
// AppUnit480_2008Player.cpp does for BrickColor.
template<>
inline bool RBX::Reflection::TypedPropertyDescriptor<int>::equalValues(
	const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

void RBX::Lua::newweaktable(lua_State* L, const char* mode)
{
    lua_newtable(L);
    lua_pushvalue(L, -1);
    lua_setmetatable(L, -2);
    lua_pushliteral(L, "__mode");
    lua_pushstring(L, mode);
    lua_settable(L, -3);
}

// 0061a5f0 / 0061bcb0: LuaArguments size() / get(int, Value&) (vtable 00844174 slots 0 / 1).
size_t LuaArguments2008::size() const
{
    return lua_gettop(L) - 1;
}

void LuaArguments2008::get(int index, Reflection::Value& value) const
{
    get(L, index + offset, value, true);
}

const luaL_Reg ObjectBridge::classLibrary[] = 
{
    {"new", ObjectBridge::newInstance},
    {NULL, NULL}
};

// 0061a400 ?setEnumItem@EnumPropertyDescriptor@Reflection@RBX@@QBE_NPAVDescribedBase@23@ABVItem@EnumDescriptor@23@@Z
// Declared in reflection/property.h, defined in no other native file. Called by assignLuaValue (call 0061b6f5).
// Compares item.owner (+8) with this->enumDescriptor (+0x18), then tail-calls setEnumValue (vtable +0x3c) with
// item.value (+0xc); ret 8.
bool Reflection::EnumPropertyDescriptor::setEnumItem(Reflection::DescribedBase* instance, const Reflection::EnumDescriptor::Item& item) const
{
    if (&item.owner != &enumDescriptor)
        return false;
    return setEnumValue(instance, item.value);
}

int ObjectBridge::newInstance(lua_State* thread)
{
    const Name& name = Name::lookup(tostringChecked(thread, 1));
    boost::shared_ptr<Instance> instance = AbstractFactoryProduct<Instance>::create(name);

    if (lua_gettop(thread) >= 2)
    {
        boost::shared_ptr<Instance> parent = ObjectBridge::getInstance(thread, 2);

        if (parent)
            instance->setParent(parent.get()); // 0061bb70: original calls setParent(Instance*) here
    }

    ObjectBridge::push(thread, instance);

    return 1;
}

// 0061abe0: file-local pushLuaValue (called from on_index 0061c2c0 and the LuaArguments push paths). The 2008 body
// tests p.getDescriptor().type against Type::singleton<T>() in this order: int, bool, float, double (0056cd10 /
// getValue 004adc90), std::string, shared_ptr<Instance>, shared_ptr<DescribedBase>, Vector3, CoordinateFrame, Color3,
// BrickColor, ContentId, FunctionRef, shared_ptr<const vector<shared_ptr<Instance> > > (0056cb50 / 0061a930, a table
// built with lua_createtable(L, end - begin, 0)), then the enum and ref descriptors and the throw. The target receives
// L in esi (custom convention of a file-local function) and keeps a 64-byte aligned frame.
// Remaining blocker: the enum branch calls EnumPropertyDescriptor vtable slot 16 (+0x40; e.g. 00448740, returns the
// const EnumDescriptor::Item* at index getEnumValue() of the enum's item vector) and pushes it with
// Bridge<EnumItem>::pushNewObject 005a9bd0. The core reflection/property.h declares only 16 slots (no such virtual),
// so the enum branch below keeps the donor lua_pushinteger shape.
static void pushLuaValue(ConstProperty p, lua_State* L)
{
    if (p.getDescriptor().type == Type::singleton<int>())
    {
        lua_pushinteger(L, p.getValue<int>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<bool>())
    {
        lua_pushboolean(L, p.getValue<bool>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<float>())
    {
        lua_pushnumber(L, p.getValue<float>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<double>())
    {
        lua_pushnumber(L, p.getValue<double>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<std::string>())
    {
        lua_pushstring(L, p.getStringValue().c_str());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
    {
        ObjectBridge::push(L, p.getValue<boost::shared_ptr<Instance> >());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
    {
        ObjectBridge::push(L, p.getValue<boost::shared_ptr<DescribedBase> >());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
    {
        Vector3Bridge::pushVector3(L, p.getValue<G3D::Vector3>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
    {
        CoordinateFrameBridge::pushCoordinateFrame(L, p.getValue<G3D::CoordinateFrame>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
    {
        Color3Bridge::pushColor3(L, p.getValue<G3D::Color3>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<BrickColor>())
    {
        BrickColorBridge::pushNewObject(L, p.getValue<BrickColor>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<ContentId>())
    {
        lua_pushstring(L, p.getStringValue().c_str());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<FunctionRef>())
    {
        lua_pushfunction(L, p.getValue<FunctionRef>());
        return;
    }

    if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
    {
        boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > objects =
            p.getValue<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
        if (objects)
        {
            std::vector<boost::shared_ptr<Instance> >::const_iterator iter = objects->begin();
            std::vector<boost::shared_ptr<Instance> >::const_iterator end = objects->end();

            lua_createtable(L, end - iter, 0);

            for (int i = 1; iter != end; i++)
            {
                ObjectBridge::push(L, *iter);
                lua_rawseti(L, -2, i);
                ++iter;
            }
        }
        else
        {
            lua_newtable(L);
        }
        return;
    }

    PropertyDescriptor& descriptor = const_cast<PropertyDescriptor&>(p.getDescriptor());
    EnumPropertyDescriptor* enumDesc = dynamic_cast<EnumPropertyDescriptor*>(&descriptor);
    if (enumDesc)
    {
        int val = enumDesc->getEnumValue(p.getInstance());
        for (std::vector<const EnumDescriptor::Item*>::const_iterator it = enumDesc->enumDescriptor.begin(); it != enumDesc->enumDescriptor.end(); ++it)
        {
            if ((*it)->value == val)
            {
                EnumItem::push(L, *it);
                return;
            }
        }
        lua_pushinteger(L, val);
        return;
    }

    RefPropertyDescriptor* refDesc = dynamic_cast<RefPropertyDescriptor*>(&descriptor);
    if (refDesc)
    {
        DescribedBase* ref = refDesc->getRefValue(p.getInstance());

        if (ref)
            ObjectBridge::push(L, static_cast<Instance*>(ref)->shared_from_this());
        else
            ObjectBridge::push(L, boost::shared_ptr<Instance>());

        return;
    }

    throw std::runtime_error(G3D::format(
        "Unable to get property %s, type %s",
        descriptor.name.c_str(),
        descriptor.type.name.c_str()));
}

// 0061c2c0: ObjectBridge::on_index (Bridge<shared_ptr<DescribedBase>>::on_index(const shared_ptr&, const char*,
// lua_State*)); pushes 0061c0e0 (callMemberFunction) at 0061c476.
template<>
int ObjectBridge::on_index(const boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
    if (!object)
        throw std::runtime_error("The object has been deleted");

    const Name& name2 = Name::lookup(name);

    // what's with the scopes? they can't be inlines

    {
        PropertyIterator iter = object->findProperty(name2);
        if (iter != object->properties_end())
        {
            pushLuaValue(*iter, L);
            return 1;
        }
    }

    {
        FunctionIterator iter = object->findFunction(name2);
        if (iter != object->functions_end())
        {
            const FunctionDescriptor* fd = (*iter).getDescriptor();

            lua_pushlightuserdata(L, (void*)fd);
            lua_rawget(L, LUA_ENVIRONINDEX);

            if (lua_type(L, -1) == LUA_TNIL)
            {
                lua_pop(L, 1);
                lua_pushlightuserdata(L, (void*)fd);
                lua_pushcclosure(L, ObjectBridge::callMemberFunction, 1);
                lua_pushlightuserdata(L, (void*)fd);
                lua_pushvalue(L, -2);
                lua_settable(L, LUA_ENVIRONINDEX);
            }

            // 0061c2c0 has no lua_type(L, -1) check here: the donor's RBXASSERT(lua_type(L, -1) == LUA_TFUNCTION)
            // (a global-flag test, lua_type and a failure call) is absent from the 2008-06 body.

            return 1;
        }
    }

    {
        SignalIterator iter = object->findSignal(name2);
        if (iter != object->signals_end())
        {
            Signal s = *iter;
            SignalBridge::push(L, s.getSignalInstance());
            return 1;
        }
    }

    Instance* instance = dynamic_cast<Instance*>(object.get());
    if (instance)
    {
        Instance* child = instance->findFirstChildByName(name);
        if (child)
        {
            ObjectBridge::push(L, shared_from(child));
            return 1;
        }
    }

    if (name2.empty())
    {
        std::string pascalName = name;
        pascalName[0] = toupper(name[0]);

        if (pascalName[0] != name[0] && !Name::lookup(pascalName).empty())
            return on_index(object, pascalName.c_str(), L);
    }

    throw std::runtime_error(G3D::format("%s is not a valid member of %s", name, instance->getClassName().c_str()));
}

// 0061b190: file-local assignLuaValue (called from on_newindex 0061bda0). Test order (p.getDescriptor().type against
// Type::singleton<T>()): int, bool, float, double (both through tonumberClamped 0061c830), std::string
// (tostringChecked 0061c7b0), FunctionRef, shared_ptr<Instance>, shared_ptr<DescribedBase>, Vector3, CoordinateFrame,
// Color3, BrickColor; then SoundId / TextureId typed descriptors (dynamic_cast), the enum descriptor (EnumItem userdata
// through setEnumItem 0061a400, a number through setEnumValue (vtable +0x3c), a string through setStringValue
// (+0x20), each failing with its own "Invalid ... for enum %s" message 00844240 / 00844220 / 00844200 / 008441e4),
// the ref descriptor and the throw 008441c0. The target receives index in ecx and L in edi (custom convention of a
// file-local function; this /c compile reproduces it).
// Closest (2026-11-19): 2171 B against 2168 B, identical through 0061b9b0; only the final throw differs: the target
// reads the descriptor name string through the Name* with folded displacements (mov ecx,[ecx+4]; [ecx+0x1c] / [ecx+8])
// while this compile materializes Name+4 (add eax,4) and keeps the type string in esi. Rejected for that tail:
// p.getDescriptor() in the arguments, a local descriptor reference (kept), descriptor.name.name.c_str().
// pushLuaValue 0061abe0 shows the same tail difference after its enum branch.
static void assignLuaValue(Property p, lua_State* L, int index)
{
    if (p.getDescriptor().type == Type::singleton<int>())
    {
        p.setValue<int>(lua_tointeger(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<bool>())
    {
        p.setValue<bool>(lua_toboolean(L, index) != 0);
        return;
    }

    if (p.getDescriptor().type == Type::singleton<float>())
    {
        p.setValue<float>(tonumberClamped(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<double>())
    {
        p.setValue<double>(tonumberClamped(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<std::string>())
    {
        p.setValue<std::string>(tostringChecked(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<FunctionRef>())
    {
        p.setValue(FunctionRef(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
    {
        p.setValue(ObjectBridge::getInstance(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
    {
        p.setValue(ObjectBridge::getPtr(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
    {
        p.setValue(Vector3Bridge::getObject(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
    {
        p.setValue(CoordinateFrameBridge::getObject(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
    {
        p.setValue(Color3Bridge::getObject(L, index));
        return;
    }

    if (p.getDescriptor().type == Type::singleton<BrickColor>())
    {
        p.setValue(BrickColorBridge::getObject(L, index));
        return;
    }

    if (dynamic_cast<const TypedPropertyDescriptor<SoundId>*>(&p.getDescriptor()))
    {
        p.setValue<SoundId>(ContentId(tostringChecked(L, index)));
        return;
    }

    if (dynamic_cast<const TypedPropertyDescriptor<TextureId>*>(&p.getDescriptor()))
    {
        p.setValue<TextureId>(ContentId(tostringChecked(L, index)));
        return;
    }

    if (const EnumPropertyDescriptor* enumDesc = dynamic_cast<const EnumPropertyDescriptor*>(&p.getDescriptor()))
    {
        const EnumDescriptor::Item* item;
        if (Bridge<EnumDescriptorItemPtr, false>::getValue(L, index, item))
        {
            if (!enumDesc->setEnumItem(p.getInstance(), *item))
                throw std::runtime_error(G3D::format("Invalid type %s for enum %s", item->owner.name.c_str(),
                    enumDesc->name.c_str()));
        }
        else if (lua_isnumber(L, index))
        {
            if (!enumDesc->setEnumValue(p.getInstance(), lua_tointeger(L, index)))
                throw std::runtime_error(G3D::format("Invalid value %d for enum %s", lua_tointeger(L, index),
                    enumDesc->name.c_str()));
        }
        else if (lua_isstring(L, index))
        {
            if (!enumDesc->setStringValue(p.getInstance(), lua_tostring(L, index)))
                throw std::runtime_error(G3D::format("Invalid value \"%s\" for enum %s", lua_tostring(L, index),
                    enumDesc->name.c_str()));
        }
        else
        {
            throw std::runtime_error(G3D::format("Invalid value for enum %s", enumDesc->name.c_str()));
        }
        return;
    }

    if (const RefPropertyDescriptor* refDesc = dynamic_cast<const RefPropertyDescriptor*>(&p.getDescriptor()))
    {
        boost::shared_ptr<Instance> value = ObjectBridge::getInstance(L, index);
        refDesc->setRefValue(p.getInstance(), value.get());
        return;
    }

    const PropertyDescriptor& descriptor = p.getDescriptor();
    throw std::runtime_error(G3D::format("Unable to set property %s, type %s", descriptor.name.c_str(),
        descriptor.type.name.c_str()));
}

// TODO: 91.56%
// a lot of stack space gets wasted for some reason
template <>
void ObjectBridge::on_newindex(boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
    // (0033F8)  S_BPREL32: [FFFFFF68], Type:             0x3058, iter
    // (00340C)  S_BPREL32: [FFFFFF58], Type:             0x238B, parent (boost::shared_ptr<RBX::Instance>)

    if (!object)
        throw std::runtime_error("The object has been deleted");

    DescribedBase* objectPtr = object.get();
    PropertyIterator iter = object->findProperty(Name::lookup(name));
    if (iter != object->properties_end())
    {
        if ((*iter).getDescriptor() == Instance::propParent)
        {
            Instance* instance = dynamic_cast<Instance*>(objectPtr);

            if (!instance)
                throw std::runtime_error(G3D::format("%s is not a valid member of %s", name, object->classDescriptor().name.c_str()));

            boost::shared_ptr<Instance> parent = ObjectBridge::getInstance(L, 3);

            if (instance->getParent() != parent.get())
            {
                if (!instance->canSetParent(parent.get()))
                    StandardOut::singleton()->print(MESSAGE_WARNING, "%s should not be a child of %s", instance->getName().c_str(), parent->getName().c_str());

                // 0061bda0: original calls Instance::setParent2(shared_ptr) (header inline forwards to setParent); 59.55 vs 56.54 with raw setParent
                instance->setParent2(parent);
            }
        }
        else
        {
            assignLuaValue(*iter, L, 3);    
        }

        return;
    }

    throw std::runtime_error(G3D::format("%s is not a valid member of %s", name, object->classDescriptor().name.c_str()));
}

// NATIVE_LUABRIDGE_PENDING: the write-access check 0061bcd0 calls Instance::getRootAncestor() 0042a5f0 and
// Instance::isAncestorOf(const Instance*) const 004c9c50, which the core native v8tree/Instance.h does not declare
// (owner: v8tree/Instance.h). callMemberFunction 0061c0e0 calls 0061bcd0 at 0061c185, so it stays guarded with it.
// Diagnostic compile with the check removed (2026-11-15): 451 B against 478 B; every difference is the missing
// dynamic_cast + 0061bcd0 call and the register allocation that follows; the LuaArguments2008 construction, execute
// and pushReturnValue -> push 005aba50 sequence (0061c1f6..0061c264) is identical. The esi-argument convention of
// 0061bcd0 is not a whole-program artifact: this /c compile gives the file-local pushLuaValue / assignLuaValue the same
// register-argument conventions as the target (2026-11-19), so the declarations are the remaining blocker.
#ifdef NATIVE_LUABRIDGE_PENDING
// 0061bcd0: write-access check called from 0061be19 (on_newindex) and 0061c185 (callMemberFunction) right after the
// dynamic_cast<Instance*> of the object. Name not established (file-local; no registry name). Without Administrator
// permission (Context::isInRole 005cf070 with identity and 1): StatsService (RTTI 0093244c) needs "modify a StatsService";
// the root DataModel (getRootAncestor 0042a5f0 of the parent, the object itself when it has none; RTTI 0092e8a0) guards
// guiRoot (+0x21c) "GuiRoot" and guiHooks (+0x224) "GuiHooks" and their descendants (isAncestorOf 004c9c50).
// The target passes the Instance* in esi (custom convention of a file-local function, reproducible by a /c compile).
static void checkWriteAccess(Instance* instance)
{
    if (Security::Context::current().hasPermission(Security::Administrator))
        return;

    if (dynamic_cast<Stats::StatsService*>(instance))
        Security::Context::current().requirePermission(Security::Administrator, "modify a StatsService");

    Instance* root = instance->getParent() ? instance->getParent()->getRootAncestor() : instance;
    DataModel* dataModel = dynamic_cast<DataModel*>(root);
    if (dataModel)
    {
        Instance* guiRoot = dataModel->guiRoot.get();
        if (guiRoot == instance || guiRoot->isAncestorOf(instance))
            Security::Context::current().requirePermission(Security::Administrator, "GuiRoot");

        Instance* guiHooks = dataModel->guiHooks.get();
        if (guiHooks == instance || guiHooks->isAncestorOf(instance))
            Security::Context::current().requirePermission(Security::Administrator, "GuiHooks");
    }
}

// 0061c0e0: the closure pushed by on_index 0061c2c0 (push 0x61c0e0 at 0061c476) for a member function. fd is the
// light userdata upvalue (lua_touserdata(L, lua_upvalueindex(1)) 00612120); a nonzero security (+0x10) is passed as the
// permission to Context::requirePermission 00489810 with the function name; getPtr<shared_ptr<DescribedBase>> 0061a720
// of argument 1; isMemberOf 00570c40; LuaArguments (vtable 00844174, offset 1, L) built on the stack, execute (vtable
// slot 1), then the static push 005aba50 of returnValue.
int ObjectBridge::callMemberFunction(lua_State* L)
{
    const Reflection::FunctionDescriptor* fd =
        static_cast<const Reflection::FunctionDescriptor*>(lua_touserdata(L, lua_upvalueindex(1)));

    // INFERRED: the 2008 security value is used directly as a Security::Permissions (cmp [fd+0x10], 0 then pushed
    // unchanged at 0061c12e); the read-only native reflection/function.h names it FunctionDescriptor::Security.
    if (fd->security)
        Security::Context::current().requirePermission(static_cast<Security::Permissions>(fd->security), fd->name.c_str());

    boost::shared_ptr<Reflection::DescribedBase> instance;

    if (!getPtr(L, 1, instance) || !instance)
        throw std::runtime_error(G3D::format(
            "Did you forget a semicolon?  The first argument of member function %s must be an Object",
            fd->name.c_str()));

    checkWriteAccess(dynamic_cast<Instance*>(instance.get()));

    if (!fd->isMemberOf(instance.get()))
        throw std::runtime_error(G3D::format(
            "The function %s is not a member of \"%s\"",
            fd->name.c_str(),
            instance->classDescriptor().name.c_str()));

    LuaArguments2008 args(L, 1);
    fd->execute(instance.get(), args);
    return args.pushReturnValue();
}
#endif

// Template instances of this unit whose callers are the pending property paths (0061abe0 / 0061b190 / 0061c0e0, guarded
// by NATIVE_LUABRIDGE_PENDING above or not yet recovered): instantiated explicitly so that the unit emits them.
//   0061a720 SharedPtrBridge<DescribedBase>::getPtr<shared_ptr<DescribedBase>> (called from 0061c152), which calls
//   0061a560 Bridge<shared_ptr<DescribedBase>>::getValue<shared_ptr<DescribedBase>> (0061a78b);
//   0061a470 Bridge<EnumItem>::getValue<const EnumDescriptor::Item*> (EnumItem className 0095b1dc; called from 0061b6db);
//   0061a7b0 TypedPropertyDescriptor<ContentId>::getValue (ICF-folded getset forwarder; called from this unit's
//   0061a834 / 0061a8a4 / 0061a914 / 0061a984 and from other units).
namespace RBX { namespace Lua {
template bool Bridge<EnumDescriptorItemPtr, false>::getValue<EnumDescriptorItemPtr>(lua_State*, size_t,
    EnumDescriptorItemPtr&);
template bool SharedPtrBridge<Reflection::DescribedBase>::getPtr<boost::shared_ptr<Reflection::DescribedBase> >(
    lua_State*, size_t, boost::shared_ptr<Reflection::DescribedBase>&);
}}
template ContentId Reflection::TypedPropertyDescriptor<ContentId>::getValue(const Reflection::DescribedBase*) const;

// pass 4: ConstProperty::getValue<T> / Property::setValue<T> (declared in the read-only native reflection/property.h,
// defined in no native header): checked pointer dynamic_cast of the descriptor to TypedPropertyDescriptor<T> (the type
// descriptor pushed in each body names T), std::bad_cast on failure, then the getset getValue / setValue slot. Defined
// after the property paths above so that, as in the target, they stay out of line. The instances are the forwarders
// 0061a600..0061aa60 (callers 0061ad51 / 0061adba / 0061af11 / 0061af6b / 0061b30d / 0061b36d / 0061b3d0 / 0061b433 /
// 0061b5c2 / 0061b669 in the pending property paths).
namespace RBX { namespace Reflection {
template<typename T>
T ConstProperty::getValue() const
{
    const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
    if (typed == NULL)
        throw std::bad_cast();
    return typed->getValue(getInstance());
}

template<typename T>
void Property::setValue(const T& value)
{
    const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
    if (typed == NULL)
        throw std::bad_cast();
    typed->setValue(getInstance(), value);
}

template boost::shared_ptr<Instance> ConstProperty::getValue<boost::shared_ptr<Instance> >() const;
template boost::shared_ptr<DescribedBase> ConstProperty::getValue<boost::shared_ptr<DescribedBase> >() const;
template Lua::FunctionRef ConstProperty::getValue<Lua::FunctionRef>() const;
template boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >
    ConstProperty::getValue<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >() const;
template void Property::setValue<std::string>(const std::string&);
template void Property::setValue<Soundscape::SoundId>(const Soundscape::SoundId&);
template void Property::setValue<TextureId>(const TextureId&);
template void Property::setValue<Lua::FunctionRef>(const Lua::FunctionRef&);
template void Property::setValue<boost::shared_ptr<Instance> >(const boost::shared_ptr<Instance>&);
template void Property::setValue<boost::shared_ptr<DescribedBase> >(const boost::shared_ptr<DescribedBase>&);
}}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Lua::Bridge<G3D::CoordinateFrame,1>;
template class RBX::Lua::Bridge<G3D::Vector3,1>;
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>,0>;
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>;
template class RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>;
template class RBX::Reflection::TypedPropertyDescriptor<G3D::CoordinateFrame>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::ContentId>;
// no vtable for TypedPropertyDescriptor<FunctionRef|shared_ptr<Instance>|shared_ptr<const vector>> in the 2008-06 exe (type descriptors only, from dynamic_cast in Property::getValue); no explicit class instantiation
template class RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>;
// no vtable for TypedPropertyDescriptor<FunctionRef|shared_ptr<Instance>|shared_ptr<const vector>> in the 2008-06 exe (type descriptors only, from dynamic_cast in Property::getValue); no explicit class instantiation
// no vtable for TypedPropertyDescriptor<FunctionRef|shared_ptr<Instance>|shared_ptr<const vector>> in the 2008-06 exe (type descriptors only, from dynamic_cast in Property::getValue); no explicit class instantiation
template class RBX::Reflection::TypedPropertyDescriptor<int>;
template class boost::shared_ptr<RBX::Reflection::DescribedBase>;
template class boost::shared_ptr<RBX::Reflection::SignalInstance>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<G3D::CoordinateFrame>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::ContentId>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::Lua::FunctionRef>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<boost::shared_ptr<RBX::Instance> >::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<boost::shared_ptr<RBX::Reflection::DescribedBase> >::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > const > >::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<int>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::GetSet>;

// INFERRED: sub_005a8ec0 (placeholder name for 005a8ec0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <lua.h>

namespace RBX {
namespace Lua {

int sub_005a8ec0(const boost::shared_ptr<RBX::Reflection::DescribedBase>& object, lua_State* L)
{
    if (RBX::Instance* instance = dynamic_cast<RBX::Instance*>(object.get()))
    {
        lua_pushstring(L, instance->getName().c_str());
        return 1;
    }
    lua_pushstring(L, object->getDescriptor().name.toString().c_str());
    return 1;
}

}
}

// 2008-06 native RBX::getVersion 005a8720 (inactive), the lua_CFunction ScriptContext::openState 005aefa0 registers
// as the global 'version' (declared in native-headers/script/ScriptContext.h). Flags follow
// ScriptContextRecovery_005aefa0.cpp (the openState unit).
// Evidence (005a8720, 39 B): c_str() of the std::string at 00970b88 (Network::API::version: the same object the
// Server SetIncomingPassword / Client Connect paths read; _Myres +0x18 tested against 0x10), lua_pushstring
// (00612280, placeholder name), return 1.
#include "Network/API.h"

namespace RBX
{
	// 005a8720
	// dedup: RBX::getVersion defined in Fn_005a8720.obj




}

// 2008-06 native Reflection::Value::cast<T>() const instance for the child-list value (inactive). reflection/type.h
// defines the member template inline (return boost::any_cast<T>(value) on the any at +4); flags line copied from the
// reflection leaves unit ReflectionDescriptors.cpp.
// 005ab9e0 ??$cast@V?$shared_ptr@$$CBV?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@...@std@@@boost@@@Value@Reflection@RBX@@QBE?AV...@XZ
// (registry; single caller 005abec9 in the Lua bridge run 005ab240..005abf00, next to Value::operator=<std::string>
// 005ab9a0). Calls any_cast<shared_ptr<const vector<shared_ptr<Instance> > > >(const any&) 005ab240.
#include "reflection/type.h"
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>
#include <vector>

namespace RBX { class Instance; }

template boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >
RBX::Reflection::Value::cast<boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > > >() const;

// INFERRED: the body at 0x49eef0 only runs the Network::Peer base constructor and stores vtable
// pointers, so it is not the real ScriptContext (005ae490). It is written as a raw-offset helper
// using the fn_<addr> convention. The Peer ctor is declared with a single __fastcall parameter
// (ecx only) because the original does not set edx before the call.
extern "C" void __fastcall fn_004b4640(void* self); // RBX::Network::Peer::Peer()

struct Local_0049eef0;

extern "C" Local_0049eef0* __fastcall fn_0049eef0(Local_0049eef0* self, int unusedEdx)
{
    char* p = (char*)self;
    fn_004b4640(self);
    *(void**)(p + 0x00) = (void*)0x822e44;
    *(void**)(p + 0x10) = (void*)0x822e38;
    *(void**)(p + 0x14) = (void*)0x822e30;
    *(void**)(p + 0x20) = (void*)0x822e28;
    *(void**)(p + 0x24) = (void*)0x822e18;
    *(void**)(p + 0x44) = (void*)0x822e08;
    *(void**)(p + 0x64) = (void*)0x822df8;
    *(void**)(p + 0x84) = (void*)0x822de8;
    *(void**)(p + 0xa4) = (void*)0x822dd8;
    *(void**)(p + 0xc4) = (void*)0x822dc8;
    *(void**)(p + 0x130) = (void*)0x822d98;
    *(void**)(p + 0x134) = (void*)0x822d8c;
    return self;
}

// INFERRED: sub_0042dde0 (placeholder name for 0042dde0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0042dde0()
{
	return Creatable<Instance>::create<ScriptContext>();
}

}

// 004096a0 ?create@Creator@?$FactoryProduct@VSelection@RBX@@VInstance@2@$1?sSelection@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Selection.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Selection, RBX::Instance, RBX::sSelection>::Creator::create() const;

// 2008-06 native template instances of the util/ContentProvider.cpp unit in the application range 0055c000..00560000
// (inactive). Verified by tests/record_native_app_unit55c.py (receipt app-unit55c-working.json).
//
// All headers are read-only here. The unit includes the content-cache-inline variant of util/NativeContentProvider.h
// (ContentProvider owner), which declares RBX::operator<(const ContentId&, const ContentId&) inline: the original
// std::less<ContentId>::operator() 0055c000 and the map members that compare keys (_Lbound 0055ca90, find 0055e750,
// insert 0055eed0 / 0055ffc0, operator[] 00560720) call msvcp90 operator<(const string&, const string&) through the
// import directly, so the comparison is inline there; the out-of-line copy 0055bd50 is a one-jmp thunk to that import.
//
// Explicit instantiations only (no helper function that the binary does not contain):
//   * std::map<ContentId, ContentProvider::CachedContent> and its _Tree base (ContentProvider::contentCache, +0x178);
//   * the std::list<ContentRequest> (requestQueue, +0x138) and std::list<FailedUrl> (failedUrls, +0x154) members the
//     unit uses (ctor, push_back / push_front, erase, clear, dtor);
//   * std::vector<RequestCallback> (ContentRequest::callbacks);
//   * boost::shared_ptr<const std::string> from std::string* and its sp_counted_impl_p<std::string>;
//   * Name::declare<sContentProvider>() 0055ddb0 and NonFactoryProduct<Instance, sContentProvider>() 0055c080.
#include "content-cache-inline/util/NativeContentProvider.h"

namespace RBX
{
	template const Name& Name::declare<sContentProvider>();
	// 0055c080: Instance() 0055b7e0, then the ten NonFactoryProduct<Instance, sContentProvider> vtables
	// 0x82dba4 (+0x0) .. 0x82db28 (+0xc4), RTTI .?AV?$NonFactoryProduct@VInstance@RBX@@$1?sContentProvider@...
	template NonFactoryProduct<Instance, sContentProvider>::NonFactoryProduct();
}

template class std::map<RBX::ContentId, RBX::ContentProvider::CachedContent>;
template class std::_Tree<std::_Tmap_traits<RBX::ContentId, RBX::ContentProvider::CachedContent,
	std::less<RBX::ContentId>,
	std::allocator<std::pair<const RBX::ContentId, RBX::ContentProvider::CachedContent> >, false> >;

template std::list<RBX::ContentProvider::FailedUrl>::list();
template void std::list<RBX::ContentProvider::FailedUrl>::push_front(const RBX::ContentProvider::FailedUrl&);
template std::list<RBX::ContentProvider::FailedUrl>::iterator std::list<RBX::ContentProvider::FailedUrl>::erase(
	std::list<RBX::ContentProvider::FailedUrl>::const_iterator, std::list<RBX::ContentProvider::FailedUrl>::const_iterator);
template void std::list<RBX::ContentProvider::FailedUrl>::clear();
template std::list<RBX::ContentProvider::FailedUrl>::~list();

template std::list<RBX::ContentRequest>::list();
template void std::list<RBX::ContentRequest>::push_back(const RBX::ContentRequest&);
template std::list<RBX::ContentRequest>::iterator std::list<RBX::ContentRequest>::erase(
	std::list<RBX::ContentRequest>::const_iterator);
template void std::list<RBX::ContentRequest>::clear();
template std::list<RBX::ContentRequest>::~list();

template class std::vector<RBX::RequestCallback>;

template class boost::detail::sp_counted_impl_p<std::string>;
template boost::shared_ptr<const std::string>::shared_ptr(std::string*);
template void boost::shared_ptr<const std::string>::reset(std::string*);

// 2008-06 native rows of the ScriptContext translation unit (script/ScriptContext.cpp) inside the application range
// 005ac000..005b0000 (inactive). Verified by tests/record_native_app_unit5ac.py; the unit map is in its receipt.
//
// Headers are read-only here: the native script/ScriptContext.h (RTTI .?AV?$DescribedCreatable@VScriptContext@RBX@@
// VInstance@2@$1?sScriptContext@2@3PADA@RBX@@, vtable 0083465c: the class name is a char array, 3PADA, as the header
// declares it) and reflection/reflection.h / v8tree/Instance.h, which declare these template members without bodies.
#include <boost/thread/once.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>

namespace RBX
{
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() {}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() {}

	template<class C, class D, const char* N>
	const RBX::Name& FactoryProduct<C, D, N>::className() { return RBX::Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }
}

namespace R = RBX::Reflection;

// DescribedCreatable<ScriptContext>() 005ad930 (base constructor of ScriptContext() 005ae490; it calls
// FactoryProduct<ScriptContext>() 005a8970 and Described<ScriptContext>::classDescriptor() 005ad200)
template RBX::DescribedCreatable<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::DescribedCreatable();

// Described<ScriptContext>::classDescriptor() 005ad200 ("ScriptContext", classDescriptor<Instance> 0040ad80)
template R::ClassDescriptor& R::Described<RBX::ScriptContext, RBX::sScriptContext,
	RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext> >::classDescriptor();

// FactoryProduct<ScriptContext>::getClassName() const 005ac030 (call_once 00557330 on callDoDeclare<sScriptContext>
// 0042d090, then doDeclare 0042ced0)
template const RBX::Name& RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::getClassName() const;

// BoundFuncDesc<ScriptContext, void(double), 1>(function, name, arg1Name, security) 005ad9f0 (the header's
// default-argument-free constructor: Value() at +0x40, ret 0x14; its only caller is the static-initializer code at
// 007f4f9a) and its execute 005ada90 (vtable 008346a0,
// RTTI .?AV?$BoundFuncDesc@VScriptContext@RBX@@$$A6AXN@Z$00@Reflection@RBX@@: slot 1).
template R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::BoundFuncDesc(
	R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::FunctionSig, const char*, const char*,
	R::FunctionDescriptor::Security);

// scoped_ptr<Lua::YieldingThreads>::~scoped_ptr 005ae210 (ScriptContext::yieldEvent +0x1a8): ~vector<WaitingThread>
// of the waitingThreads member at +4, then operator delete.
template boost::scoped_ptr<RBX::Lua::YieldingThreads>::~scoped_ptr();

// boost::function0<void> holding boost::bind(&ScriptContext::<void() member>, shared_ptr<ScriptContext>) (RTTI type
// descriptor 0094c938 .?AV?$bind_t@XV?$mf0@XVScriptContext@RBX@@@_mfi@boost@@V?$list1@V?$value@V?$shared_ptr@VScriptContext
// @RBX@@@boost@@@_bi@boost@@@_bi@3@@_bi@boost@@), built by the timeout-watchdog setter 005ae8f0 (not recovered: its
// member is not declared in script/ScriptContext.h) through function0<void>::function0 005ad140 / assign_to 005acee0,
// which store the constant stored vtable 008345d4 = { manager 005acc70, invoker 005acaf0 }. The functor (16 B: the
// 8-byte mf0 plus the shared_ptr) is kept in the function buffer.
typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::ScriptContext>,
	boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::ScriptContext> > > > ScriptContextSharedBind;
// 005acaf0 void_function_obj_invoker0<ScriptContextSharedBind, void>::invoke (registry name is the Network::Player twin).
template struct boost::detail::function::void_function_obj_invoker0<ScriptContextSharedBind, void>;
// 005acc70 manage(in, out, op) (get_functor_type_tag 3 -> typeid 0094c938, else the tag-dispatched manager) and 005ac960
// manager(in, out, op, mpl::true_) (registry placeholder func_005ac960, 155 B: clone copies the four words in place and
// adds a use_count reference, destroy releases the shared_ptr, check_functor_type compares type_info 0094c938). Both
// compile byte-identical here; the target's manage calls 005ac960 directly, while this compile keeps the 33-byte
// function_obj_tag forwarder out of line (same bytes, different call target).
template struct boost::detail::function::functor_manager<ScriptContextSharedBind, std::allocator<boost::function_base> >;
// 005ad140 function0<void>::function0<ScriptContextSharedBind> and assign_to 005acee0 are instantiated by
// FunctorInst_005ad140.cpp / FunctorInst_005acee0.cpp, not here.

#ifdef SCRIPTCONTEXT_HEADER_DECLARES_ONHOOK
// 005adbf0 (registry placeholder func_005adbf0, 112 B, ret 8): the member that the static lua_Hook scriptHook 005ae230
// (count hook set by openState 005aefa0) calls on getContext(L) while timedOutScripts (00976b78) > 0. exeState (+0x1c8)
// set and Security::Context::current() 00493760 identity GameScript (2) -> std::runtime_error("Game script timout")
// 008346a8 (runtime_error(const string&) 00409d50, _CxxThrowException with 008d1bc8). INFERRED: the name onHook.
// Blocked by headers this unit may not edit: script/ScriptContext.h must declare 'void onHook(lua_State* L,
// lua_Debug* ar);' and core security/SecurityContext.h keeps Context::identity private. Measured byte-identical
// (credited by --infer-names, with __ehhandler 007cfeb9) against scratch copies of both headers; the volatile read
// gives the target's mov/test (exeState is shared with the watchdog through InterlockedExchange).
namespace RBX
{
	// dedup: RBX::ScriptContext::onHook defined in client_app_util_UtilMiscG.cpp.obj







}
#endif

// INFERRED: sub_004096a0 (placeholder name for 004096a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004096a0()
{
	return Creatable<Instance>::create<Selection>();
}

}

// 0040d210: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/Metadata.h"

namespace RBX {

template boost::shared_ptr<Reflection::Metadata::Classes> __cdecl Creatable<Instance>::create<Reflection::Metadata::Classes>();

}

// INFERRED: sub_005c3370 (placeholder name for 005c3370 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/BodyColors.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c3370()
{
	return Creatable<Instance>::create<BodyColors>();
}

}

// 0048d200: real name from the identity registry; body byte-proved against the native headers (named lane)

typedef boost::shared_ptr<RBX::RunService> SA;
typedef boost::shared_ptr<RBX::DataModel> SB;
typedef void (*Fn)(SA, SB, int, int);

template boost::_bi::bind_t<void, Fn, boost::_bi::list_av_4<SA, SB, boost::arg<1>, boost::arg<2> >::type>
boost::bind<void, SA, SB, int, int, SA, SB, boost::arg<1>, boost::arg<2> >(Fn, SA, SB, boost::arg<1>, boost::arg<2>);

// 0048c1c0 ??R?$bind_t@XP6AXV?$shared_ptr@X@boost@@0@ZV?$list2@V?$value@V?$shared_ptr@X@boost@@@_bi@boost@@V123@@_bi@2@@_: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/weak_ptr.hpp>

template class boost::_bi::bind_t<void,void (__cdecl*)(boost::shared_ptr<void>,boost::shared_ptr<void>),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<void> >,boost::_bi::value<boost::shared_ptr<void> > > >;

// 00458590: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {

template<>
template<>
inline boost::shared_ptr<Reflection::Metadata::Properties> Creatable<Instance>::create<Reflection::Metadata::Properties>() // dnr: inline (select-any) so the header-side implicit copies and this one fold (LNK4006 dup cut)
{
	return boost::shared_ptr<Reflection::Metadata::Properties>(new Reflection::Metadata::Properties(), Deleter());
}

}

// 005aa930: explicit instantiation of the class the body at 005aa930 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "lua/LuaBridge.h"
#include "v8datamodel/BrickColor.h"

template class RBX::Lua::Bridge<RBX::BrickColor, true>;
template bool RBX::Lua::Bridge<RBX::BrickColor, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005a9320 hand-written: RBX::ScriptContext::print (root referrer recovery for openState 005aefa0)
// roc-sym: ?print@ScriptContext@RBX@@CAHPAUlua_State@@@Z
// are the committed ScriptContextLifetime.cpp (compiled unchanged by the recorder).
#include "script/LuaAtomicClasses.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "G3D/System.h"
#include "lua.h"
#include "boost/bind.hpp"

using namespace RBX;


// 005a9320
int ScriptContext::print(lua_State* L)
{
    std::string msg;
    int top = lua_gettop(L);

    lua_getglobal(L, "tostring");

    for (int i = 1; i <= top; i++)
    {
        if (i > 1)
            msg += ' ';

        lua_pushvalue(L, -1);
        lua_pushvalue(L, i);
        lua_call(L, 1, 1);

        const char* str = lua_tostring(L, -1);

        if (!str)
            throw std::runtime_error("'tostring' must return a string to 'print'");

        msg += str;

        if (i > 1)
            fputs("\t", stdout);

        lua_pop(L, 1);
    }

    StandardOut::singleton()->print(MESSAGE_OUTPUT, msg.c_str());

    return 0;
}
