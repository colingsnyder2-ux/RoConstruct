// 2008-06 native rows of the ServiceProvider lookups the RBX::Network::Player unit instantiates, inside the
// application range 0048c000..00498000 (inactive). Verified by tests/record_native_app_unit48c_2008.py. Headers are
// read-only here.
//
//   * ServiceProvider::find<C>() const (320 B) for Workspace 00490af0, SpawnerService 00490c30, StarterPackService
//     00490d70 and TimerService 00490f10: getClassIndex<C>() (call_once 00557330 on callDoGetClassIndex<C>, then
//     doGetClassIndex<C>), serviceArray (+0x190) resize / lookup, else findServiceByClassName(C::className())
//     00572a90 and the serviceArray store;
//   * ServiceProvider::create<TimerService>() const 00492020 (228 B): find<TimerService>() 00490f10, else
//     Creatable<Instance>::create<TimerService>() 0048bcf0, the serviceArray store and setParent(this) 0055a8f0;
//   * ServiceProvider::find<C>(const Instance*) (65 B) for Workspace 00491e50, SpawnerService 00491ea0 and
//     StarterPackService 00491ef0, and create<TimerService>(const Instance*) 00492e50: the parent chain (+0x104) with
//     dynamic_cast<const ServiceProvider*> (Instance 0092907c -> ServiceProvider 0092e15c), then a tail call of the
//     member template; the same for find<Players>(const Instance*) 00491d50 (-> find<Players>() const 004125d0) and
//     create<RunService>(const Instance*) 00492e00 (-> create<RunService>() const 004530f0);
//   * FactoryProduct<Player, Instance, sPlayer>::getClassName() const 0048c480 (23 B: className(), i.e.
//     Name::declare<sPlayer>(): call_once 00557330 on callDoDeclare<sPlayer> 00406eb0, then doDeclare 00406850);
//   * Player::getPlayerBackpack() const 0048c470 (5 B: a tail jump to findFirstChildOfType<Backpack>() 0048bb80);
//     Network/Player.h declares it ("2008 body not located"); its evidence name is
//     ?getPlayerBackpack@Player@Network@RBX@@QBEPAVBackpack@3@XZ.
// v8tree/Service.h and util/Object.h declare these templates without bodies; the definitions below are the ones
// native-classes/ServiceProvider.cpp (find / create / getClassIndex / className) and AppUnit588_2008RootInstance.cpp
// (the const Instance* forms) use.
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

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className() { return RBX::Name::declare<Name>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template<class Class> Class* ServiceProvider::find(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->find<Class>();
		}
		return NULL;
	}

	template<class Class> Class* ServiceProvider::create(const Instance* context)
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
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::RunService>;
template class std::_Vector_iterator<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class std::deque<RBX::Network::AbuseReport,std::allocator<RBX::Network::AbuseReport> >;

// 2008-06 native RBX::Network::Player (inactive); evidence in native-headers/Network/Player.h.
// Verified by tests/record_native_network_player.py. Network/Players.h and v8datamodel/ModelInstance.h
// do not compile against the 2008 const-char-array DescribedCreatable; the recorder supplies
// declaration-only stand-ins (tests/NativeNetworkPlayerPlayers.h, tests/NativeTeamPendingModel.h).
// /fp:fast: doPeriodicIdleCheck 00494650 stores the double idle time straight to the float argument (fld 004946ba /
// fstp dword [esp] 004946c2), without the /fp:precise rounding spill of the explicit float conversion.
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "security/SecurityContext.h"
#include "reflection/signal.h"
#include <G3D/System.h>
#include <G3D/Vector2.h>

namespace RBX
{
	namespace Network
	{
		char sPlayer[] = "Player"; // 00934d38 (.data; setName in the constructor 00493da0)
	}

