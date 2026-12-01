// 005a9c70: explicit instantiation of the class the body at 005a9c70 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "lua/LuaBridge.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

template class RBX::Lua::Bridge<RBX::Lua::EnumDescriptorItemPtr, true>;
template bool RBX::Lua::Bridge<RBX::Lua::EnumDescriptorItemPtr, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// LuaArguments::pushTable instances of the ScriptContext / Lua bridge range. Identity: the registry decorated names
// ??$pushTable@V?$_Vector_const_iterator@VValue@Reflection@RBX@@...@LuaArguments@Lua@RBX@@SAH... (005aa000) and
// ...shared_ptr@VInstance...@LuaArguments@Lua@RBX@@SAH... (005ac2f0) and the RTTI .?AVLuaArguments@Lua@RBX@@ of vtable
// 00844174 name the class RBX::Lua::LuaArguments. The shared LuaBridge2008/LuaArguments2008.h declares the same shape
// under the analog name LuaArguments2008 (the donor script/LuaArguments.h still needs RBX::Instances), so this unit
// declares the class under its RTTI name, member for member as LuaArguments2008 (header proposal: rename the analog).
#include "reflection/function.h"
#include "script/LuaAtomicClasses.h"
#include "script/ThreadRef.h"
#include "v8tree/Instance.h"
#include "util/ContentProvider.h"
#include "lua.h"

namespace RBX
{
	namespace Lua
	{
		// INFERRED: unit-local declaration; layout and members copied from LuaBridge2008/LuaArguments2008.h (vtable
		// 00844174: size() 0061a5f0, get(int, Value&) 0061bcb0; offset +0xc, L +0x10).
		class LuaArguments : public Reflection::FunctionDescriptor::Arguments
		{
		private:
			const int offset;
			lua_State* L;

		public:
			LuaArguments(lua_State* L, int offset)
				: offset(offset),
				  L(L)
			{
			}
			virtual size_t size() const;
			virtual void get(int index, Reflection::Value& value) const;

		public:
			static bool get(lua_State* L, int luaIndex, Reflection::Value& value, bool nested); // 005ad380
			static int push(const Reflection::Value& value, lua_State* const L);                // 005aba50

			// Donor script/LuaArguments.h pushTable: lua_createtable 00612570, push 005aba50 per element,
			// lua_rawseti(L, -2, ++i) 00612780, return 1.
			template<typename T>
			static int pushTable(T first, T last, lua_State* const L)
			{
				lua_createtable(L, last - first, 0);

				int i = 0;
				for (; first != last; first++)
				{
					push(*first, L);
					lua_rawseti(L, -2, ++i);
				}

				return 1;
			}
		};
	}
}
// @005aa000 pushTable<vector<Value>::const_iterator> (200 B)
template int RBX::Lua::LuaArguments::pushTable<std::vector<RBX::Reflection::Value>::const_iterator>(
	std::vector<RBX::Reflection::Value>::const_iterator, std::vector<RBX::Reflection::Value>::const_iterator, lua_State* const);
// @005ac2f0 pushTable<vector<shared_ptr<Instance> >::const_iterator> (350 B)
// Exact since batch 43 (with LuaArguments::push below in the same unit). Earlier note: PARKED (batch 28, 3 hypotheses): built 356 B. Same calls and block order, but the target keeps the counter i in ebp,
// the any holder in esi across the push call (its delete reads esi, not the Value's memory) and reloads L from its
// argument slot; this body keeps L in ebp, spills i and re-reads the holder from the temporary. Rejected: donor
// `first++` (kept), `++first` (same 356 B), a named `const Value value(*first)` local (367 B; Value instance 303 B).
template int RBX::Lua::LuaArguments::pushTable<std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator>(
	std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator, std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator,
	lua_State* const);

