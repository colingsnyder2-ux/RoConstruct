// =============================================================================
// LuaAtomicClasses__LuaBridge2008Instance.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/LuaAtomicClasses__LuaBridge2008Instance.cpp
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

#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#ifdef NATIVE_LUABRIDGE_PENDING
#include "script/LuaArguments.h"
#endif
#include "script/ThreadRef.h"
#include "util/Sound.h"
#include "util/TextureId.h"
#include "util/standardout.h"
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

void RBX::Lua::newweaktable(lua_State* L, const char* mode)
{
	lua_newtable(L);
	lua_pushvalue(L, -1);
	lua_setmetatable(L, -2);
	lua_pushliteral(L, "__mode");
	lua_pushstring(L, mode);
	lua_settable(L, -3);
}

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
			instance->setParent(parent.get());
	}

	ObjectBridge::push(thread, instance);

	return 1;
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

				// STOPGAP: setParent2(shared_ptr) -> setParent(raw) so Lua obj.Parent = x actually parents!
				instance->setParent(parent.get());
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
// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void Property::setValue<std::string>(const std::string&);
template void Property::setValue<Soundscape::SoundId>(const Soundscape::SoundId&);
template void Property::setValue<TextureId>(const TextureId&);
template void Property::setValue<Lua::FunctionRef>(const Lua::FunctionRef&);
template void Property::setValue<boost::shared_ptr<Instance> >(const boost::shared_ptr<Instance>&);
template void Property::setValue<boost::shared_ptr<DescribedBase> >(const boost::shared_ptr<DescribedBase>&);
}}

template class RBX::Lua::Bridge<G3D::CoordinateFrame,1>;
template class RBX::Lua::Bridge<G3D::Vector3,1>;
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>,0>;
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>;
template class RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>;
template class RBX::Reflection::TypedPropertyDescriptor<G3D::CoordinateFrame>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::ContentId>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::Lua::FunctionRef>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>;
template class RBX::Reflection::TypedPropertyDescriptor<boost::shared_ptr<RBX::Instance> >;
template class RBX::Reflection::TypedPropertyDescriptor<boost::shared_ptr<RBX::Reflection::DescribedBase> >;
template class RBX::Reflection::TypedPropertyDescriptor<boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > const > >;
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