	// Template members the shared headers only declare (same definitions as Team.cpp / DecalBases.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}


	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	namespace Reflection
	{
		// Declared (not defined) in reflection/reflection.h; LoadCharacter 004929c0 is its instance.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 1>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 1>::Arg1 default1,
			Security security)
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

// The 2008 requirePermission calls in this unit (00493da0, 004937c0) push permission 3; the donor
// security/SecurityContext.h enum only has None = 0 and Administrator = 1 (proposal in the recorder).
static const Security::Permissions kAdministrator2008 = static_cast<Security::Permissions>(3);

// Dynamic initializers 007f0f40..007f12f0, in this order.
static Reflection::BoundFuncDesc<Player, void(bool), 1> loadCharacterFunction(&Player::loadCharacter, "LoadCharacter", "inGame", true, Reflection::FunctionDescriptor::AnyCaller); // 0096fe28
static Reflection::BoundFuncDesc<Player, void(void), 0> removeCharacterFunction(&Player::removeCharacter, "RemoveCharacter", Reflection::FunctionDescriptor::AnyCaller); // 0096fd28
static Reflection::BoundFuncDesc<Player, void(bool), 1> func_SetUnder13(&Player::setUnder13, "SetUnder13", "value", Reflection::FunctionDescriptor::AnyCaller); // 0096fd88
static Reflection::BoundFuncDesc<Player, void(bool), 1> func_SetSuperSafeChat(&Player::setSuperSafeChat, "SetSuperSafeChat", "value", Reflection::FunctionDescriptor::AnyCaller); // 0096fc08
static Reflection::RefPropDescriptor<Player, ModelInstance> prop_Character("Character", "Data", &Player::getCharacter, &Player::setCharacter, Reflection::PropertyDescriptor::STANDARD); // 0096fe70
static Reflection::PropDescriptor<Player, std::string> prop_characterAppearance("CharacterAppearance", "Data", &Player::getCharacterAppearance, &Player::setCharacterAppearance, Reflection::PropertyDescriptor::STANDARD); // 0096fe90
static Reflection::PropDescriptor<Player, int> prop_userId("userId", "Data", &Player::getUserID, &Player::setUserID, Reflection::PropertyDescriptor::STANDARD); // 0096fc84
Reflection::BoundProp<bool, 1> Player::prop_Under13("Under13", "Data", &Player::under13, Reflection::PropertyDescriptor::STREAMING); // 0096fee4
Reflection::BoundProp<bool, 1> Player::prop_SuperSafeChat("SuperSafeChat", "Data", &Player::superSafeChat, Reflection::PropertyDescriptor::STREAMING); // 0096fcd4
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerRequestLow("ServerRequestLow", "DPHYS", &Player::serverRequestLow, Reflection::PropertyDescriptor::STREAMING); // 0096fe08
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerRequestHigh("ServerRequestHigh", "DPHYS", &Player::serverRequestHigh, Reflection::PropertyDescriptor::STREAMING); // 0096fdec
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerDemandLow("ServerDemandLow", "DPHYS", &Player::serverDemandLow, Reflection::PropertyDescriptor::STREAMING); // 0096fd0c
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerDemandHigh("ServerDemandHigh", "DPHYS", &Player::serverDemandHigh, Reflection::PropertyDescriptor::STREAMING); // 0096feac
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ClientSimulateLow("ClientSimulateLow", "DPHYS", &Player::clientSimulateLow, Reflection::PropertyDescriptor::STREAMING); // 0096fdd0
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ClientSimulateHigh("ClientSimulateHigh", "DPHYS", &Player::clientSimulateHigh, Reflection::PropertyDescriptor::STREAMING); // 0096fcf0
static Reflection::PropDescriptor<Player, BrickColor> prop_teamColor("TeamColor", "Team", &Player::getTeamColor, &Player::setTeamColor, Reflection::PropertyDescriptor::STANDARD); // 0096fd68
static Reflection::PropDescriptor<Player, bool> prop_neutral("Neutral", "Team", &Player::getNeutral, &Player::setNeutral, Reflection::PropertyDescriptor::STANDARD); // 0096fec8
Reflection::SignalDesc<Player, void(std::string, boost::shared_ptr<Instance>)> Player::event_Chatted("Chatted", "message", "recipient"); // 0096fca0 (class static: Players::addChatMessage 0049d630 fires it)
static Reflection::SignalDesc<Player, void(float)> event_Idled("Idled", "time"); // 0096fc50

namespace RBX
{
	namespace Network
	{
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