namespace RBX
{
	namespace Lua
	{
		// 005aba50 (registry placeholder; cdecl, the static push called by pushArguments 005abf90, the pushTable
		// instances 005aa000 / 005ac2f0, itself, and ObjectBridge::callMemberFunction 0061c0e0). The openrbx 2007
		// LuaArguments.h push with the 2008 Tuple case (cast 005ab1b0, every value pushed and the counts summed) before the
		// shared_ptr<const Instances> case (cast 005ab9e0 into a local; pushTable 005ac2f0, or lua_createtable(L, 0, 0)).
		int LuaArguments::push(const Reflection::Value& value, lua_State* const L)
		{
			if (value.isType<void>())
				return 0;

			if (value.isType<int>())
			{
				lua_pushinteger(L, value.cast<int>());
				return 1;
			}

			if (value.isType<bool>())
			{
				lua_pushboolean(L, value.cast<bool>());
				return 1;
			}

			if (value.isType<float>())
			{
				lua_pushnumber(L, value.cast<float>());
				return 1;
			}

			if (value.isType<double>())
			{
				lua_pushnumber(L, value.cast<double>());
				return 1;
			}

			if (value.isType<FunctionRef>())
			{
				lua_pushfunction(L, value.cast<const FunctionRef&>());
				return 1;
			}

			if (value.isType<std::string>())
			{
				lua_pushstring(L, value.cast<const std::string&>().c_str());
				return 1;
			}

			if (value.isType<G3D::Vector3>())
			{
				Vector3Bridge::pushVector3(L, value.cast<const G3D::Vector3&>());
				return 1;
			}

			if (value.isType<G3D::CoordinateFrame>())
			{
				CoordinateFrameBridge::pushCoordinateFrame(L, value.cast<const G3D::CoordinateFrame&>());
				return 1;
			}

			if (value.isType<G3D::Color3>())
			{
				Color3Bridge::pushColor3(L, value.cast<const G3D::Color3&>());
				return 1;
			}

			if (value.isType<BrickColor>())
			{
				Bridge<BrickColor, true>::pushNewObject(L, value.cast<const BrickColor&>());
				return 1;
			}

			if (value.isType<ContentId>())
			{
				lua_pushstring(L, value.cast<const ContentId&>().c_str());
				return 1;
			}

			if (value.isType<boost::shared_ptr<Instance> >())
			{
				SharedPtrBridge<Reflection::DescribedBase>::push(L, value.cast<const boost::shared_ptr<Instance>&>());
				return 1;
			}

			if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >())
			{
				SharedPtrBridge<Reflection::DescribedBase>::push(L, value.cast<const boost::shared_ptr<Reflection::DescribedBase>&>());
				return 1;
			}

			if (value.isType<Reflection::ValueCollection>())
			{
				const Reflection::ValueCollection& values = value.cast<const Reflection::ValueCollection&>();
				return pushTable(values.begin(), values.end(), L);
			}

			if (value.isType<Reflection::Tuple>())
			{
				const Reflection::Tuple& tuple = value.cast<const Reflection::Tuple&>();
				int count = 0;
				for (Reflection::ValueCollection::const_iterator iter = tuple.values.begin(), end = tuple.values.end(); iter != end; ++iter)
					count += push(*iter, L);
				return count;
			}

			if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > instances =
					value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
				if (instances)
					return pushTable(instances->begin(), instances->end(), L);

				lua_newtable(L);
				return 1;
			}

			return 0;
		}
	}
}

// 005aaa30: explicit instantiation of the class the body at 005aaa30 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
// INFERRED: the exe only has Bridge<shared_ptr<Node>, true> (593be0 on_index, 005aaa30/005ab6c0 registerClass); instantiating SharedPtrBridge<Node> would add the non-existent Bridge<..., false> base members, so it is omitted.

// 005ab6c0: explicit instantiation of the class the body at 005ab6c0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
// INFERRED: the exe only has Bridge<shared_ptr<Node>, true> (593be0 on_index, 005aaa30/005ab6c0 registerClass); instantiating SharedPtrBridge<Node> would add the non-existent Bridge<..., false> base members, so it is omitted.

