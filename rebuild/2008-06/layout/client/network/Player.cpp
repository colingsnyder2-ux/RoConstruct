// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include <stdexcept>
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Backpack.h"
#include "util/RunStateOwner.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "security/SecurityContext.h"
#include "reflection/signal.h"
#include <G3D/System.h>
#include <G3D/Vector2.h>
#include "v8xml/XmlElement.h"
#include "v8xml/XmlSerializer.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <algorithm>
#include <sstream>
#include <boost/cast.hpp>
#include "v8tree/Instance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/Object.h"
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/any.hpp>
#include <new>
#include "reflection/property.h"
#include "reflection/type.h"
#include "reflection/reflection.h"
#include "v8tree/Service.inl"
#include "reflection/type.inl"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Teams.h"
#include "reflection/signal.inl"

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className()
	{
		return RBX::Name::declare<Name>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template<class Class>
	Class* ServiceProvider::find(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->find<Class>();
		}
		return NULL;
	}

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

	template Workspace* ServiceProvider::find<Workspace>() const;
	template SpawnerService* ServiceProvider::find<SpawnerService>() const;
	template StarterPackService* ServiceProvider::find<StarterPackService>() const;
	template TimerService* ServiceProvider::find<TimerService>() const;
	template TimerService* ServiceProvider::create<TimerService>() const;
	template Workspace* ServiceProvider::find<Workspace>(const Instance* context);
	template SpawnerService* ServiceProvider::find<SpawnerService>(const Instance* context);
	template StarterPackService* ServiceProvider::find<StarterPackService>(const Instance* context);
	template TimerService* ServiceProvider::create<TimerService>(const Instance* context);
	template Network::Players* ServiceProvider::find<Network::Players>(const Instance* context);
	template RunService* ServiceProvider::create<RunService>(const Instance* context);

	template const Name& FactoryProduct<Network::Player, Instance, Network::sPlayer>::getClassName() const;

	namespace Network
	{
		Backpack* Player::getPlayerBackpack() const
		{
			return findFirstChildOfType<Backpack>();
		}

	}

	// Template members the shared headers only declare (same definitions as Team.cpp / DecalBases.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
	{
	}

	namespace Reflection
	{
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 1>::FunctionSig function, const char* name, const char* arg1Name,
		    typename BoundFuncDesc<Class, Function, 1>::Arg1 default1, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(default1)
		{
			declareSignature(arg1Name);
		}
	}
}

using namespace RBX;
using namespace RBX::Network;

static const Security::Permissions kAdministrator2008 = static_cast<Security::Permissions>(3);

static Reflection::BoundFuncDesc<Player, void(bool), 1> loadCharacterFunction(&Player::loadCharacter, "LoadCharacter",
    "inGame", true,
    Reflection::FunctionDescriptor::AnyCaller); // 0096fe28
static Reflection::BoundFuncDesc<Player, void(void), 0> removeCharacterFunction(&Player::removeCharacter,
    "RemoveCharacter",
    Reflection::FunctionDescriptor::AnyCaller); // 0096fd28
static Reflection::BoundFuncDesc<Player, void(bool), 1> func_SetUnder13(&Player::setUnder13, "SetUnder13", "value",
    Reflection::FunctionDescriptor::AnyCaller); // 0096fd88
static Reflection::BoundFuncDesc<Player, void(bool), 1> func_SetSuperSafeChat(&Player::setSuperSafeChat,
    "SetSuperSafeChat", "value",
    Reflection::FunctionDescriptor::AnyCaller); // 0096fc08
static Reflection::RefPropDescriptor<Player, ModelInstance> prop_Character("Character", "Data", &Player::getCharacter,
    &Player::setCharacter,
    Reflection::PropertyDescriptor::STANDARD); // 0096fe70
static Reflection::PropDescriptor<Player, std::string> prop_characterAppearance("CharacterAppearance", "Data",
    &Player::getCharacterAppearance, &Player::setCharacterAppearance,
    Reflection::PropertyDescriptor::STANDARD); // 0096fe90