			// 00493da0 converts Vector2::zero() +/- 0.5 to the six DPHYS regions (Vector2int16(const Vector2&)
			// 005122d0, each through its own stack temporary). Open: the x87 order of the four sums differs.
			const G3D::Vector2& center = G3D::Vector2::zero();
			float x1 = center.x + 0.5f;
			float y1 = center.y + 0.5f;
			float x0 = center.x - 0.5f;
			float y0 = center.y - 0.5f;
			G3D::Vector2 low(x0, y0);
			G3D::Vector2 high(x1, y1);
			{ G3D::Vector2int16 region(low); serverRequestLow = region; }
			{ G3D::Vector2int16 region(high); serverRequestHigh = region; }
			{ G3D::Vector2int16 region(low); serverDemandLow = region; }
			{ G3D::Vector2int16 region(high); serverDemandHigh = region; }
			{ G3D::Vector2int16 region(low); clientSimulateLow = region; }
			{ G3D::Vector2int16 region(high); clientSimulateHigh = region; }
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

		// 00494650: exact with /fp:fast (see the flags line). Rejected first: dropping the static_cast<float> (the
		// implicit conversion keeps the same /fp:precise spill).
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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::SignalDescImpl<2,void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::ModelInstance *>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Network::Player,RBX::Network::CharacterAdded> *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::Network::Player,RBX::Network::CharacterRemoving> *> >;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::Network::sPlayer>();


// 004917f0 (registry placeholder func_004917f0): Reflection::Value::get<boost::shared_ptr<DescribedBase> >() const, the
// only caller RefPropertyDescriptor::setVariant 005da5b0 (OgreAuto_RBX_Reflection_RefPropertyDescriptor.cpp): typeid
// 00937010 compare, any_cast 00491690, else convert 0056f3b0 on a copy. reflection/type.h declares get<T> only; same
// template body as Inferred_0056f0b0.cpp / SoundValueGet.cpp / AppUnit57C_2008ModelInstance.cpp.
namespace RBX { namespace Reflection {
template<class T> T Value::get() const
{
	if (isType<T>())
		return boost::any_cast<const T&>(value);
	Value copy(*this);
	return copy.convert<T>();
}
template boost::shared_ptr<DescribedBase> Value::get<boost::shared_ptr<DescribedBase> >() const;
} }

// 2008-06 native RBX::Network::Player::onLocalPlayerNotIdle 00492320 (inactive): static idle clock reset.
#include "G3D/System.h"

namespace RBX
{
	namespace Network
	{
		// INFERRED: name from the 2007 donor declaration static void Player::onLocalPlayerNotIdle(ServiceProvider*);
		// the body resets the local player's idle clock (lastActivityTime +0x1d0).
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

// 2008-06 native RBX::Network::AbuseReporter worker body (inactive; original unit Network/Players.cpp, 00495e60..
// 0049e2xx). Flags copied from NetworkPlayers.cpp (same unit). Layout: native-headers/Network/Players.h.
//
// Identity of 0049bf90 (registry placeholder func_0049bf90, 1198 B) as AbuseReporter::processRequests
// (donor openrbx Network/Players.cpp): it sits in the Players unit between Players members; the strings are the
// donor's exactly ("report" 00810cf0, "userID" 00822708, "comment" 00822a40, "messages" 00822a34, "Posted abuse
// report to %s" 00822a18, "Unable to post abuse report to %s. %s" 008229f0); callees are AbuseReport's list ctor
// 00498770 / dtor 00499370 / operator= 0049a830, the data mutex (+0x20) lock 00594ce0 / unlock 00594d00, deque
// front 00496020, XmlWriter ctor 0058fff0 with the TextXmlWriter vtable 0080ea1c, TextXmlWriter::serialize
// 0058e810, ~XmlElement 00413a70, Http(const std::string&) 0041d4b0, Http::post 00569a40, ~Http 005df620,
// StandardOut::singleton 00569620 / print 005693a0, std::for_each 004992e0 bound to writeMessage 00497620.
// It returns worker_thread::done (0) when the queue is empty and more (1) otherwise (ret, cdecl: shared_ptr<data>
// and std::string by value).
#include "v8xml/XmlElement.h"
#include "v8xml/XmlSerializer.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <algorithm>
#include <sstream>

// 00497620 writeMessage (file-local in Players.cpp; 280 B). Not exact: the 2008 target also writes a third
// Message string (+0x20) as the attribute "guid" (00822700) through XmlElement::addAttribute<std::string> 00497120,
// while Network/Players.h declares AbuseReport::Message as only { int userID; std::string text; } (header
// proposal: add `std::string guid; // +0x20` after text). Donor body kept so processRequests binds the same callee.
static void writeMessage(const RBX::Network::AbuseReport::Message& msg, XmlElement* messages)
{
	XmlElement* message = messages->addChild(RBX::Name::declare("message", -1));
	message->setValue(msg.text);
	message->addAttribute(RBX::Name::declare("userID", -1), msg.userID);
	message->addAttribute(RBX::Name::declare("guid", -1), msg.guid); // "guid" 00822700, addAttribute<std::string> 00497120
}

namespace RBX
{
	namespace Network
	{
		// 004990a0 (registry placeholder func_004990a0): AbuseReport::addMessage, passed as the member pointer at 0049c73d
		// in AbuseReporter::add 0049c710. Openrbx 2007 shape; 2008 reads the user id inline (+0x1b4, getUserID) and the
		// Message aggregate copies ChatMessage::message (+0x1c) then ChatMessage::time (+0x00) into guid (+0x20); list
		// push_back through _Buynode 004977c0 / _Incsize 00496f50.
		void AbuseReport::addMessage(const ChatMessage& cm)
		{
			int userID = cm.source ? cm.source->getUserID() : 0;
			Message m = {userID, cm.message, cm.time};
			messages.push_back(m);
		}