// 2008-06 native rows of the RBX::Network::Player translation unit (Network/Player.cpp, 004897a0..) inside
// 00480000..0048c000 that no other receipt counts (inactive). Verified by tests/record_native_app_unit480_2008.py.
// Headers are read-only here.
//
//   * ServiceProvider::findServiceProvider(const Instance*) 004898d0 (57 B): walks the parent chain (+0x104) until
//     __RTDynamicCast(context, 0, Instance 0092907c, ServiceProvider 0092e15c, 0) succeeds; NULL at the root. The
//     native v8tree/Service.h declares it without a body; its first copy in the binary sits in this unit.
//   * Instance::numChildren() const 0048ae20 (23 B): the v8tree/Instance.h inline, emitted out of line here.
//   * the file-level helpers named by the evidence (?addChild@@YAX..., ?setAppearanceParent@@YAX...,
//     ?setAppearanceParentNull@@YAX...): addChild 0048a670 (child->setParent(parent), 19 B),
//     setAppearanceParent 0048a690 (CharacterAppearance 00934d68 / Accoutrement 00934f48 casts, else throws
//     runtime_error with the literal 008215c0) and setAppearanceParentNull 004899b0 (CharacterAppearance cast,
//     setParent(NULL) 0055a8f0). They are defined with external linkage so this build emits them (the original
//     binds them through boost::bind / for_eachChild); the evidence mangling is the same.
//   * Player::setUnder13 0048b910 / setSuperSafeChat 0048b940: the Network/Player.h inlines (BoundProp GetSet call
//     through prop_Under13 / prop_SuperSafeChat + 0x18), emitted out of line here.
#include "Network/Player.h"
#include "v8tree/Service.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/TimerService.h"
#include <stdexcept>

namespace RBX
{
	// Template members the shared headers only declare (the same definitions NetworkPlayer.cpp / Team.cpp use).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	const ServiceProvider* ServiceProvider::findServiceProvider(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider;
			context = context->getParent();
		}
		return NULL;
	}
}

void addChild(const boost::shared_ptr<RBX::ModelInstance>& parent, const boost::shared_ptr<RBX::Instance>& child)
{
	child->setParent(parent.get());
}

void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance)
{
	if (dynamic_cast<RBX::CharacterAppearance*>(instance.get()))
	{
		instance->setParent(parent.get());
	}
	else if (dynamic_cast<RBX::Accoutrement*>(instance.get()))
	{
		instance->setParent(parent.get());
	}
	else
	{
		throw std::runtime_error("Attempt to add a non-CharacterAppearance/Accoutrement object to a character");
	}
}

void setAppearanceParentNull(RBX::Instance* instance)
{
	if (dynamic_cast<RBX::CharacterAppearance*>(instance))
		instance->setParent(NULL);
}

// Out-of-line copies of the header inlines (address taken so this build emits the COMDAT bodies).
size_t (RBX::Instance::*const numChildrenOutOfLine)() const = &RBX::Instance::numChildren;
void (RBX::Network::Player::*const setUnder13OutOfLine)(bool) = &RBX::Network::Player::setUnder13;
void (RBX::Network::Player::*const setSuperSafeChatOutOfLine)(bool) = &RBX::Network::Player::setSuperSafeChat;