static Reflection::PropDescriptor<Player, int> prop_userId("userId", "Data", &Player::getUserID, &Player::setUserID,
    Reflection::PropertyDescriptor::STANDARD); // 0096fc84
static Reflection::PropDescriptor<Player, BrickColor> prop_teamColor("TeamColor", "Team", &Player::getTeamColor,
    &Player::setTeamColor,
    Reflection::PropertyDescriptor::STANDARD); // 0096fd68
static Reflection::PropDescriptor<Player, bool> prop_neutral("Neutral", "Team", &Player::getNeutral,
    &Player::setNeutral,
    Reflection::PropertyDescriptor::STANDARD);                                   // 0096fec8
static Reflection::SignalDesc<Player, void(float)> event_Idled("Idled", "time"); // 0096fc50

namespace RBX
{
	namespace Reflection
	{
		template boost::shared_ptr<DescribedBase> Value::get<boost::shared_ptr<DescribedBase> >() const;
	}

	namespace Network
	{
		void Player::onLocalPlayerNotIdle(ServiceProvider* serviceProvider)
		{
			Players* players = serviceProvider->find<Players>();
			if (players)
			{
				Player* player = players->getLocalPlayer();
				if (player && ServiceProvider::findServiceProvider(player))
					player->lastActivityTime = G3D::System::getLocalTime();
			}
		}
	}
}

static void writeMessage(const RBX::Network::AbuseReport::Message& msg, XmlElement* messages)
{
	XmlElement* message = messages->addChild(RBX::Name::declare("message", -1));
	message->setValue(msg.text);
	message->addAttribute(RBX::Name::declare("userID", -1), msg.userID);
	message->addAttribute(
	    RBX::Name::declare("guid", -1), msg.guid); // "guid" 00822700, addAttribute<std::string> 00497120
}

namespace RBX
{
	namespace Network
	{
		void AbuseReport::addMessage(const ChatMessage& cm)
		{
			int userID = cm.source ? cm.source->getUserID() : 0;
			Message m = {userID, cm.message, cm.time};
			messages.push_back(m);
		}