		// 0049bf90 AbuseReporter::processRequests (identity in the banner above).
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
				StandardOut::singleton()->print(MESSAGE_WARNING, "Unable to post abuse report to %s. %s", abuseUrl.c_str(), e.what());
			}

			{
				boost::mutex::scoped_lock lock(_data->requestSync);
				_data->queue.pop();
			}

			return worker_thread::more;
		}
	}
}

// 2008-06 native boost::polymorphic_cast<T*, Reflection::DescribedBase> instances (inactive): vendor boost 1.34.1 boost/cast.hpp
// body (dynamic_cast, throw std::bad_cast on null), instantiated for the reflection setters' downcasts.
//   Network::Player 00492a90, Instance 005599d0, Camera 005a3cb0, Hole 0060b970, ModelInstance 004914f0, PartInstance 00585310
#include <boost/cast.hpp>
#include "v8tree/Instance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Feature.h"

template RBX::Network::Player* boost::polymorphic_cast<RBX::Network::Player*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
template RBX::Instance* boost::polymorphic_cast<RBX::Instance*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
template RBX::Camera* boost::polymorphic_cast<RBX::Camera*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
template RBX::Hole* boost::polymorphic_cast<RBX::Hole*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
template RBX::ModelInstance* boost::polymorphic_cast<RBX::ModelInstance*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
template RBX::PartInstance* boost::polymorphic_cast<RBX::PartInstance*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);

// 00415150 ?create@Creator@?$FactoryProduct@VChangeHistoryService@RBX@@VInstance@2@$1?sChangeHistoryService@2@3PADA@RBX@@UBE?AV?$sh: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/ChangeHistoryService.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ChangeHistoryService, RBX::Instance, RBX::sChangeHistoryService>::Creator::create() const;

// 004992e0 ??$for_each@V?$_Iterator@$00@?$list@UMessage@AbuseReport@Network@RBX@@V?$allocator@UMessage@AbuseReport@Networ: explicit template instantiation (generic_templates.py, function form, byte-proved standalone)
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

template boost::_bi::bind_t<void,void (__cdecl*)(RBX::Network::AbuseReport::Message const &,XmlElement *),boost::_bi::list2<boost::arg<1>,boost::_bi::value<XmlElement *> > > std::for_each<std::list<RBX::Network::AbuseReport::Message,std::allocator<RBX::Network::AbuseReport::Message> >::_Iterator<1>,boost::_bi::bind_t<void,void (__cdecl*)(RBX::Network::AbuseReport::Message const &,XmlElement *),boost::_bi::list2<boost::arg<1>,boost::_bi::value<XmlElement *> > > >(std::list<RBX::Network::AbuseReport::Message,std::allocator<RBX::Network::AbuseReport::Message> >::_Iterator<1>,std::list<RBX::Network::AbuseReport::Message,std::allocator<RBX::Network::AbuseReport::Message> >::_Iterator<1>,boost::_bi::bind_t<void,void (__cdecl*)(RBX::Network::AbuseReport::Message const &,XmlElement *),boost::_bi::list2<boost::arg<1>,boost::_bi::value<XmlElement *> > >);

// INFERRED: callee is a true __thiscall member (no edx setup in the original); a member decl
// avoids the fastcall dummy-edx zeroing. Mangled name aliased to the shared fn_ symbol.
struct Chatted_Event { int run(int a1, int a2, int a3); };
#pragma comment(linker, "/alternatename:?run@Chatted_Event@@QAEHHHH@Z=_fn_00492890")

extern "C" void fn_007fb770(void);
extern Chatted_Event g_0096fca0_obj;
extern "C" int __cdecl atexit(void (__cdecl *)(void));

// INFERRED: static initializer registering the "Chatted" event (message, recipient), then atexit destructor
extern "C" void fn_007f12c0(void)
{
    g_0096fca0_obj.run((int)"Chatted", (int)"message", (int)"recipient");
    atexit(fn_007fb770);
}

#include <new>

extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)

struct RefCount {
    long unused;
    volatile long count;
};

struct Argument {
    unsigned long value1;
    RefCount* ref1;
    unsigned long value2;
    RefCount* ref2;
    unsigned long unused;
};

// StringConverter<CoordinateFrame>::convertToValue (cdecl, returns bool)
extern "C" bool __cdecl fn_0060a2f0(void*);
// ContentProvider::CachedContent::~CachedContent (thiscall, ecx = &arg)
extern "C" void __fastcall fn_00422c60(Argument* self);

// INFERRED: unknown global at 0x00821ca0 (likely a vtable / type tag); only its address is stored
extern "C" void* g_00821ca0;

struct Payload {
    unsigned long first;
    unsigned long value1;
    RefCount* ref1;
    unsigned long value2;
    RefCount* ref2;