// Templates the unit instantiates for the teamColor (BrickColor) property and the character (ModelInstance) casts:
//   * boost::any::holder<BrickColor> (vtable 008216c4 .?AV?$holder@VBrickColor@RBX@@@any@boost@@): ??_G 0048b250,
//     type 0048b1f0 (&typeid(BrickColor) 00935398), clone 0048b200 (new 8);
//   * Reflection::Value::isType<BrickColor>() 0048b230 (typeid(BrickColor) == type().type);
//   * TypedPropertyDescriptor<BrickColor> (vtable 00821690): constructor 0048b180 (Type::singleton<BrickColor>
//     0056d120, PropertyDescriptor 0056c650, vtable store, getset at +0x18), equalValues slot 3 0048bb40;
//   * boost::shared_dynamic_cast<ModelInstance, Instance> 0048b150 and the shared_ptr<ModelInstance>
//     dynamic_cast_tag constructor 0048a9e0 it calls (ModelInstance 00932a40).
// 0048bb40 TypedPropertyDescriptor<BrickColor>::equalValues: the target reads b first and compares the colour
// numbers as getValue(a) == getValue(b) (BrickColor::operator== evaluates its argument first), the reverse of the
// in-class property.h body, so the unit specializes it (inline, like the header body) before the constructor
// instantiation emits the vtable.
template<>
inline bool RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::equalValues(
	const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template class boost::any::holder<RBX::BrickColor>;
template bool RBX::Reflection::Value::isType<RBX::BrickColor>() const;
template RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::TypedPropertyDescriptor(
	RBX::Reflection::ClassDescriptor&, const char*, const char*,
	std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::GetSet>,
	RBX::Reflection::PropertyDescriptor::Functionality);
template boost::shared_ptr<RBX::ModelInstance> boost::shared_dynamic_cast<RBX::ModelInstance, RBX::Instance>(
	const boost::shared_ptr<RBX::Instance>&);

// BrickColor variant helpers: boost::any::operator=<BrickColor> 0048b590, any_cast<const BrickColor&> 0048b690 (throws
// bad_cast through 0040a3f0), Reflection::Value::operator=<BrickColor> 0048bca0 (Type::singleton<BrickColor> 0056d120).
template boost::any& boost::any::operator=<RBX::BrickColor>(const RBX::BrickColor&);
template const RBX::BrickColor& boost::any_cast<const RBX::BrickColor&>(const boost::any&);
template RBX::Reflection::Value& RBX::Reflection::Value::operator=<RBX::BrickColor>(const RBX::BrickColor&);

// The Backpack / TimerService instances the unit creates (loadCharacter / rebuildBackpack): Instance::
// findFirstChildOfType<Backpack> 0048bb80 (Backpack 009353ec), Creatable<Instance>::create<Backpack> 0048bc20 (malloc
// 0x16c, Backpack() 005d1a80) and create<TimerService> 0048bcf0 (malloc 0x158, TimerService() 005d71b0), with their
// shared_ptr(T*, Creatable<Instance>::Deleter) constructors 0048b4e0 / 0048b5e0 (shared_count 0048ac30 / 0048acc0).
template RBX::Backpack* RBX::Instance::findFirstChildOfType<RBX::Backpack>() const;
template boost::shared_ptr<RBX::Backpack> RBX::Creatable<RBX::Instance>::create<RBX::Backpack>();
template boost::shared_ptr<RBX::TimerService> RBX::Creatable<RBX::Instance>::create<RBX::TimerService>();

// DescribedCreatable<Player, Instance, sPlayer>: the vector deleting destructor thunks of its non-primary bases,
// 0048a610 (-0x44), 0048a620 (-0x64), 0048a630 (-0xa4), 0048a640 (-0xc4), 0048a650 (-0x14), each jumping to its ??_G
// 00492870 (counted by network-player-working.json).
template class RBX::DescribedCreatable<RBX::Network::Player, RBX::Instance, RBX::Network::sPlayer>;

// PropDescriptor<Player, std::string>::GetSetImpl (prop_characterAppearance): getValue 0048ab70.
template class RBX::Reflection::PropDescriptor<RBX::Network::Player, std::string>::GetSetImpl<
	std::string (RBX::Network::Player::*)() const, void (RBX::Network::Player::*)(const std::string&)>;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::TypedPropertyDescriptor<bool>;
template class RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >;
template class boost::function0<void,std::allocator<boost::function_base> >;
template class boost::function0<void,std::allocator<void> >;
template class boost::shared_ptr<RBX::Backpack>;
template class boost::shared_ptr<RBX::ModelInstance>;
template class boost::shared_ptr<RBX::TimerService>;
template class boost::weak_ptr<RBX::Instance>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<bool>::GetSet>;
template class std::deque<boost::function<void __cdecl(void),std::allocator<void> >,std::allocator<boost::function<void __cdecl(void),std::allocator<void> > > >;

// 2008-06 native rows of the ScriptContext translation unit (script/ScriptContext.cpp) in the application range
// 005a8000..005b0000 (inactive). Verified by tests/record_native_app_unit5a8_2008.py; the unit map is in its receipt.
//
// Headers are read-only here: the native script/ScriptContext.h (layout: globalState +0x138, yieldEvent +0x1a8,
// sizeof 0x1f8 from malloc(0x1f8) in Creatable<Instance>::create<ScriptContext> 0042d3f0), the donor lua/LuaBridge.h
// and script/LuaAtomicClasses.h templates, and the LuaBridge2008 owner's bridge headers. The constructor and destructor
// are the committed ScriptContextLifetime.cpp (compiled unchanged by the recorder).
#include "script/ScriptContext.h"
#include "LuaBridge2008/LuaBridge2008.h"
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "util/StandardOut.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "security/SecurityContext.h"
#include "G3D/System.h"
#include "G3D/format.h"
#include "lualib.h"
#include "script/Script.h"
#include "boost/bind.hpp"
#include <algorithm>

using namespace RBX;

// 005a8660: the sandbox metatable: a new globals table whose __index is the old one.
void ScriptContext::sandboxThread(lua_State* thread)
{
    lua_newtable(thread);
    lua_newtable(thread);
    lua_pushliteral(thread, "__index");
    lua_pushvalue(thread, LUA_GLOBALSINDEX);
    lua_settable(thread, -3);
    lua_setmetatable(thread, -2);
    lua_replace(thread, LUA_GLOBALSINDEX);
}

// 005a9120: RobloxExtraSpace (12 bytes before the lua_State, luaconf.h LUAI_EXTRASPACE) holds the thread counter.
size_t ScriptContext::getThreadCount() const
{
    if (globalState)
        return RobloxExtraSpace::get(globalState)->getThreadCount();
    else
        return 0;
}

// 005a86e0
ScriptContext& ScriptContext::getContext(lua_State* thread)
{
    lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
    lua_gettable(thread, LUA_GLOBALSINDEX);
    ScriptContext* sc = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
    lua_pop(thread, 1);
    return *sc;
}

// 005a8750
int ScriptContext::tick(lua_State* L)
{
    lua_pushnumber(L, G3D::System::getTick());
    return 1;
}

// wait / delay pass the lua_Number to YieldingThreads::queueWaiter(lua_State*, double) 006214e0 unconverted: the
// read-only donor script/ScriptEvent.h declares float delays, so this unit compiles with the include profile
// /I{headers}/scriptevent-double (the donor declaration with the 2008-06 double delays).
// 005a9140 (the "delay" global, pushed by openState 005aefa0 at 005af676): lua_gettop 00611c10 < 2 throws
// std::runtime_error("delay function requires 2 arguments") 00834454; lua_tonumber 00611f60 of argument 1,
// lua_newthread 00612f60 held by a ThreadRef (00593e40 / 00594380), lua_pushvalue(2) 00611dd0, lua_xmove 00611ba0,
// getContext inlined (lightuserdata 0x43, lua_gettable, lua_touserdata, lua_settop(-2)), queueWaiter 006214e0 on
// yieldEvent (+0x1a8), lua_pop(1).
int ScriptContext::delay(lua_State* thread)
{
    if (lua_gettop(thread) < 2)
        throw std::runtime_error("delay function requires 2 arguments");

    double timout = lua_tonumber(thread, 1);

    Lua::ThreadRef functor(lua_newthread(thread));

    lua_pushvalue(thread, 2);
    lua_xmove(thread, functor.thread(), 1);

    getContext(thread).yieldEvent->queueWaiter(functor.thread(), timout);

    lua_pop(thread, 1);
    return 0;
}

// 005a9260 (the "wait" global, pushed by openState at 005af641): lua_tonumber of argument 1 kept as a double,
// getContext inlined, queueWaiter 006214e0, lua_yield 00621ec0.
int ScriptContext::wait(lua_State* thread)
{
    double timout = lua_tonumber(thread, 1);
    getContext(thread).yieldEvent->queueWaiter(thread, timout);
    return lua_yield(thread, 0);
}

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

// 005a8770 (Listener<RunService, RunTransition> slot: this is the listener subobject, globalState at +8)
void ScriptContext::onEvent(const RunService* source, RunTransition event)
{
    if (globalState)
        lua_gc(globalState, LUA_GCCOLLECT, 0);
}

// INFERRED: 00976b78 is a file-scope long of this unit: the timeout hook 005ae230 errors while it is > 0
// (mov eax,[00976b78]; test; jle) and onEvent(Heartbeat) 005b0710 decrements it; no header declares it.
static long timedOutScripts;

// 005ae230 (registry placeholder func_005ae230, 71 B): the static lua_Hook that openState 005aefa0 installs with
// lua_sethook(count 1000). While timedOutScripts > 0 (mov eax,[00976b78]; test; jle) it calls the member 005adbf0
// (AppUnit5ACScriptContext.cpp, INFERRED name onHook) on getContext(L) (inlined: lightuserdata 0x43, lua_gettable
// LUA_GLOBALSINDEX, lua_touserdata(-1), lua_settop(-2)), passing L and ar.
// script/ScriptContext.h declares the member onHook (batch 46).
void ScriptContext::scriptHook(lua_State* L, lua_Debug* ar)
{
    // volatile read: the target loads the counter (mov eax,[00976b78]; test eax,eax) instead of cmp [mem],0; the
    // watchdog and onEvent change it through InterlockedIncrement/InterlockedDecrement.
    if (*static_cast<volatile long*>(&timedOutScripts) > 0)
        getContext(L).onHook(L, ar);
}

// INFERRED: a file-local copy of boost 1.34 libs/thread/src/timeconv.inl to_time(int milliseconds, xtime&) (that
// file is not a public header): xtime_get 005a6b40 (TIME_UTC 1), sec += ms / 1000 (64-bit add/adc), nsec +=
// (ms % 1000) * 1000000, then the 1000000000 carry, all inlined into the watchdog 005ab4b0.
static inline void to_time(int milliseconds, boost::xtime& xt)
{
    boost::xtime_get(&xt, boost::TIME_UTC);
    xt.sec += (milliseconds / 1000);
    xt.nsec += ((milliseconds % 1000) * 1000000);
    if (xt.nsec >= static_cast<int>(1000000000))
    {
        ++xt.sec;
        xt.nsec -= 1000000000;
    }
}

// 005ab4b0 (registry placeholder func_005ab4b0, 528 B; INFERRED name watchdog): the "ScriptContext Timeout" thread
// body that setTimeout 005ae8f0 starts with boost::bind(&ScriptContext::watchdog, shared_ptr<ScriptContext>).
// While the context has a parent (+0x104) it waits on exeCondition (+0x1d8) under exeMutex (+0x1d0): timed by the
// last timeout * 1010.0 (00834558) ms (at least 1) when positive, else untimed. Then, under the mutex again, while
// exeTime0 (+0x1b8) is set the remaining time is exeTime1 (+0x1c0) - getLocalTime 00508410; once it runs out the
// timeout restarts at exeTime0 and InterlockedExchange(&exeState +0x1c8, 1) == 0 increments the timed-out counter
// 00976b78 (InterlockedIncrement). Without a timeout it waits untimed (-1.0, 0081cde0).
void ScriptContext::watchdog()
{
    double timeout = exeTime0;

    while (getParent())
    {
        {
            boost::mutex::scoped_lock lock(exeMutex);

            if (timeout > 0)
            {
                boost::xtime xt;
                to_time(std::max(1, static_cast<int>(timeout * 1010.0)), xt);
                exeCondition.timed_wait(lock, xt);
            }
            else
            {
                exeCondition.wait(lock);
            }
        }

        {
            boost::mutex::scoped_lock lock(exeMutex);

            if (exeTime0 != 0)
            {
                timeout = exeTime1 - G3D::System::getLocalTime();

                if (timeout <= 0)
                {
                    timeout = exeTime0;

                    if (InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 1) == 0)
                        InterlockedIncrement(&timedOutScripts);
                }
            }
            else
            {
                timeout = -1.0;
            }
        }
    }
}