		worker_thread::work_result AbuseReporter::processRequests(boost::shared_ptr<data> _data, std::string abuseUrl)
		{
			try
			{
				AbuseReport r;

				{
					boost::mutex::scoped_lock lock(_data->requestSync);
					if (_data->queue.empty())
						return worker_thread::done;
					r = _data->queue.front();
				}

				std::stringstream body;

				{
					TextXmlWriter writer(body);
					XmlElement root(Name::declare("report", -1));
					root.addAttribute(Name::declare("userID", -1), r.submitterID);

					root.addChild(new XmlElement(Name::declare("comment", -1), r.comment));
					XmlElement* messages = root.addChild(new XmlElement(Name::declare("messages", -1)));
					std::for_each(r.messages.begin(), r.messages.end(), boost::bind(writeMessage, _1, messages));
					writer.serialize(&root);

					body.flush();
				}

				std::string response;

				Http(abuseUrl).post(body, false, response);
				StandardOut::singleton()->print(MESSAGE_INFO, "Posted abuse report to %s", abuseUrl.c_str());
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(
				    MESSAGE_WARNING, "Unable to post abuse report to %s. %s", abuseUrl.c_str(), e.what());
			}

			{
				boost::mutex::scoped_lock lock(_data->requestSync);
				_data->queue.pop();
			}

			return worker_thread::more;
		}
	}

	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template boost::_bi::bind_t<void, void(__cdecl*)(RBX::Network::AbuseReport::Message const&, XmlElement*),
    boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > >
    std::for_each<std::list<RBX::Network::AbuseReport::Message,
                      std::allocator<RBX::Network::AbuseReport::Message> >::_Iterator<1>,
        boost::_bi::bind_t<void, void(__cdecl*)(RBX::Network::AbuseReport::Message const&, XmlElement*),
            boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > > >(
        std::list<RBX::Network::AbuseReport::Message,
            std::allocator<RBX::Network::AbuseReport::Message> >::_Iterator<1>,
        std::list<RBX::Network::AbuseReport::Message,
            std::allocator<RBX::Network::AbuseReport::Message> >::_Iterator<1>,
        boost::_bi::bind_t<void, void(__cdecl*)(RBX::Network::AbuseReport::Message const&, XmlElement*),
            boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > >);

// INFERRED: callee is a true __thiscall member (no edx setup in the original); a member decl
// avoids the fastcall dummy-edx zeroing. Mangled name aliased to the shared fn_ symbol.
struct Chatted_Event
{
	int run(int a1, int a2, int a3);
};

#pragma comment(linker, "/alternatename:?run@Chatted_Event@@QAEHHHH@Z=_fn_00492890")

extern "C" void fn_007fb770(void);
extern Chatted_Event g_0096fca0_obj;
extern "C" int __cdecl atexit(void(__cdecl*)(void));

// INFERRED: static initializer registering the "Chatted" event (message, recipient), then atexit destructor
extern "C" void fn_007f12c0(void)
{
	g_0096fca0_obj.run((int)"Chatted", (int)"message", (int)"recipient");
	atexit(fn_007fb770);
}

extern "C" long __cdecl _InterlockedIncrement(volatile long*);

struct RefCount
{
	long unused;
	volatile long count;
};

struct Argument
{
	unsigned long value1;
	RefCount* ref1;
	unsigned long value2;
	RefCount* ref2;
	unsigned long unused;
};

extern "C" bool __cdecl fn_0060a2f0(void*);
extern "C" void __fastcall fn_00422c60(Argument* self);

// INFERRED: unknown global at 0x00821ca0 (likely a vtable / type tag); only its address is stored
extern "C" void* g_00821ca0;

struct Payload
{
	unsigned long first;
	unsigned long value1;
	RefCount* ref1;
	unsigned long value2;
	RefCount* ref2;

