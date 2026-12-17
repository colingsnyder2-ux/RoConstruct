// =============================================================================
// ScriptContext.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContext.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/NativeContentProvider.h"
#include "script/ScriptContext.h"
#include "lauxlib.h"
#include "script/ScriptEvent.h"
#include "util/RunStateOwner.h"
#include "util/StandardOut.h"

namespace RBX
{
	namespace Lua
	{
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

	int ScriptContext::time(lua_State* L)
	{
		lua_pushnumber(L, getContext(L).runService->gameTime());
		return 1;
	}

	int ScriptContext::printidentity(lua_State* L)
	{
		if (lua_isstring(L, -1))
			StandardOut::singleton()->print(MESSAGE_OUTPUT, "%s %d", lua_tostring(L, -1), Security::Context::current().identity);
		else
			StandardOut::singleton()->print(MESSAGE_OUTPUT, "Current identity is %d", Security::Context::current().identity);
		return 0;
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

unsigned int RBX::ScriptContext::getThreadCount() const
{
	void* p = globalState;
	if (p != 0) {
		return **(int**)((char*)p - 0xc);
	}
	return 0;
}

#include "util/Name.h"

namespace RBX
{

	void ScriptContext::call(const Lua::FunctionRef& f, boost::function1<unsigned int, lua_State*, std::allocator<boost::function_base> > pushArguments, boost::function2<void, lua_State*, unsigned int, std::allocator<boost::function_base> > readResults)
	{
		if (f.empty())
			throw std::runtime_error("Cannot call a nil function");
		Lua::lua_pushfunction(f.thread(), f);
		resume(f.thread(), pushArguments, readResults);
	}

}

#include "script/Script.h"

using namespace RBX;

void ScriptContext::addScript(Script* script)
{
	if (scripts.insert(script).second == true)
	{
		if (!script->isDisabled())
			startScript(shared_from(script));
	}
}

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

#include "reflection/reflection.h"

namespace RBX
{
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

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::date_time::counted_time_rep<boost::posix_time::millisec_posix_time_system_config>;
template class boost::scoped_ptr<RBX::Lua::YieldingThreads>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Script *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::shared_ptr<RBX::Script> > >;
template class std::_Tree<std::_Tset_traits<RBX::Script *,std::less<RBX::Script *>,std::allocator<RBX::Script *>,0> >;
template class std::_Vector_val<RBX::Lua::YieldingThreads::WaitingThread,std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >;
template class std::allocator<RBX::Script *>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<RBX::Script *,std::less<RBX::Script *>,std::allocator<RBX::Script *>,0> >::_Node *>;

namespace RBX
{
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

	// INFERRED: sub_005a88d0 (placeholder name for 005a88d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

	boost::shared_ptr<Instance>& sub_005a88d0(lua_State* L, unsigned int index)
	{
		return Lua::Bridge<boost::shared_ptr<Instance>, true>::getObject(L, index);
	}

}

struct S;

int __cdecl invoke(S* s, int x)
{
	return (*reinterpret_cast<int (__cdecl **)(int)>(s))(x);
}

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

template<>
inline bool RBX::Reflection::TypedPropertyDescriptor<int>::equalValues(
	const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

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
					StandardOut::singleton()->print(
					MESSAGE_WARNING,
					"%s should not be a child of %s",
					instance->getName().c_str(),
					parent->getName().c_str());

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

#ifdef NATIVE_LUABRIDGE_PENDING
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

int ObjectBridge::callMemberFunction(lua_State* L)
{
	const Reflection::FunctionDescriptor* fd =
		static_cast<const Reflection::FunctionDescriptor*>(lua_touserdata(L, lua_upvalueindex(1)));

	// INFERRED: the 2008 security value is used directly as a Security::Permissions (cmp [fd+0x10], 0 then pushed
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

namespace RBX { namespace Lua {
		template bool Bridge<EnumDescriptorItemPtr, false>::getValue<EnumDescriptorItemPtr>(lua_State*, size_t,
			EnumDescriptorItemPtr&);
		template bool SharedPtrBridge<Reflection::DescribedBase>::getPtr<boost::shared_ptr<Reflection::DescribedBase> >(
			lua_State*, size_t, boost::shared_ptr<Reflection::DescribedBase>&);
}}
template ContentId Reflection::TypedPropertyDescriptor<ContentId>::getValue(const Reflection::DescribedBase*) const;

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

template class RBX::Lua::Bridge<G3D::CoordinateFrame,1>;
template class RBX::Lua::Bridge<G3D::Vector3,1>;
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>;
template class RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>;
template class RBX::Reflection::TypedPropertyDescriptor<G3D::CoordinateFrame>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::ContentId>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>;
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
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::string >::GetSet>;

// INFERRED: sub_005a8ec0 (placeholder name for 005a8ec0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <lua.h>

namespace RBX
{
	namespace Lua
	{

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

#include "Network/API.h"

namespace RBX
{

}

#include "reflection/type.h"
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>
#include <vector>

namespace RBX { class Instance; }

template boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >
	RBX::Reflection::Value::cast<boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > > >() const;

// INFERRED: the body at 0x49eef0 only runs the Network::Peer base constructor and stores vtable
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

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_0042dde0()
	{
		return Creatable<Instance>::create<ScriptContext>();
	}

}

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

#include "content-cache-inline/util/NativeContentProvider.h"

namespace RBX
{
	template const Name& Name::declare<sContentProvider>();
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

template RBX::DescribedCreatable<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::DescribedCreatable();

template R::ClassDescriptor& R::Described<RBX::ScriptContext, RBX::sScriptContext,
	RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext> >::classDescriptor();

template const RBX::Name& RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::getClassName() const;

template R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::BoundFuncDesc(
	R::BoundFuncDesc<RBX::ScriptContext, void(double), 1>::FunctionSig, const char*, const char*,
	R::FunctionDescriptor::Security);

template boost::scoped_ptr<RBX::Lua::YieldingThreads>::~scoped_ptr();

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::ScriptContext>,
	boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::ScriptContext> > > > ScriptContextSharedBind;
template struct boost::detail::function::void_function_obj_invoker0<ScriptContextSharedBind, void>;
template struct boost::detail::function::functor_manager<ScriptContextSharedBind, std::allocator<boost::function_base> >;

#ifdef SCRIPTCONTEXT_HEADER_DECLARES_ONHOOK
// 008346a8 (runtime_error(const string&) 00409d50, _CxxThrowException with 008d1bc8). INFERRED: the name onHook.
namespace RBX
{
	// dedup: RBX::ScriptContext::onHook defined in client_app_util_UtilMiscG.cpp.obj

}
#endif

// INFERRED: sub_004096a0 (placeholder name for 004096a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_004096a0()
	{
		return Creatable<Instance>::create<Selection>();
	}

}

#include "reflection/Metadata.h"

namespace RBX
{

	template boost::shared_ptr<Reflection::Metadata::Classes> __cdecl Creatable<Instance>::create<Reflection::Metadata::Classes>();

}

// INFERRED: sub_005c3370 (placeholder name for 005c3370 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/BodyColors.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_005c3370()
	{
		return Creatable<Instance>::create<BodyColors>();
	}

}

typedef boost::shared_ptr<RBX::RunService> SA;
typedef boost::shared_ptr<RBX::DataModel> SB;
typedef void (*Fn)(SA, SB, int, int);

template boost::_bi::bind_t<void, Fn, boost::_bi::list_av_4<SA, SB, boost::arg<1>, boost::arg<2> >::type>
	boost::bind<void, SA, SB, int, int, SA, SB, boost::arg<1>, boost::arg<2> >(Fn, SA, SB, boost::arg<1>, boost::arg<2>);

#include <map>
#include <set>
#include <list>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/weak_ptr.hpp>

template class boost::_bi::bind_t<void,void (__cdecl*)(boost::shared_ptr<void>,boost::shared_ptr<void>),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<void> >,boost::_bi::value<boost::shared_ptr<void> > > >;

namespace RBX
{

	template<>
	template<>
	inline boost::shared_ptr<Reflection::Metadata::Properties> Creatable<Instance>::create<Reflection::Metadata::Properties>() // dnr: inline (select-any) so the header-side implicit copies and this one fold (LNK4006 dup cut)
	{
		return boost::shared_ptr<Reflection::Metadata::Properties>(new Reflection::Metadata::Properties(), Deleter());
	}

}

#include "lua/LuaBridge.h"
#include "v8datamodel/BrickColor.h"

template class RBX::Lua::Bridge<RBX::BrickColor, true>;
template bool RBX::Lua::Bridge<RBX::BrickColor, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

#include "script/LuaAtomicClasses.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "G3D/System.h"
#include "lua.h"
#include "boost/bind.hpp"

using namespace RBX;