// 005b0710 (Listener<RunService, Heartbeat> slot: this is the listener subobject at +0x134, globalState at +4,
// nextPendingScripts +0x4c, yieldEvent +0x74, exeTime0/exeTime1/exeState +0x84/+0x8c/+0x94). The donor body plus
// the 2008 timeout prefix: fldz/fcomp exeTime0/test ah,5 (exeTime0 > 0) -> exeTime1 = getLocalTime 00508410 +
// exeTime0; InterlockedExchange(&exeState, 0) == 1 -> InterlockedDecrement(00976b78). Then second_clock::local_time
// (create_time 0055e7d0) >= nextPendingScripts -> startPendingScripts 005b0590 and + 1 s (0xf4240 ticks,
// add_time_duration 0055d780); YieldingThreads::resume 00621590; lua_gc(globalState, LUA_GCSTEP, 1) 00612a80.
void ScriptContext::onEvent(const RunService* source, Heartbeat event)
{
    if (exeTime0 > 0)
        exeTime1 = G3D::System::getLocalTime() + exeTime0;

    if (InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 0) == 1)
        InterlockedDecrement(&timedOutScripts);

    boost::posix_time::ptime t(boost::posix_time::second_clock::local_time());

    if (t >= nextPendingScripts)
    {
        startPendingScripts();
        nextPendingScripts = boost::posix_time::second_clock::local_time() + boost::posix_time::seconds(1);
    }

    if (yieldEvent)
        yieldEvent->resume(event);

    if (globalState)
        lua_gc(globalState, LUA_GCSTEP, 1);
}