	__forceinline Payload(unsigned long, const Argument&);
};

__forceinline Payload::Payload(unsigned long value, const Argument& arg)
{
	first = value;
	value1 = arg.value1;
	ref1 = arg.ref1;
	if (ref1)
		_InterlockedIncrement(&ref1->count);
	value2 = arg.value2;
	ref2 = arg.ref2;
	if (ref2)
		_InterlockedIncrement(&ref2->count);
}

// INFERRED: object layout (tag at +0, payload at +8)
struct S
{
	void* tag;
	unsigned long unused;
	Payload payload;
};

// INFERRED: the five dwords after 'first' on the stack form a by-value Argument
extern "C" S* __fastcall fn_00492ea0(S* self, int unusedEdx, unsigned long first, Argument arg)
{
	self->tag = 0;
	if (!fn_0060a2f0(&first))
	{
		new (&self->payload) Payload(first, arg);
		self->tag = &g_00821ca0;
		fn_00422c60(&arg);
		return self;
	}
	self->tag = 0;
	fn_00422c60(&arg);
	return self;
}

// INFERRED: G3D-style Array<Vector4> append(const T&) with aliasing guard; layout {data,size,capacity}.

struct Vec4
{
	float x, y, z, w;
};

struct Vec4Array
{
	Vec4* data;
	int size;
	int capacity;
};

// INFERRED: __thiscall grow helper (resize to newSize, shrink flag 0), callee-clean, args (newSize, 0)

template class boost::shared_ptr<RBX::RunService>;
template class std::_Vector_iterator<boost::shared_ptr<RBX::Instance>,
    std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class std::deque<RBX::Network::AbuseReport, std::allocator<RBX::Network::AbuseReport> >;
template class RBX::Reflection::SignalDescImpl<2, void(std::string, boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TSignalDesc<void(std::string, boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::ModelInstance*>;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*> >;
template void RBX::Name::callDoDeclare<RBX::Network::sPlayer>();
template RBX::Network::Player* boost::polymorphic_cast<RBX::Network::Player*, RBX::Reflection::DescribedBase>(
    RBX::Reflection::DescribedBase*);
template RBX::Instance* boost::polymorphic_cast<RBX::Instance*, RBX::Reflection::DescribedBase>(
    RBX::Reflection::DescribedBase*);
template RBX::Camera* boost::polymorphic_cast<RBX::Camera*, RBX::Reflection::DescribedBase>(
    RBX::Reflection::DescribedBase*);
template RBX::Hole* boost::polymorphic_cast<RBX::Hole*, RBX::Reflection::DescribedBase>(
    RBX::Reflection::DescribedBase*);
template RBX::ModelInstance* boost::polymorphic_cast<RBX::ModelInstance*, RBX::Reflection::DescribedBase>(
    RBX::Reflection::DescribedBase*);
template RBX::PartInstance* boost::polymorphic_cast<RBX::PartInstance*, RBX::Reflection::DescribedBase>(
    RBX::Reflection::DescribedBase*);
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ChangeHistoryService, RBX::Instance,
    RBX::sChangeHistoryService>::Creator::create() const;

namespace
{
	void probe0048q2(boost::shared_ptr<RBX::Instance> v)
	{
		boost::any a;
		a = v;
	}
}

namespace RBX
{
	namespace Reflection
	{
		bool RefPropertyDescriptor::isWriteOnly() const
		{
			// INFERRED: 2008 body forwards through the typed descriptor's GetSet interface.
			// INFERRED: derived RefPropDescriptor stores getset at +0x1c; target body loads it there.
			typedef TypedPropertyDescriptor<DescribedBase*>::GetSet GetSet;
			const GetSet* getset = *reinterpret_cast<const GetSet* const*>(reinterpret_cast<const char*>(this) + 0x1c);
			return getset->isWriteOnly();
		}

		void RefPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const
		{
			value = getRefValue(instance);
		}

		std::string RefPropertyDescriptor::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		bool RefPropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& value) const
		{
			hasStringValue();
			return false;
		}

	}
}

void addChild(const boost::shared_ptr<RBX::ModelInstance>& parent, const boost::shared_ptr<RBX::Instance>& child);
void setAppearanceParentNull(RBX::Instance* instance);
void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);

typedef boost::_bi::bind_t<void, void (*)(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<RBX::Instance>),
    boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::ModelInstance> >, boost::arg<1> > >
    SetAppearanceParentBinder;
template SetAppearanceParentBinder std::for_each(std::vector<boost::shared_ptr<RBX::Instance> >::iterator,
    std::vector<boost::shared_ptr<RBX::Instance> >::iterator, SetAppearanceParentBinder);

namespace RBX
{
	namespace Network
	{
		void Player::rebuildBackpack()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("rebuildBackpack can only be called by the backend server");

			while (Backpack* r = findFirstChildOfType<Backpack>())
			{
				r->setParent(NULL);
			}

			boost::shared_ptr<Instance> backpack = Creatable<Instance>::create<Backpack>();
			backpack->setParent(this);

			if (StarterPackService* starterPack = ServiceProvider::find<StarterPackService>(this))
			{
				for (size_t i = 0; i < starterPack->numChildren(); i++)
				{
					boost::shared_ptr<Instance> copy = starterPack->getChild(i)->clone();
					copy->setParent(backpack.get());
				}
			}
		}

		void Player::loadCharacter(bool inGame)
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (!workspace)
				throw std::runtime_error("LoadCharacter can only be called when Player is in the world");

			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("LoadCharacter can only be called by the backend server");

			std::vector<boost::shared_ptr<Instance> > instances;
			ServiceProvider::create<ContentProvider>(this)->load(
			    ContentId::fromAssets("fonts\\character.rbxm"), instances);

