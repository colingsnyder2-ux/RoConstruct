// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/shared_ptr.hpp>
#include <intrin.h>
#include <stdlib.h>
#include "v8tree/Instance.h"
#include "Network/Player.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/TimerService.h"
#include "reflection/reflection.inl"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/Service.inl"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/SpawnerService.h"
#include "util/Object.inl"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/UserController.h"

boost::shared_ptr<RBX::Instance> RBX::ServiceProvider::findServiceByClassName(const Name& name) const
{
	std::map<const Name*, boost::shared_ptr<Instance> >::const_iterator it = serviceMap.find(&name);
	if (it != serviceMap.end())
		return it->second;
	return boost::shared_ptr<Instance>();
}

template class std::_Tmap_traits<RBX::Name const*, boost::shared_ptr<RBX::Instance>, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, boost::shared_ptr<RBX::Instance> > >, 0>;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, boost::shared_ptr<RBX::Instance>, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, boost::shared_ptr<RBX::Instance> > >, 0> >;

namespace RBX
{
	void ServiceProvider::onChildAdded(Instance* child) // 00572ca0 (272 B)
	{
		if (dynamic_cast<Service*>(child))
		{
			// Trial 3: Name::operator!=(const Name&): the argument (getNullName) is evaluated before the object, as in
			// the binary. Rejected: trial 1 (&child->getClassName() != &Name::getNullName()) and trial 2 (operands
			// swapped) both called getClassName first (273 B).
			if (child->getClassName() != Name::getNullName())
				serviceMap[&child->getClassName()] = shared_from(child);
			Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded(child));
		}
	}

	void ServiceProvider::onChildRemoving(Instance* child) // 00572b40 (120 B)
	{
		std::map<const Name*, boost::shared_ptr<Instance> >::iterator iter = serviceMap.find(&child->getClassName());
		if (iter != serviceMap.end())
			Notifier<ServiceProvider, ServiceRemoving>::raise(ServiceRemoving(child));
	}

	Instance* ServiceProvider::create(Instance* context, const Name& name)
	{
		ServiceProvider* provider = NULL;
		for (Instance* item = context; item != NULL; item = item->getParent())
		{
			provider = dynamic_cast<ServiceProvider*>(item);
			if (provider)
				break;
		}
		if (!provider)
			return NULL;

		boost::shared_ptr<Instance> child = provider->createChild(name);
		if (child)
			child->setParent(provider);

		return child.get();
	}

	boost::shared_ptr<Instance> ServiceProvider::findServiceByClassNameString(std::string className)
	{
		const Name& name = Name::lookup(className);
		if (&Name::getNullName() == &name)
			throw std::runtime_error(G3D::format("'%s' is not a valid Service name", className.c_str()));
		return shared_from(create(this, name));
	}

	void ServiceProvider::onAddListener(Listener<ServiceProvider, ServiceAdded>* listener) const
	{
		// The 2008 Instance exposes the CopyOnWrite children member (+0x108) in place of the 2007 getChildren().
		if (children)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = children->begin(); iter != end;
			    ++iter)
			{
				if (dynamic_cast<Service*>(iter->get()))
				{
					Notifier<ServiceProvider, ServiceAdded>::raise(iter->get(), listener);
				}
			}
		}
	}

	void ServiceProvider::clearServices() // 00572db0 (129 B)
	{
		serviceArray.clear();
		serviceMap.clear();
	}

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

size_t (RBX::Instance::* const numChildrenOutOfLine)() const = &RBX::Instance::numChildren;
void (RBX::Network::Player::* const setUnder13OutOfLine)(bool) = &RBX::Network::Player::setUnder13;
void (RBX::Network::Player::* const setSuperSafeChatOutOfLine)(bool) = &RBX::Network::Player::setSuperSafeChat;

template<>
inline bool RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::equalValues(
    const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::TypedPropertyDescriptor(
    RBX::Reflection::ClassDescriptor&, const char*, const char*,
    std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::GetSet>,
    RBX::Reflection::PropertyDescriptor::Functionality);
template boost::shared_ptr<RBX::ModelInstance> boost::shared_dynamic_cast<RBX::ModelInstance, RBX::Instance>(
    const boost::shared_ptr<RBX::Instance>&);

template class RBX::Reflection::PropDescriptor<RBX::Network::Player, std::string>::GetSetImpl<
    std::string (RBX::Network::Player::*)() const, void (RBX::Network::Player::*)(const std::string&)>;

template class boost::any::holder<RBX::BrickColor>;
template bool RBX::Reflection::Value::isType<RBX::BrickColor>() const;
template boost::any& boost::any::operator= <RBX::BrickColor>(const RBX::BrickColor&);
template const RBX::BrickColor& boost::any_cast<const RBX::BrickColor&>(const boost::any&);
template RBX::Reflection::Value& RBX::Reflection::Value::operator= <RBX::BrickColor>(const RBX::BrickColor&);
template RBX::Backpack* RBX::Instance::findFirstChildOfType<RBX::Backpack>() const;
template boost::shared_ptr<RBX::Backpack> RBX::Creatable<RBX::Instance>::create<RBX::Backpack>();
template boost::shared_ptr<RBX::TimerService> RBX::Creatable<RBX::Instance>::create<RBX::TimerService>();
template class RBX::DescribedCreatable<RBX::Network::Player, RBX::Instance, RBX::Network::sPlayer>;
template class RBX::Reflection::TypedPropertyDescriptor<bool>;
template class RBX::Reflection::TypedPropertyDescriptor<
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > >;
template class boost::function0<void, std::allocator<boost::function_base> >;
template class boost::function0<void, std::allocator<void> >;
template class boost::shared_ptr<RBX::Backpack>;
template class boost::shared_ptr<RBX::ModelInstance>;
template class boost::shared_ptr<RBX::TimerService>;
template class boost::weak_ptr<RBX::Instance>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<bool>::GetSet>;
template class std::deque<boost::function<void __cdecl(void), std::allocator<void> >,
    std::allocator<boost::function<void __cdecl(void), std::allocator<void> > > >;

// ---- merged from ServiceProviderMembersBoot.cpp ----
namespace RBX
{
	template FlagStandService* ServiceProvider::create<FlagStandService>() const;
	template Lighting* ServiceProvider::create<Lighting>() const;

	// INFERRED: Workspace has no default constructor (Workspace(IDataState*)); create<Workspace>() can only find the existing one.
	template<>
	Workspace* ServiceProvider::create<Workspace>() const
	{
		return find<Workspace>();
	}

	template GeometryService* ServiceProvider::find<GeometryService>() const;
	template Lighting* ServiceProvider::find<Lighting>() const;
}

// ---- merged from ServiceProviderSpawnCreate.cpp ----
namespace RBX
{
	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->create<Class>();
		}
		return NULL;
	}

	template DebrisService* ServiceProvider::create<DebrisService>() const;                  // 005d2670
	template DebrisService* ServiceProvider::create<DebrisService>(const Instance* context); // 005d2b30
	template SpawnerService* ServiceProvider::create<SpawnerService>() const;                // 005d33a0
}