// 005b0590 (called by onEvent(Heartbeat) 005b0710 and 005b06a0): the donor body. scriptsDisabled (+0x1ac) skips it;
// the pendingScripts (+0x188) copy (vector copy constructor 005acb00), erase(begin, end) 00412180 and
// std::for_each 005ac4f0 of boost::bind(&ScriptContext::startScript 005affa0, this, _1) over the copy.
void ScriptContext::startPendingScripts()
{
    if (!scriptsDisabled)
    {
        std::vector<boost::shared_ptr<Script> > copy(pendingScripts);
        pendingScripts.erase(pendingScripts.begin(), pendingScripts.end());
        std::for_each(copy.begin(), copy.end(), boost::bind(&ScriptContext::startScript, this, _1));
    }
}

// 005aeaf0: "io" opens only when DebugSettings::ioEnabled (+0x131); settings() 005adc60 is the "settings" global.
void ScriptContext::setThreadIdentity(lua_State* thread, Security::Identities identity)
{
    lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_IDENTITY);
    lua_pushinteger(thread, identity);
    lua_settable(thread, LUA_GLOBALSINDEX);

    if (DebugSettings::singleton().ioEnabled)
    {
        lua_pushcfunction(thread, luaopen_io);
        lua_pushstring(thread, LUA_IOLIBNAME);
        lua_call(thread, 1, 0);
    }

    lua_pushstring(thread, "settings");
    lua_pushcfunction(thread, ScriptContext::settings);
    lua_settable(thread, LUA_GLOBALSINDEX);
}