			if (instances.size() != 1)
				throw std::runtime_error("character.rbxm should contain a Character model");

			boost::shared_ptr<ModelInstance> model = boost::shared_dynamic_cast<ModelInstance>(instances.front());
			if (!model)
				throw std::runtime_error("character.rbxm should contain a Character model");

			Humanoid* humanoid = Humanoid::modelIsCharacter(model.get());
			if (!humanoid)
				throw std::runtime_error("character.rbxm should contain a humanoid");

			{
				std::vector<boost::shared_ptr<Instance> > extraSound;
				ServiceProvider::create<ContentProvider>(this)->load(
				    ContentId::fromAssets("fonts\\humanoidSound.rbxm"), extraSound);
				std::for_each(extraSound.begin(), extraSound.end(), boost::bind(&addChild, model, _1));
			}
			{
				std::vector<boost::shared_ptr<Instance> > extraHealth;
				ServiceProvider::create<ContentProvider>(this)->load(
				    ContentId::fromAssets("fonts\\humanoidHealth.rbxm"), extraHealth);
				std::for_each(extraHealth.begin(), extraHealth.end(), boost::bind(&addChild, model, _1));
			}
			{
				std::vector<boost::shared_ptr<Instance> > extraAnimate;
				ServiceProvider::create<ContentProvider>(this)->load(
				    ContentId::fromAssets("fonts\\humanoidAnimate.rbxm"), extraAnimate);
				std::for_each(extraAnimate.begin(), extraAnimate.end(), boost::bind(&addChild, model, _1));
			}

			model->setName(getName());
			if (inGame)
				humanoid->buildJoints();
			Instance::propArchivable.setValue(model.get(), false);
			setCharacter(model.get());
			model->setParent(workspace);
			loadCharacterAppearance(!inGame);

			if (SpawnerService* spawnerService = ServiceProvider::find<SpawnerService>(this))
				spawnerService->SpawnPlayer(model, this); // 005d2b80 (declared in v8datamodel/SpawnerService.h)
			else
				workspace->moveToPoint(model.get(), G3D::Vector3(0.0f, 20.0f, 25.0f));
		}

		void Player::removeCharacterAppearance()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("RemoveCharacterAppearance can only be called by the backend server");

			if (character)
				character->for_eachChild(&setAppearanceParentNull);
		}

	}

	namespace Security
	{
		static const Permissions kPermission1 = static_cast<Permissions>(1);
		static const Permissions kPermission3 = static_cast<Permissions>(3);

		bool Context::isInRole(Identities identity, Permissions permission)
		{
			switch (identity)
			{
			case Anonymous:
			case GameScript:
				return permission == None;
			case LocalGUI:
			case CmdLine:
				return permission == None || permission == kPermission1;
			case Replicator:
				return permission == None || permission == kPermission3;
			case TrustedCOM:
			case TrustedWebService:
				return true;
			default:
				return false;
			}
		}
	}
}

// ---- merged from OnAppearanceLoaded.cpp ----
void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);

static void setAppearanceParents(boost::shared_ptr<RBX::Instance> character,
    boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	std::for_each(instances->begin(), instances->end(), boost::bind(&setAppearanceParent, character, _1));
}

void onAppearanceLoaded(boost::shared_ptr<RBX::Instance> character, boost::shared_ptr<RBX::RunService> runService,
    RBX::ContentProvider::RequestResult result,
    boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	if ((int)result == 1) // INFERRED: ContentProvider::Succeeded == 1 (binary compares against 1)
		runService->enqueueTask(boost::bind(&setAppearanceParents, character, instances));
}