// ---- merged from ServiceCreateGeometryService.cpp ----
namespace RBX
{
	template GeometryService* ServiceProvider::create<GeometryService>() const;
}

// ---- merged from ServiceChangeHistory.cpp ----
namespace RBX
{
	extern char sChangeHistoryService[];

#ifndef SERVICE_HISTORY_CREATE_ONLY
	template<>
	inline const Name& Name::doDeclare<sChangeHistoryService>()
	{
		static const Name& name = declare(RBX::sChangeHistoryService, -1);
		return name;
	}
#endif
#ifndef SERVICE_HISTORY_CREATE_ONLY
#endif

#ifndef SERVICE_HISTORY_CREATE_ONLY

	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
#endif
#ifndef SERVICE_HISTORY_FIND_ONLY

	template ChangeHistoryService* ServiceProvider::create<ChangeHistoryService>() const;
#endif
}

// ---- merged from ServiceLookups.cpp ----
extern "C" RBX::ControllerService* __fastcall fn_0045de20(const RBX::ServiceProvider* self, int)
{
	return self->create<RBX::ControllerService>();
}

extern "C" RBX::Lighting* __fastcall fn_004b3380(const RBX::ServiceProvider* self, int)
{
	return self->find<RBX::Lighting>();
}

extern "C" RBX::RunService* __fastcall fn_00452c80(const RBX::ServiceProvider* self)
{
	return self->find<RBX::RunService>();
}

extern "C" RBX::GeometryService* __fastcall fn_006447b0(const RBX::ServiceProvider* self)
{
	return self->find<RBX::GeometryService>();
}

extern "C" RBX::ControllerService* fn_005a3330(const RBX::Instance* context)
{
	return RBX::ServiceProvider::create<RBX::ControllerService>(context);
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

// INFERRED: the CRT header does not declare this here, so declare it locally as an imported function.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: minimal local stand-ins for the types used, since no header excerpt was provided.

namespace boost
{
	void call_once(void (*f)(), long& flag);
}

extern "C" int __fastcall fn_005d2530(void* self, int unusedEdx);
extern "C" int fn_005c2e10(void* outPtr);
extern "C" int fn_005d1d70(void);
extern "C" void fn_005d2170(void);

namespace
{
	struct CountBase
	{
		virtual void dispose() = 0; // slot 0
		virtual void destroy() = 0; // slot 1
		long use_count_;
		long weak_count_;
	};

	// boost::detail::shared_count
	struct SharedCount
	{
		CountBase* pi_;
		SharedCount& assign(const SharedCount& o);

		~SharedCount()
		{
			if (pi_)
			{
				if (_InterlockedDecrement(&pi_->use_count_) == 0)
				{
					pi_->dispose();
					if (_InterlockedDecrement(&pi_->weak_count_) == 0)
						pi_->destroy();
				}
			}
		}
	};

	struct SharedHolder
	{
		RBX::Instance* px;
		SharedCount pn;
	};

	struct Elem
	{
		RBX::Instance* px;
		SharedCount pn;
	};

	long g_onceFlag;

}

// boost::detail::shared_count::operator=

extern "C" RBX::Instance* __fastcall fn_005d2670(char* self, int unusedEdx)
{
	int r = fn_005d2530(self, 0);
	if (r != 0)
		return (RBX::Instance*)r;

	SharedHolder h;
	h.pn.pi_ = 0;
	fn_005c2e10(&h);
	RBX::Instance* inst = h.px;

	boost::call_once(fn_005d2170, g_onceFlag);

	unsigned idx = (unsigned)fn_005d1d70();
	Elem* begin = *(Elem**)(self + 0x19c);
	Elem* end = *(Elem**)(self + 0x1a0);
	if (idx >= (unsigned)(end - begin))
		_invalid_parameter_noinfo();

	Elem* e = *(Elem**)(self + 0x19c) + idx;
	e->px = h.px;
	((boost::detail::shared_count*)(&e->pn))->operator=(*(const boost::detail::shared_count*)(&h.pn));

	inst->setParent((RBX::Instance*)self);
	return inst;
}
#pragma float_control(pop)