// 005adc60
int ScriptContext::settings(lua_State* thread)
{
    Security::Context::current().requirePermission(Security::Administrator, "settings()");
    Lua::ObjectBridge::push(thread, GlobalSettings::singleton());
    return 1;
}

// 005ad8c0
ScriptContext::ScriptImpersonator::ScriptImpersonator(lua_State* thread)
    : Security::Impersonator(getThreadIdentity(thread))
{
}

namespace RBX
{
    namespace Lua
    {
        // 005a85b0 (typed on_tostring of the EnumItem bridge, called by the lua_CFunction thunk 005a8b90 that the
        // registry names after CoordinateFrame): G3D::format 00509b10 of "Enum.%s.%s" 00834378 with the owner enum's
        // name (Item +8 -> Descriptor::name +4) and the item's own name (+4), lua_pushstring 00612280, return 1.
        template<>
        int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
        {
            std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
            lua_pushstring(L, name.c_str());
            return 1;
        }

        // 005a9e00 (registry placeholder func_005a9e00, 40 B): the Enums bridge's __tostring thunk (pushed by its
        // registerClass at 005aac95) inlines this specialization: getObject 1 (luaL_checkudata with className 0095b1d4)
        // and lua_pushstring 00612280 of the literal "Enums" 00834370, return 1.
        template<>
        int Bridge<AllEnumDescriptorsPtr, false>::on_tostring(const AllEnumDescriptorsPtr& object, lua_State* L)
        {
            lua_pushstring(L, "Enums");
            return 1;
        }

        // 005a9ef0 (registry placeholder func_005a9ef0, 76 B): the Enum bridge's __tostring thunk (registerClass
        // 005aad65) inlines this specialization: lua_pushstring of the descriptor's name (Descriptor::name +4 -> the
        // Name's std::string at +4, both _Bx branches), return 1.
        template<>
        int Bridge<EnumDescriptorPtr, false>::on_tostring(const EnumDescriptorPtr& object, lua_State* L)
        {
            lua_pushstring(L, object->name.c_str());
            return 1;
        }

        template class Bridge<G3D::CoordinateFrame, true>;
        template class Bridge<G3D::Vector3, true>;
        template class Bridge<G3D::Color3, true>;
        template class Bridge<BrickColor, true>;
        template class Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>;
        template class Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>;
        template class Bridge<boost::signals::connection, true>;
        template class Bridge<ThreadRef::NodePtr, true>;
        template class Bridge<AllEnumDescriptorsPtr, false>;
        template class Bridge<EnumDescriptorPtr, false>;
        template class Bridge<EnumDescriptorItemPtr, false>;
        template class SingletonBridge<AllEnumDescriptorsPtr>;
        template class SingletonBridge<EnumDescriptorPtr>;
        template class SingletonBridge<EnumDescriptorItemPtr>;
        template class SharedPtrBridge<Reflection::DescribedBase>;
        template class SharedPtrBridge<Reflection::SignalInstance>;
        template bool Bridge<G3D::CoordinateFrame, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<G3D::Vector3, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<G3D::Color3, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<BrickColor, true>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::getValue<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
        template bool SharedPtrBridge<Reflection::DescribedBase>::getPtr<Reflection::Value>(lua_State*, size_t, Reflection::Value&);
    }
}