// ---- merged from NetworkCharacterEventsV3.cpp ----
namespace RBX
{
	namespace Network
	{
		void v3CharacterEventUser(Instance* i, CharacterAdded** a, CharacterRemoving** r)
		{
			*a = new CharacterAdded(i);
			*r = new CharacterRemoving(i);
		}
	}
}

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::getVariant(const DescribedBase* instance, Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = shared_from(getset->getValue(instance));
			value = sp;
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setVariant(DescribedBase* instance, const Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = value.cast<boost::shared_ptr<DescribedBase> >();
			setRefValue(instance, sp.get());
		}

#define STG3_INST(X, Y)                                                                                                \
	template bool RefPropDescriptor<X, Y>::isWriteOnly() const;                                                        \
	template void RefPropDescriptor<X, Y>::getVariant(const DescribedBase*, Value&) const;                             \
	template void RefPropDescriptor<X, Y>::setVariant(DescribedBase*, const Value&) const;

		STG3_INST(Humanoid, PartInstance)
		STG3_INST(Camera, Instance)
		STG3_INST(Network::Players, Network::Player)
		STG3_INST(Network::Player, ModelInstance)

	}
}

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setValue(DescribedBase* object, ReturnType* value) const
		{
			getset->setValue(object, value);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setRefValue(DescribedBase* object, DescribedBase* value) const
		{
			ReturnType* typed = value ? boost::polymorphic_cast<ReturnType*>(value) : NULL;
			setValue(object, typed);
		}

	}
}

namespace RBX
{
	namespace Reflection
	{

		template bool RefPropDescriptor<JointInstance, PartInstance>::isWriteOnly() const;
		template void RefPropDescriptor<JointInstance, PartInstance>::getVariant(const DescribedBase*, Value&) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::setVariant(DescribedBase*, const Value&) const;

	}
}

namespace RBX
{
	template const Name& Name::declare<sWorkspace>();
	template const Name& Name::declare<sShirtGraphic>();
	template const Name& Name::declare<sClothing>();
	template const Name& Name::declare<sPants>();
	template const Name& Name::declare<sShirt>();
	template const Name& Name::declare<sSkin>();
	template const Name& Name::declare<sTeams>();

	template size_t ServiceProvider::getClassIndex<TimerService>();
	template size_t ServiceProvider::getClassIndex<Workspace>();
	template size_t ServiceProvider::getClassIndex<SpawnerService>();
	template size_t ServiceProvider::getClassIndex<StarterPackService>();

}

template boost::signals::connection RBX::Reflection::SignalDescImpl<2,
    void(std::string, boost::shared_ptr<RBX::Instance>)>::connectGeneric(RBX::Reflection::SignalInstance*,
    RBX::Reflection::GenericSlotWrapper*, boost::signals::connect_position) const;

template void G3D::Array<G3D::Rect2D>::append(const G3D::Rect2D&);

#include "util/Region2.h"
#include "v8datamodel/TimerService.h"
#include "humanoid/Humanoid2008.h"