    __forceinline Payload(unsigned long, const Argument&);
};

__forceinline Payload::Payload(unsigned long value, const Argument& arg) {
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
struct S {
    void* tag;
    unsigned long unused;
    Payload payload;
};

// INFERRED: the five dwords after 'first' on the stack form a by-value Argument
extern "C" S* __fastcall fn_00492ea0(S* self, int unusedEdx, unsigned long first, Argument arg) {
    self->tag = 0;
    if (!fn_0060a2f0(&first)) {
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

struct Vec4 { float x, y, z, w; };

struct Vec4Array {
    Vec4* data;
    int size;
    int capacity;
};

// INFERRED: __thiscall grow helper (resize to newSize, shrink flag 0), callee-clean, args (newSize, 0)
extern "C" void __fastcall fn_0048a7c0(Vec4Array* self, int unusedEdx, int newSize, int flag);

extern "C" void __fastcall fn_0048ae50(Vec4Array* self, int unusedEdx, const Vec4* v)
{
    if (self->size < self->capacity) {
        Vec4* slot = self->data + self->size;
        if (slot) {
            slot->x = v->x;
            slot->y = v->y;
            slot->z = v->z;
            slot->w = v->w;
        }
        ++self->size;
        return;
    }

    if (v >= self->data && v < self->data + self->size) {
        // value lives inside the buffer that is about to be reallocated: copy first
        Vec4 tmp = *v;
        fn_0048ae50(self, 0, &tmp);
        return;
    }

    fn_0048a7c0(self, 0, self->size + 1, 0);
    Vec4* last = self->data + (self->size - 1);
    last->x = v->x;
    last->y = v->y;
    last->z = v->z;
    last->w = v->w;
}