// ---- merged from NetworkPlayer.cpp ----
namespace RBX { namespace Network { char sPlayer[] = "Player"; } }
using namespace RBX;
using namespace RBX::Network;
Reflection::BoundProp<bool, 1> Player::prop_Under13(
    "Under13", "Data", &Player::under13, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<bool, 1> Player::prop_SuperSafeChat("SuperSafeChat", "Data", &Player::superSafeChat,
    Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerRequestLow("ServerRequestLow", "DPHYS",
    &Player::serverRequestLow,
    Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerRequestHigh("ServerRequestHigh", "DPHYS",
    &Player::serverRequestHigh,
    Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerDemandLow("ServerDemandLow", "DPHYS",
    &Player::serverDemandLow,
    Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerDemandHigh("ServerDemandHigh", "DPHYS",
    &Player::serverDemandHigh,
    Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ClientSimulateLow("ClientSimulateLow", "DPHYS",
    &Player::clientSimulateLow,
    Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ClientSimulateHigh("ClientSimulateHigh", "DPHYS",
    &Player::clientSimulateHigh,
    Reflection::PropertyDescriptor::STREAMING);
Reflection::SignalDesc<Player, void(std::string, boost::shared_ptr<Instance>)> Player::event_Chatted(
    "Chatted", "message", "recipient");
namespace RBX {
namespace Network {
struct PlayerIdleBox
		{
			G3D::Vector2 low;
			G3D::Vector2 high;

			PlayerIdleBox(const G3D::Vector2& l, const G3D::Vector2& h) : low(l), high(h) {}
		};

		Player::Player()
		    : teamColor(BrickColor::lego_1),
		      neutral(true),
		      under13(false),
		      superSafeChat(false),
		      userId(0),
		      lastActivityTime(0.0)
		{
			Security::Context::current().requirePermission(kAdministrator2008, "create a Player");
			setName(sPlayer);

			const G3D::Vector2& center = G3D::Vector2::zero();
			PlayerIdleBox box(
			    G3D::Vector2(center.x - 0.5f, center.y - 0.5f), G3D::Vector2(center.x + 0.5f, center.y + 0.5f));
			G3D::Vector2& low = box.low;
			G3D::Vector2& high = box.high;
			{
				G3D::Vector2int16 packed(low);
				serverRequestLow = packed;
			}
			{
				G3D::Vector2int16 packed(high);
				serverRequestHigh = packed;
			}
			{
				G3D::Vector2int16 packed(low);
				serverDemandLow = packed;
			}
			{
				G3D::Vector2int16 packed(high);
				serverDemandHigh = packed;
			}
			{
				G3D::Vector2int16 packed(low);
				clientSimulateLow = packed;
			}
			{
				G3D::Vector2int16 packed(high);
				clientSimulateHigh = packed;
			}
		}

		Player::~Player()
		{
			setCharacter(NULL);
		}

		void Player::setName(const std::string& value)
		{
			Security::Context::current().requirePermission(kAdministrator2008, "set a Player's name");
			Instance::setName(value);
		}

		void Player::setTeamColor(BrickColor value)
		{
			if (value != teamColor)
			{
				teamColor = value;
				raisePropertyChanged(prop_teamColor);
			}
		}

		void Player::setNeutral(bool value)
		{
			if (value != neutral)
			{
				neutral = value;
				raisePropertyChanged(prop_neutral);
			}
		}

		void Player::setUserID(int value)
		{
			if (value != userId)
			{
				userId = value;
				raisePropertyChanged(prop_userId);
			}
		}

		void Player::removeCharacter()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("RemoveCharacter can only be called by the backend server");

			setCharacter(NULL);
		}

		void Player::setCharacterAppearance(const std::string& value)
		{
			if (value != characterAppearance)
			{
				characterAppearance = value;
				if (Players::backendProcessing(this, false))
					loadCharacterAppearance(false);

				raisePropertyChanged(prop_characterAppearance);
			}
		}

		void Player::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider && Players::backendProcessing(oldProvider, true))
				setCharacter(NULL);

			if (newProvider && Players::frontendProcessing(newProvider, true))
				onCharacterChangedFrontend();

			if (!oldProvider && Players::frontendProcessing(newProvider, true))
			{
				lastActivityTime = G3D::System::getLocalTime();
				doPeriodicIdleCheck();
			}
		}

		void Player::onCharacterChangedFrontend()
		{
			if (this == Players::findLocalPlayer(this))
			{
				Workspace* workspace = ServiceProvider::find<Workspace>(this);
				if (character.get() == NULL)
				{
					workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
					workspace->getCamera()->setDistanceFromTarget(0.0f);
					workspace->getCamera()->zoom(-1.0f);
				}
				else
				{
					workspace->getCamera()->setCameraSubject(Humanoid::modelIsCharacter(character.get()));
					workspace->getCamera()->setCameraType(Camera::CUSTOM_CAMERA);
					workspace->getCamera()->setDistanceFromTarget(13.0f);
					workspace->getCamera()->zoom(-1.0f);
					workspace->setDefaultMouseCommand();
				}
			}
		}

		void Player::doPeriodicIdleCheck()
		{
			if (ServiceProvider::findServiceProvider(this))
			{
				if (lastActivityTime != 0.0)
				{
					G3D::RealTime idleTime = G3D::System::getLocalTime() - lastActivityTime;
					if (idleTime > 120.0)
					{
						Players* players = ServiceProvider::find<Players>(this);
						if (players && players->getLocalPlayer() && Players::clientIsPresent(this, true))
							event_Idled.fire(this, static_cast<float>(idleTime));
					}
				}

				TimerService* timerService = ServiceProvider::create<TimerService>(this);
				if (timerService)
					timerService->delay(boost::bind(&Player::doPeriodicIdleCheck, shared_from(this)), 30.0);
			}
		}

		void Player::setCharacter(ModelInstance* value)
		{
			if (value != character.get())
			{
				if (character.get())
				{
					characterDiedConnection.disconnect();

					Notifier<Player, CharacterRemoving>::raise(character.get());

					if (Players::backendProcessing(this, false))
						character->setParent(NULL);

					character.reset();
				}

				if (value)
				{
					character = shared_from(value);

					Notifier<Player, CharacterAdded>::raise(character.get());

					if (Players::frontendProcessing(this, false))
						onCharacterChangedFrontend();
				}

				raisePropertyChanged(prop_Character);
			}
		}
	}

}

template void RBX::Notifier<RBX::Network::Player, RBX::Network::CharacterAdded>::raise(
    RBX::Network::CharacterAdded, RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*) const;

template void RBX::Notifier<RBX::Network::Player, RBX::Network::CharacterRemoving>::raise(
    RBX::Network::CharacterRemoving, RBX::Listener<RBX::Network::Player, RBX::Network::CharacterRemoving>*) const;


namespace RBX
{
	namespace Network
	{
		// 00489910
		G3D::Vector4 Player::getClientSimulateRegion() const
		{
			return G3D::Vector4((float)clientSimulateLow.x, (float)clientSimulateLow.y,
			    (float)clientSimulateHigh.x, (float)clientSimulateHigh.y);
		}

		// 0048b8a0
		void Player::setRegion(const G3D::Vector4& r, Reflection::BoundProp<G3D::Vector2int16, 1>& low,
		    Reflection::BoundProp<G3D::Vector2int16, 1>& high)
		{
			low.setValue(this, G3D::Vector2int16(r.xy()));
			high.setValue(this, G3D::Vector2int16(r.zw()));
		}

		// 004930d0
		void Player::buildClientRegion(Region2& region)
		{
			RunService* rs = ServiceProvider::create<RunService>(this);
			if (!rs || !character)
				return;
			PartInstance* head = Humanoid::getHeadFromCharacter(character.get());
			if (!head)
				return;
			G3D::Vector4 cur = getClientSimulateRegion();
			float w = cur.z - cur.x;
			float h = cur.w - cur.y;
			G3D::Vector2 pos = head->getCoordinateFrame().translation.xz();
			double scale = rs->physicsDutyCycle();
			if (scale > 0.3f)
			{
				w *= 0.5f;
				h *= 0.5f;
			}
			else if (scale < 0.2f)
			{
				w += 2.0f;
				h += 2.0f;
			}
			G3D::Vector2 half(w * 0.5f, h * 0.5f);
			G3D::Vector2 hi = pos + half;
			G3D::Vector2 lo = pos - half;
			G3D::Vector4 r(lo.x, lo.y, hi.x, hi.y);
			setRegion(r, prop_ClientSimulateLow, prop_ClientSimulateHigh);
			region.regions.append(r);
		}
	}
}

// ---- merged from NetworkCtor.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
using namespace RBX;
using namespace RBX::Network;

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::Network::Player>,
    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Network::Player> > > >
    FnBind;
template boost::function0<void, std::allocator<boost::function_base> >::function0(
    FnBind, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<FnBind>::value)>::value), int>::type);
