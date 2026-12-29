// Player.cpp
// Network player: character spawning and appearance, backpack, idle checks and abuse reports.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ContentProvider.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Backpack.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "humanoid/Humanoid.h"
#include "security/SecurityContext.h"
#include "v8xml/XmlSerializer.h"
#include "util/Http.h"
#include <boost/algorithm/string.hpp>
#include "v8datamodel/Feature.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Teams.h"
#include "reflection/signal.inl"
#include "util/Region2.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/Accoutrement.h"

namespace RBX
{
	namespace Network
	{
		Backpack* Player::getPlayerBackpack() const
		{
			return findFirstChildOfType<Backpack>();
		}
	}
}

using namespace RBX;
using namespace RBX::Network;

// The permission held by the replicator; SecurityContext.h does not name it.
static const Security::Permissions kReplicatorPermission = static_cast<Security::Permissions>(3);

static Reflection::BoundFuncDesc<Player, void(bool), 1> loadCharacterFunction(
    &Player::loadCharacter, "LoadCharacter", "inGame", true, Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Player, void(void), 0> removeCharacterFunction(
    &Player::removeCharacter, "RemoveCharacter", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Player, void(bool), 1> func_SetUnder13(
    &Player::setUnder13, "SetUnder13", "value", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Player, void(bool), 1> func_SetSuperSafeChat(
    &Player::setSuperSafeChat, "SetSuperSafeChat", "value", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::RefPropDescriptor<Player, ModelInstance> prop_Character(
    "Character", "Data", &Player::getCharacter, &Player::setCharacter, Reflection::PropertyDescriptor::STANDARD);
static Reflection::PropDescriptor<Player, std::string> prop_characterAppearance("CharacterAppearance", "Data",
    &Player::getCharacterAppearance, &Player::setCharacterAppearance, Reflection::PropertyDescriptor::STANDARD);
static Reflection::PropDescriptor<Player, int> prop_userId(
    "userId", "Data", &Player::getUserID, &Player::setUserID, Reflection::PropertyDescriptor::STANDARD);
static Reflection::PropDescriptor<Player, BrickColor> prop_teamColor(
    "TeamColor", "Team", &Player::getTeamColor, &Player::setTeamColor, Reflection::PropertyDescriptor::STANDARD);
static Reflection::PropDescriptor<Player, bool> prop_neutral(
    "Neutral", "Team", &Player::getNeutral, &Player::setNeutral, Reflection::PropertyDescriptor::STANDARD);
static Reflection::SignalDesc<Player, void(float)> event_Idled("Idled", "time");

namespace RBX
{
	namespace Network
	{
		// Records that the local player just did something.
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

// Writes one chat message into the abuse report XML.
static void writeMessage(const RBX::Network::AbuseReport::Message& msg, XmlElement* messages)
{
	XmlElement* message = messages->addChild(RBX::Name::declare("message", -1));
	message->setValue(msg.text);
	message->addAttribute(RBX::Name::declare("userID", -1), msg.userID);
	message->addAttribute(RBX::Name::declare("guid", -1), msg.guid);
}

namespace RBX
{
	namespace Network
	{
		// Worker job that posts the next queued abuse report to the server.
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

			boost::mutex::scoped_lock lock(_data->requestSync);
			_data->queue.pop();

			return worker_thread::more;
		}
	}

	namespace Reflection
	{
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

namespace RBX
{
	namespace Network
	{
		// Replaces the backpack and refills it from the starter pack; server only.
		void Player::rebuildBackpack()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("rebuildBackpack can only be called by the backend server");

			while (Backpack* oldBackpack = findFirstChildOfType<Backpack>())
				oldBackpack->setParent(NULL);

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

		// Loads the character model, places it at a spawn and gives it to the player; server only.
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
				spawnerService->SpawnPlayer(model, this);
			else
				workspace->moveToPoint(model.get(), G3D::Vector3(0.0f, 20.0f, 25.0f));
		}

		// Strips clothing and accessories from the character; server only.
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
		// Checks whether a script identity has a given permission.
		bool Context::isInRole(Identities identity, Permissions permission)
		{
			switch (identity)
			{
				case Anonymous:
				case GameScript:
					return permission == None;
				case LocalGUI:
				case CmdLine:
					return permission == None || permission == Administrator;
				case Replicator:
					return permission == None || permission == kReplicatorPermission;
				case TrustedCOM:
				case TrustedWebService:
					return true;
				default:
					return false;
			}
		}
	}
}

static void setAppearanceParents(boost::shared_ptr<RBX::Instance> character,
    boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	std::for_each(instances->begin(), instances->end(), boost::bind(&setAppearanceParent, character, _1));
}

void onAppearanceLoaded(boost::shared_ptr<RBX::Instance> character, boost::shared_ptr<RBX::RunService> runService,
    RBX::ContentProvider::RequestResult result,
    boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	if (static_cast<int>(result) != 1) // INFERRED: 1 is Succeeded
		return;
	runService->enqueueTask(boost::bind(&setAppearanceParents, character, instances));
}

// Downloads the appearance assets and puts them on the character; server only.
void RBX::Network::Player::loadCharacterAppearance(bool blocking)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LoadCharacterAppearance can only be called by the backend server");
	removeCharacterAppearance();
	if (character && !characterAppearance.empty())
	{
		std::vector<std::string> strings;
		boost::algorithm::split(
		    strings, characterAppearance, boost::algorithm::is_any_of(";"), boost::algorithm::token_compress_off);
		if (blocking)
		{
			std::vector<boost::shared_ptr<RBX::Instance> > instances;
			{
				std::vector<std::string> strings;
				boost::algorithm::split(strings, characterAppearance, boost::algorithm::is_any_of(";"),
				    boost::algorithm::token_compress_off);
				for (size_t i = 0; i < strings.size(); ++i)
					ServiceProvider::create<ContentProvider>(this)->load(ContentId(strings[i]), instances);
			}
			std::for_each(instances.begin(), instances.end(), boost::bind(&setAppearanceParent, character, _1));
		}
		else
		{
			for (size_t i = 0; i < strings.size(); ++i)
				ServiceProvider::create<ContentProvider>(this)->load(ContentId(strings[i]),
				    boost::bind(
				        &onAppearanceLoaded, character, shared_from(ServiceProvider::find<RunService>(this)), _1, _2));
		}
	}
}

namespace RBX
{
	namespace Network
	{
		char sPlayer[] = "Player";
	}
}
Reflection::BoundProp<bool, 1> Player::prop_Under13(
    "Under13", "Data", &Player::under13, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<bool, 1> Player::prop_SuperSafeChat(
    "SuperSafeChat", "Data", &Player::superSafeChat, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerRequestLow(
    "ServerRequestLow", "DPHYS", &Player::serverRequestLow, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerRequestHigh(
    "ServerRequestHigh", "DPHYS", &Player::serverRequestHigh, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerDemandLow(
    "ServerDemandLow", "DPHYS", &Player::serverDemandLow, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ServerDemandHigh(
    "ServerDemandHigh", "DPHYS", &Player::serverDemandHigh, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ClientSimulateLow(
    "ClientSimulateLow", "DPHYS", &Player::clientSimulateLow, Reflection::PropertyDescriptor::STREAMING);
Reflection::BoundProp<G3D::Vector2int16, 1> Player::prop_ClientSimulateHigh(
    "ClientSimulateHigh", "DPHYS", &Player::clientSimulateHigh, Reflection::PropertyDescriptor::STREAMING);
Reflection::SignalDesc<Player, void(std::string, boost::shared_ptr<Instance>)> Player::event_Chatted(
    "Chatted", "message", "recipient");
namespace RBX
{
	namespace Network
	{
		struct PlayerIdleBox
		{
			G3D::Vector2 low;
			G3D::Vector2 high;

			PlayerIdleBox(const G3D::Vector2& l, const G3D::Vector2& h) : low(l), high(h) {}
		};

		// Creates a player with default properties; needs administrator permission.
		Player::Player()
		    : teamColor(BrickColor::lego_1),
		      neutral(true),
		      under13(false),
		      superSafeChat(false),
		      userId(0),
		      lastActivityTime(0.0)
		{
			Security::Context::current().requirePermission(kReplicatorPermission, "create a Player");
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
			Security::Context::current().requirePermission(kReplicatorPermission, "set a Player's name");
			Instance::setName(value);
		}

		// Sets team colour and notifies.
		void Player::setTeamColor(BrickColor value)
		{
			if (value != teamColor)
			{
				teamColor = value;
				raisePropertyChanged(prop_teamColor);
			}
		}

		// Sets the neutral flag and notifies.
		void Player::setNeutral(bool value)
		{
			if (value != neutral)
			{
				neutral = value;
				raisePropertyChanged(prop_neutral);
			}
		}

		// Sets the user id and notifies.
		void Player::setUserID(int value)
		{
			if (value != userId)
			{
				userId = value;
				raisePropertyChanged(prop_userId);
			}
		}

		// Removes the player's character; server only.
		void Player::removeCharacter()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("RemoveCharacter can only be called by the backend server");

			setCharacter(NULL);
		}

		// Sets the appearance list and reloads it on the server.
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

		// Starts or clears the character and idle checks when joining or leaving a game.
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

		// Points the local camera at the new character, or parks it when there is none.
		void Player::onCharacterChangedFrontend()
		{
			if (this == Players::findLocalPlayer(this))
			{
				Workspace* workspace = ServiceProvider::find<Workspace>(this);
				if (!character)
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

		// Every 30 seconds fires Idled if the player has done nothing for two minutes.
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

		// Swaps the character model, rewiring death handling and firing add and remove events.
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

		G3D::Vector4 Player::getClientSimulateRegion() const
		{
			const G3D::Vector2 low(clientSimulateLow);
			const G3D::Vector2 high(clientSimulateHigh);
			return G3D::Vector4(low.x, low.y, high.x, high.y);
		}

		// Writes a (low x, low y, high x, high y) region into a pair of replicated properties.
		void Player::setRegion(const G3D::Vector4& r, Reflection::BoundProp<G3D::Vector2int16, 1>& low,
		    Reflection::BoundProp<G3D::Vector2int16, 1>& high)
		{
			// INFERRED: the binary hands &r.x and &r.z straight to Vector2int16(const Vector2&), no xy()/zw() copy
			{
				G3D::Vector2int16 value(reinterpret_cast<const G3D::Vector2&>(r.x));
				low.setValue(this, value);
			}
			{
				G3D::Vector2int16 value(reinterpret_cast<const G3D::Vector2&>(r.z));
				high.setValue(this, value);
			}
		}

		// Builds the region around the head that this client simulates, resized by physics load.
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
			G3D::Vector2 half = G3D::Vector2(w, h) * 0.5f;
			G3D::Vector2 hi = pos + half;
			G3D::Vector2 lo = pos - half;
			G3D::Vector4 r(lo.x, lo.y, hi.x, hi.y);
			setRegion(r, prop_ClientSimulateLow, prop_ClientSimulateHigh);
			region.regions.append(r);
		}
	}
}

void setAppearanceParentNull(RBX::Instance* instance)
{
	if (dynamic_cast<RBX::CharacterAppearance*>(instance))
		instance->setParent(NULL);
}

void addChild(const boost::shared_ptr<RBX::ModelInstance>& parent, const boost::shared_ptr<RBX::Instance>& child)
{
	child->setParent(parent.get());
}

// Parents character appearance items and accoutrements onto a character.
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

#include "v8tree/Instance.h"

namespace RBX
{
	namespace Reflection
	{
		template <typename Class>
		class SignalDesc<Class, void(std::string, int, std::string)>
		    : public SignalDescImpl<3, void(std::string, int, std::string)>
		{
			typedef void CallbackSignature(std::string, int, std::string);

		public:
			// Declares a three-argument signal with its argument names and types.
			SignalDesc(const char* name, const char* arg1name, const char* arg2name, const char* arg3name)
			    : SignalDescImpl<3, CallbackSignature>(Class::classDescriptor(), name)
			{
				SignatureDescriptor::Item item1 = {&Name::declare(arg1name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg1_type>()};
				signature.arguments.push_back(item1);
				SignatureDescriptor::Item item2 = {&Name::declare(arg2name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg2_type>()};
				signature.arguments.push_back(item2);
				SignatureDescriptor::Item item3 = {&Name::declare(arg3name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg3_type>()};
				signature.arguments.push_back(item3);
			}
		};

		template <int N, typename CallbackSignature>
		SignalDescImpl<N, CallbackSignature>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* w) : wrapper(w)
		{
		}

		// Packs the three signal arguments into a list for a script slot.
		template <int N, typename CallbackSignature>
		void SignalDescImpl<N, CallbackSignature>::GenericSlotAdapter::operator()(
		    typename boost::function_traits<CallbackSignature>::arg1_type a1,
		    typename boost::function_traits<CallbackSignature>::arg2_type a2,
		    typename boost::function_traits<CallbackSignature>::arg3_type a3)
		{
			std::vector<boost::any> args(3);
			args[0] = a1;
			args[1] = a2;
			args[2] = a3;
			wrapper->execute(args);
		}

		template <int N, typename CallbackSignature>
		boost::signals::connection SignalDescImpl<N, CallbackSignature>::connectGeneric(
		    SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<CallbackSignature>::TSignalInstance*>(instance)->connect(
			    GenericSlotAdapter(wrapper), pos);
		}
	}
}

#include "Network/Client.h"
#include "Network/Server.h"
#include <PacketLogger.h>

// RTTI of vtable 00822d3c: Exposer : PacketLogger : PluginInterface (no other bases, no members). The only object
// is the stack Exposer of IDTOString 0049f180: PacketLogger::PacketLogger 004baa10 into a 0x20c-byte frame, then
// the vptr store 00822d3c (inline constructor), then ~PacketLogger 004baa40 (inline destructor). Slot 0 is ??_G
// 0049ed90 (~PacketLogger, then operator delete); slots 1..18 are inherited PacketLogger / PluginInterface entries.
class Exposer : protected PacketLogger
{
public:
    static const char* IDTOString(int id);   // 0049f180
};
#include "Network/API.h"
#include "Network/NetworkSettings.h"
#include "Network/Replicator.h"
#include <MessageIdentifiers.h>

namespace RBX
{
	namespace Network
	{
		// Disconnects and shuts down when leaving a provider, and sets up networking on joining one.
		void Client::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			Notifier<ServiceProvider, Closing>::disconnect(oldProvider, this);

			if (oldProvider)
			{
				removeAllChildren();
				rakPeer->CloseConnection(serverId, true, 0);
				rakPeer->Shutdown(3000, 0);

				Players* players = oldProvider->find<Players>();
				players->setConnection(NULL);
			}

			Peer::onServiceProvider(oldProvider, newProvider);

			if (newProvider)
			{
				Players* players = newProvider->create<Players>();
				players->setConnection(rakPeer.get());
			}

			Notifier<ServiceProvider, Closing>::connect(newProvider, this);
		}
	}
}

const char* Exposer::IDTOString(int id)
{
	Exposer exposer;
	return exposer.PacketLogger::IDTOString(static_cast<unsigned char>(id));
}

typedef RBX::Network::Client NetworkClient;

static RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4> f_connect(
    &NetworkClient::connect, "Connect", "server", "serverPort", "clientPort", 0, "threadSleepTime", 30,
    RBX::Reflection::FunctionDescriptor::AnyCaller);

namespace RBX
{
	namespace Network
	{
		// Starts the network client and connects to a server, requiring permission for non-local addresses.
		void Client::connect(std::string server, int serverPort, int clientPort, int threadSleepTime)
		{
			if (server != "localhost" && server.find_first_of("192.168", 0, 7) != 0)
			{
				// INFERRED: 2008 Security::Permissions value 4; SecurityContext.h only names None and Administrator.
				Security::Context::current().requirePermission(
				    (Security::Permissions)4, " connect to an extranet game");
			}

			SocketDescriptor socketDescriptor(clientPort, "");
			if (!rakPeer->Startup(1, threadSleepTime, &socketDescriptor, 1))
				throw std::runtime_error("Failed to start network client");

			if (!rakPeer->Connect(server.c_str(), serverPort, API::version.c_str(), static_cast<int>(API::version.size()), 0))
				throw std::runtime_error("Failed to connect to server");

			StandardOut::singleton()->print(MESSAGE_INFO, "Connecting to %s:%d", server.c_str(), serverPort);

			updateNetworkSimulator();
		}

		XmlElement* Client::write()
		{
			return 0;
		}
	}

	static Reflection::BoundFuncDesc<Network::Client, void(int), 1> f_disconnect(
	    &Network::Client::disconnect, "Disconnect", "blockDuration", 3000,
	    Reflection::FunctionDescriptor::AnyCaller);

	Reflection::SignalDesc<Network::Client, void(std::string, boost::shared_ptr<Instance>)>
	    Network::Client::event_ConnectionAccepted("ConnectionAccepted", "peer", "replicator");

	Reflection::SignalDesc<Network::Client, void(std::string)> Network::Client::event_ConnectionRejected(
	    "ConnectionRejected", "peer");

	Reflection::SignalDesc<Network::Client, void(std::string, int, std::string)>
	    Network::Client::event_ConnectionFailed("ConnectionFailed", "peer", "code", "reason");

	namespace Network
	{
		std::string API::version;

		// Stores the protocol version and forces network classes to register.
		void API::init(const char* v)
		{
			version = v;
			Client::classDescriptor();
			Server::classDescriptor();
			Player::classDescriptor();
			Players::classDescriptor();
			GlobalSettings::classDescriptor();
			NetworkSettings::classDescriptor();
			NetworkSettings::singleton();
		}
	}

	template <>
	inline boost::shared_ptr<Object>
	FactoryProduct<Network::Client, Network::Peer, Network::sClient>::Creator::create() const
	{
		return Creatable<Instance>::create<Network::Client>();
	}

	namespace Network
	{
		char sClient[] = "NetworkClient";

		Client::Client()
		{
			setName(sClient);
		}

		bool Client::clientIsPresent(const Instance* context, bool testInDatamodel)
		{
			return ServiceProvider::find<Client>(ServiceProvider::findServiceProvider(context)) != NULL;
		}

		Client::~Client()
		{
			rakPeer->CloseConnection(serverId, true, 0);
		}

		// Closes the server connection and removes replicators.
		void Client::disconnect(int blockDuration)
		{
			removeAllChildren();
			rakPeer->CloseConnection(serverId, true, 0);
			rakPeer->Shutdown(blockDuration, 0);
		}
	}

	// INFERRED: the ServiceProvider Closing event.
	class Closing
	{
	};

	namespace Network
	{
		void Client::onEvent(const ServiceProvider* source, Closing event)
		{
			disconnect(3000);
		}

		// INFERRED: the ID_INVALID_PASSWORD case keeps &packet->systemAddress in the dead `peer` slot ([ebp+8]) and reloads it once after the print; this
		// helper reproduces that store.
		static const SystemAddress* stash(const SystemAddress* volatile& slot, const SystemAddress* v)
		{
			slot = v;
			return v;
		}

		// Handles connection results from RakNet, including accept, rejection and disconnect.
		PluginReceiveResult Client::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			PluginReceiveResult result = PluginInterface::OnReceive(peer, packet);
			if (result != RR_CONTINUE_PROCESSING)
				return result;

			switch (packet->data[0])
			{
				case ID_CONNECTION_REQUEST_ACCEPTED:
					try
					{
						StandardOut::singleton()->print(
						    MESSAGE_INFO, "Connection accepted from %s\n", packet->systemAddress.ToString());
						serverId = packet->systemAddress;

						boost::shared_ptr<Replicator> proxy =
						    Creatable<Instance>::create<Replicator>(packet->systemAddress, rakPeer.get());
						proxy->setParent(this);

						event_ConnectionAccepted.fire(this, packet->systemAddress.ToString(), proxy);
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
						return RR_CONTINUE_PROCESSING;
					}
					break;

				case ID_CONNECTION_ATTEMPT_FAILED:
				case ID_NO_FREE_INCOMING_CONNECTIONS:
				case ID_CONNECTION_BANNED:
					try
					{
						StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to connect to %s. %s\n",
						    packet->systemAddress.ToString(), Exposer::IDTOString(packet->data[0]));
						event_ConnectionFailed.fire(this, packet->systemAddress.ToString(), packet->data[0],
						    Exposer::IDTOString(packet->data[0]));
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
						return RR_CONTINUE_PROCESSING;
					}
					break;

				case ID_INVALID_PASSWORD:
					try
					{
						const SystemAddress* volatile paddress;
						StandardOut::singleton()->print(MESSAGE_ERROR, "Invalid version from %s",
						    stash(paddress, &packet->systemAddress)->ToString());
						const SystemAddress& address = *paddress;
						event_ConnectionFailed.fire(
						    this, address.ToString(), packet->data[0], Exposer::IDTOString(packet->data[0]));
						event_ConnectionRejected.fire(this, address.ToString());
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
						return RR_CONTINUE_PROCESSING;
					}
					break;

				case ID_DISCONNECTION_NOTIFICATION:
				case ID_CONNECTION_LOST:
					serverId = UNASSIGNED_SYSTEM_ADDRESS;
					break;
			}

			return RR_CONTINUE_PROCESSING;
		}
	}

	namespace Reflection
	{
		template <int N, typename CallbackSignature>
		void SignalDescImpl<N, CallbackSignature>::fire(SignalSource* source,
		    typename boost::function_traits<CallbackSignature>::arg1_type arg1,
		    typename boost::function_traits<CallbackSignature>::arg2_type arg2,
		    typename boost::function_traits<CallbackSignature>::arg3_type arg3)
		{
			if (TSignalInstance* instance = findSig(source))
				(*instance)(arg1, arg2, arg3);
		}
	}

	namespace Network
	{
		class Player;

		class Server::ClientProxy : public Replicator
		{
		private:
			boost::shared_ptr<Player> remotePlayer;                                 // +0x2d68 (constructor zeroes it; slot 17 004a1a30 returns it)
			Server* server;                                                         // +0x2d70 (slot 16 004a3290 reads its +0x164 name set)

		public:
			// Browser compatibility: bind exactly one newly created remote Player
			// to the connection that introduced it; no class layout change.
			bool browserBindRemotePlayer(const boost::shared_ptr<Player>& player);
			ClientProxy(SystemAddress address, Server* server);                    // 004a1ed0 (body in NetworkClientServer2008Server.cpp)
			virtual ~ClientProxy();                                                 // 004a18c0 (body in NetworkClientServer2008Server.cpp)
			// 004a2ac0 (donor Server::ClientProxy::sendTop; open). Body: BitStream; << (unsigned char)0x4b 004a6350;
			// << Guid::getLocalScope() 005a82e0 name string 004a6560; serializeId 004a8ae0 (declared in IdSerializer.h,
			// body blocked on util/GuidItem.h) for each replicationContainers entry; writeProperties 004b7f20 (declared in
			// Replicator2008.h) on replicationContainers[0]; peer->Send(&bs, 2, 3, 0, remotePlayerId, false) (slot 0x34).
			// StringSender::serializeString 004a83e0 and IdSerializer::serializeRef 004a8b90 have landed (serializeValue
			// 004b6890 is exact). Remaining blockers: util/Guid.h (core) does not declare static const Name&
			// Guid::getLocalScope() (005a82e0), and the serializeId 004a8ae0 body waits on the util/GuidItem.h (core)
			// GuidItem<Instance> guid accessor.
			// Server::OnReceive 004a4dc0 calls it non-virtually on the create<ClientProxy> 004a21c0 result.
			void sendTop();
			// slot 16 004a3290: overrides Replicator::replicates (Server script-name set lookup).
			virtual bool replicates(const Instance* instance) const override;
			// slot 17 004a1a30: returns remotePlayer (+0x2d68).
			virtual Player* findTargetPlayer() override;
			// slot 19 004a1570: sets the inherited Replicator::sendPhysicsEnabled (+0x2cd0).
			virtual void onSentMarker(long id) override;
			// slot 21 00565950: server always sends items without waiting for receivedGlobals.
			virtual bool canSendItems() override { return true; }
			// PluginInterface slot 5 override (ClientProxy vtable 008233c4 slot 5 = 004a2c20; donor
			// Server::ClientProxy::OnReceive). Body in ClientProxyOnReceive.cpp.
			virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet) override; // 004a2c20
		};
	}
}
#include "script/Script.h"
#include "MessageIdentifiers.h"
#include "Network/PacketIds.h"
#include "util/Streaming.h"
#include "v8datamodel/Message.h"

namespace RBX
{
	namespace Network
	{
		char sServer[] = "NetworkServer";

		// Allows 64 connections and requires the version as password.
		Server::Server() : outgoingPort(0)
		{
			setName(sServer);
			rakPeer->SetMaximumIncomingConnections(64);
			rakPeer->SetIncomingPassword(API::version.c_str(), static_cast<int>(API::version.size()));
		}

		// Starts listening for clients on the given port.
		void Server::start(int port, int threadSleepTime)
		{
			SocketDescriptor d(port, "");
			if (!rakPeer->Startup(64, threadSleepTime, &d, 1))
				throw std::runtime_error("Failed to start network server");

			SystemAddress address = rakPeer->GetInternalID();
			outgoingPort = address.port;
			StandardOut::singleton()->print(MESSAGE_INFO, "Started network server %s", address.ToString(true));

			updateNetworkSimulator();
		}

		Server::~Server() {}

		// Records a script's id or embedded source.
		void Server::registerScript(boost::shared_ptr<Instance> instance)
		{
			if (Script* script = dynamic_cast<Script*>(instance.get()))
			{
				if (script->getScriptId().isNull())
					names.insert(script->getEmbeddedCode());
				else
					names.insert(script->getScriptId().toString());
			}
		}

		// Shuts down or sets up the server as it leaves or joins a provider.
		void Server::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider)
			{
				players->setConnection(NULL);

				if (rakPeer->IsActive())
					rakPeer->Shutdown(1000);

				removeAllChildren();

				players.reset();

				connection.disconnect();
			}

			Peer::onServiceProvider(oldProvider, newProvider);

			if (newProvider)
			{
				players = shared_from(newProvider->create<Players>());

				players->setConnection(peerInterface());

				newProvider->visitDescendents(boost::bind(&Server::registerScript, this, _1));
				connection = Instance::event_descendentAdded.connect(
				    const_cast<ServiceProvider*>(newProvider), boost::bind(&Server::registerScript, this, _1), 10);
			}
		}

		Server::ClientProxy::ClientProxy(SystemAddress systemAddress, Server* server)
		    : Replicator(systemAddress, server->peerInterface()), server(server)
		{
		}

		Server::ClientProxy::~ClientProxy() {}

		// Creates a client proxy and replicator when a new connection arrives.
		PluginReceiveResult Server::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			PluginReceiveResult result = PluginInterface::OnReceive(peer, packet);
			if (result != RR_CONTINUE_PROCESSING)
				return result;

			if (packet->data[0] == ID_NEW_INCOMING_CONNECTION)
			{
				try
				{
					StandardOut::singleton()->print(
					    MESSAGE_INFO, "New connection from %s\n", packet->systemAddress.ToString());

					boost::shared_ptr<ClientProxy> proxy =
					    Creatable<Instance>::create<ClientProxy>(packet->systemAddress, this);
					proxy->setParent(this);
					proxy->sendTop();

					event_IncommingConnection.fire(this, packet->systemAddress.ToString(), proxy);
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Server::OnReceive packet %d: %s", packet->data[0], e.what());
				}
			}

			return RR_CONTINUE_PROCESSING;
		}

		// Sends the client the server scope and the top-level replicated containers.
		void Server::ClientProxy::sendTop()
		{
			RakNet::BitStream bitStream;

			bitStream << static_cast<unsigned char>(ID_SET_GLOBALS);
			bitStream << Guid::getLocalScope().toString();

			std::vector<Instance*>::iterator end = replicationContainers.end();
			for (std::vector<Instance*>::iterator iter = replicationContainers.begin(); iter != end; iter++)
				serializeId(bitStream, *iter);

			writeProperties(replicationContainers[0], bitStream);

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}

		// Handles the client's character request and passes other packets to the replicator.
		PluginReceiveResult Server::ClientProxy::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			const SystemAddress& systemAddress = packet->systemAddress;
			// Packets from another address are only passed on.
			if (systemAddress != remotePlayerId)
				return Replicator::OnReceive(peer, packet);

			switch (packet->data[0])
			{
				case ID_REQUEST_CHARACTER:
				{
					try
					{
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);

						Instance* instance;
						Guid::Data id;
						if (deserializeInstanceRef(inBitstream, instance, id))
						{
							if (NetworkSettings::singleton().printInstances)
							{
								StandardOut::singleton()->print(MESSAGE_INFO, "Received remotePlayer %s from %s", this,
								    id.readableString(4).c_str(), systemAddress.ToString());
							}

							remotePlayer = shared_from_dynamic_cast<Player>(instance);

							if (!remotePlayer)
								throw std::runtime_error("remotePlayer is NULL");

							remotePlayer->loadCharacter(true);
						}
						else
						{
							throw std::runtime_error(G3D::format("Couldn't resolve remotePlayer %s from %s",
							    id.readableString(4).c_str(), systemAddress.ToString()));
						}
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(MESSAGE_ERROR,
						    "Replicator::ClientProxy::OnReceive packet %d: %s", packet->data[0], e.what());
					}
					return RR_STOP_PROCESSING_AND_DEALLOCATE;
				}

				default:
					return Replicator::OnReceive(peer, packet);
			}
		}
	}
}

bool isReplicator(boost::shared_ptr<RBX::Instance> instance)
{
	return dynamic_cast<RBX::Network::Replicator*>(instance.get()) != NULL;
}

static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int, int), 2> f_start(&RBX::Network::Server::start,
    "Start", "port", 0, "threadSleepTime", 20, RBX::Reflection::FunctionDescriptor::AnyCaller);
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int), 1> f_stop(&RBX::Network::Server::stop, "Stop",
    "blockDuration", 1000, RBX::Reflection::FunctionDescriptor::AnyCaller);

// INFERRED: object name; the binary records none.
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, int(), 0> f_getClientCount(
    &RBX::Network::Server::getClientCount, "GetClientCount", RBX::Reflection::FunctionDescriptor::AnyCaller);
static RBX::Reflection::PropDescriptor<RBX::Network::Server, int> prop_Port(
    "Port", "Data", &RBX::Network::Server::getPort, NULL, RBX::Reflection::PropertyDescriptor::STANDARD);
RBX::Reflection::SignalDesc<RBX::Network::Server, void(std::string, boost::shared_ptr<RBX::Instance>)> RBX::Network::
    Server::event_IncommingConnection("IncommingConnection", "peer", "replicator");

namespace RBX
{
	namespace Network
	{
		XmlElement* Server::write()
		{
			return NULL;
		}

		// Shuts down networking and removes client proxies.
		void Server::stop(int blockDuration)
		{
			if (rakPeer->IsActive())
				rakPeer->Shutdown(blockDuration, 0);
			removeAllChildren();
		}

		// Counts the connected client replicators.
		int Server::getClientCount()
		{
			if (children)
				return std::count_if(children->begin(), children->end(), isReplicator);
			return 0;
		}

		bool __cdecl Server::serverIsPresent(const Instance* context, bool)
		{
			const ServiceProvider* sp = ServiceProvider::findServiceProvider(context);
			return (sp ? sp->find<Server>() : 0) != 0;
		}

		// Limits script replication to approved scripts and never replicates messages.
		bool Server::ClientProxy::replicates(const Instance* instance) const
		{
			if (const Script* script = dynamic_cast<const Script*>(instance))
			{
				if (script->getScriptId().isNull())
					return server->names.find(script->getEmbeddedCode()) != server->names.end();
				else
					return server->names.find(script->getScriptId().toString()) != server->names.end();
			}
			if (dynamic_cast<const Message*>(instance))
				return false;
			return true;
		}

		// INFERRED: name from the slot; the body returns remotePlayer's stored pointer.
		Player* Server::ClientProxy::findTargetPlayer()
		{
			return remotePlayer.get();
		}

		// INFERRED: name from the slot; the inherited Replicator::sendPhysicsEnabled flag is set.
		void Server::ClientProxy::onSentMarker(long id)
		{
			sendPhysicsEnabled = true;
		}

		bool Server::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const ClientProxy*>(instance) != NULL;
		}
	}
}

#include "Network/PhysicsSenders.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/Joint.h"
#include "v8datamodel/PhysicsService.h"
#include <GetTime.h>
#include "util/AssociationTimeStamp.h"
#include "v8world/SimJobStage.h"
#include "v8tree/InstanceAncestry.h"

namespace
{
	float physicsResetValue = 2.0f;

	// Resets a tracked part's last sent frame and priority.
	void resetPhysicsItem(RBX::Network::PhysicsSender::PartItem& item)
	{
		item.lastFrame = item.part->getCoordinateFrame();
		item.accumulated = physicsResetValue;
		item.lastSendStep = 0;
	}
}

namespace RBX
{
	namespace Network
	{
		// Packs the highest-priority moved parts into packets and sends them.
		int PhysicsSender::sendPackets(int maxPackets)
		{
			PartItems::nth_index<1>::type& index = items.get<1>();
			PartItems::nth_index<1>::type::iterator& cursor = nextItem;
			unsigned int maxBytes = replicator->peer->GetMTUSize(replicator->remotePlayerId);
			maxBytes += NetworkSettings::singleton().physicsMtuAdjust;
			RakNet::BitStream packet(maxBytes);
			int packets = 0;
			bool open = false;

			while (cursor != index.end())
			{
				if (!open)
				{
					if (packets >= maxPackets)
						break;
					packet.Reset();
					++packets;
					open = true;
					packet << static_cast<unsigned char>(ID_TIMESTAMP);
					packet << static_cast<int>(RakNet::GetTime());
					packet << static_cast<unsigned char>(ID_PHYSICS);
				}

				PartItem snapshot(*cursor);
				if (!writePhysicsSnapshot(packet, snapshot))
				{
					++cursor;
					continue;
				}

				if (snapshot.part->getPrimitive()->getAssembly())
				{
					snapshot.accumulated = physicsResetValue;
					snapshot.lastFrame = snapshot.part->getCoordinateFrame();
					index.modify(cursor, boost::bind(&resetPhysicsItem, _1));
					++cursor;
				}
				else
				{
					cursor = index.erase(cursor);
				}

				if (static_cast<unsigned int>(packet.GetNumberOfBytesUsed()) > maxBytes)
				{
					replicator->serializeId(packet, 0);
					replicator->peer->Send(
					    &packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0, replicator->remotePlayerId, false);
					open = false;
				}
			}

			if (open)
			{
				replicator->serializeId(packet, 0);
				replicator->peer->Send(
				    &packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0, replicator->remotePlayerId, false);
			}
			return packets;
		}

		// Starts tracking physics parts and updates each one's send priority.
		void PhysicsSender::step()
		{
			if (!physicsService)
			{
				physicsService = shared_from(ServiceProvider::create<PhysicsService>(replicator));
				std::for_each(physicsService->parts.begin(), physicsService->parts.end(),
				    boost::bind(&PhysicsSender::addPhysicsInstance, this, boost::bind(&shared_from<PartInstance>, _1)));
				partAddedConnection = PhysicsService::eventAdded.connect(
				    physicsService.get(), boost::bind(&PhysicsSender::addPhysicsInstance, this, _1), 10);
			}

			++stepCount;
			ModelInstance* character = 0;
			G3D::CoordinateFrame playerFrame;
			Player* player = replicator->findTargetPlayer();
			if (player)
			{
				character = player->getCharacter();
				if (character)
				{
					PartInstance* primary = character->getPrimaryPart();
					if (primary)
						playerFrame = primary->getCoordinateFrame();
				}
			}

			int budget = NetworkSettings::singleton().physicsReplicationUpdateRate / 30;
			if (!budget)
				budget = 1;
			PartItems::nth_index<2>::type& index = items.get<2>();
			while (budget > 0)
			{
				PartItems::nth_index<2>::type::iterator next = index.begin();
				if (next == index.end())
					break;
				PartItem snapshot(*next);
				if (snapshot.lastSendStep > 0)
					--budget;
				if (snapshot.update(playerFrame, character, stepCount))
					index.replace(next, snapshot);
				else
					break;
			}
			nextItem = items.get<1>().begin();
		}

		// Writes one part's position, rotation and motion data to the packet if it can be referenced.
		bool PhysicsSender::writePhysicsSnapshot(RakNet::BitStream& bitStream, const PartItem& item)
		{
			PartInstance* part = item.part.get();
			if (replicator->isSerializePending(part))
				return false;

			if (!replicator->trySerializeId(bitStream, part))
				return false;

			const G3D::CoordinateFrame& cf = part->getCoordinateFrame();
			IPhysicsSender::writePosition(bitStream, cf.translation, item.error < 20.0f);

			// INFERRED: the quaternion is normalized inline here rather than through normalize().
			Quaternion q(cf.rotation);
			q *= 1.0f / static_cast<float>(sqrt(q.z * q.z + q.y * q.y + q.x * q.x + q.w * q.w));

			bitStream.WriteNormQuat(q.w, q.x, q.y, q.z);

			Assembly* assembly = part->getPrimitive()->getAssembly();
			int motors = assembly ? assembly->numMotors() : 0;
			bitStream << static_cast<unsigned char>(motors);
			for (int i = 0; i < motors; i++)
			{
				float angle = 0.0f;
				if (MotorJoint* motor = assembly->getMotor(i))
					angle = motor->getCurrentAngle();
				unsigned char value = Math::rotationToByte(angle);
				bitStream << value;
			}
			return true;
		}

		extern const float positionBiasXZ = 1024.0f;
		extern const float positionBiasY = 512.0f;

		// Reads a position, either 16-bit compressed or full floats.
		void IPhysicsSender::readPosition(RakNet::BitStream& bitStream, G3D::Vector3& position)
		{
			bool compressed;
			bitStream >> compressed;
			if (compressed)
			{
				unsigned short x;
				unsigned short y;
				unsigned int z = 0;
				if (!bitStream.ReadBits((unsigned char*)&x, 15))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading x");
				if (!bitStream.ReadBits((unsigned char*)&y, 14))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading y");
				if (!bitStream.ReadBits((unsigned char*)&z, 15))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading z");
				position.x = x * 0.0625f - positionBiasXZ;
				position.y = y * 0.0625f - positionBiasY;
				position.z = static_cast<unsigned short>(z) * 0.0625f - positionBiasXZ;
			}
			else
			{
				if (!bitStream.ReadVector(position.x, position.y, position.z))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading vector");
			}
		}
	}
}

namespace
{
	// INFERRED: names of the clamp bounds used by PartItem::update.
	float physicsMinError = 3.0f;
	float physicsMaxError = 1000.0f;
	float physicsMaxAccumulated = 50.0f;
}

namespace RBX
{
	namespace Network
	{
		PhysicsSender::PartItem::PartItem(boost::shared_ptr<PartInstance> part)
		    : part(part), lastFrame(), accumulated(physicsResetValue), lastSendStep(-1)
		{
		}

		// Raises a part's send priority by how far it moved and how close it is.
		bool PhysicsSender::PartItem::update(
		    const G3D::CoordinateFrame& reference, ModelInstance* character, int newSequence)
		{
			if (lastSendStep >= newSequence)
				return false;

			Assembly* assembly = part->getPrimitive()->getAssembly();
			if (assembly)
				accumulated = G3D::clamp(assembly->getMaxRadius() * 2.0f, accumulated, physicsMaxAccumulated);
			float radius = assembly ? assembly->getMaxRadius() : 0.0f;

			error = Math::taxiCabMagnitude(part->getCoordinateFrame().translation - reference.translation) - radius;
			error = G3D::clamp(error, physicsMinError, physicsMaxError);

			if (lastSendStep == -1)
			{
				priority = accumulated * accumulated / error;
				lastFrame = part->getCoordinateFrame();
			}
			else
			{
				if (part->isDescendentOf(character))
				{
					priority = DBL_MAX;
				}
				else
				{
					float delta = Math::taxiCabMagnitude(part->getCoordinateFrame().translation - lastFrame.translation);
					float rotation = (part->getCoordinateFrame().rotation != lastFrame.rotation) ? 1.0f : 0.0f;
					priority = (rotation + delta) / error * accumulated * accumulated;
				}
			}
			lastSendStep = newSequence;
			return true;
		}

		// Reads received part positions and velocities and applies them.
		void DirectPhysicsReceiver::receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp)
		{
			while (true)
			{
				boost::shared_ptr<PartInstance> part;

				Instance* instance;
				Guid::Data id;
				if (replicator->deserializeInstanceRef(bitStream, instance, id))
				{
					if (!instance)
						return;
					part = shared_from_polymorphic_downcast<PartInstance>(instance);
				}
				else if (NetworkSettings::singleton().printPhysicsErrors)
				{
					StandardOut::singleton()->print(
					    MESSAGE_WARNING, "Physics-in of unidentified %s", id.readableString(4).c_str());
				}

				if (part)
				{
					if (!PartInstance::nonNullInWorkspace(part))
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(
							    MESSAGE_INFO, "Physics-in of part not in workspace %s", id.readableString(4).c_str());
						part.reset();
					}
					else if (!part->getPrimitive()->getAssembly())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of primitive with no assembly %s",
							    id.readableString(4).c_str());
						part.reset();
					}
					else if (part->getPrimitive()->getClump()->getAnchored())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(
							    MESSAGE_INFO, "Physics-in of anchored primitive %s", id.readableString(4).c_str());
						part.reset();
					}
					else
					{
						TimeStamp& stamp = part->assoc.get<TimeStamp>();
						if (stamp.time > timeStamp)
						{
							if (NetworkSettings::singleton().printPhysicsErrors)
								StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in old packet");
							part.reset();
						}
						else
						{
							stamp.time = timeStamp;
						}
					}
				}

				G3D::CoordinateFrame cf;
				IPhysicsSender::readPosition(bitStream, cf.translation);

				Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
				if (!bitStream.ReadNormQuat(q.w, q.x, q.y, q.z))
					throw std::runtime_error("Failed to read Quaternion");
				q.toRotationMatrix(cf.rotation);

				if (part && !part->getPrimitive()->getClump()->getAnchored())
					part->setPhysics(cf);

				unsigned char numMotors;
				bitStream >> numMotors;
				if (numMotors > 50 && NetworkSettings::singleton().printPhysicsErrors)
					StandardOut::singleton()->print(
					    MESSAGE_WARNING, "Physics-in of %s has %d motors", id.readableString(4).c_str(), numMotors);

				int n = numMotors;
				Assembly* assembly;
				if (part && (assembly = part->getPrimitive()->getAssembly()) && assembly->numMotors() == n)
				{
					for (int i = 0; i < n; i++)
					{
						unsigned char value;
						bitStream >> value;
						assembly->getMotor(i)->setCurrentAngle(Math::rotationFromByte(value));
					}
				}
				else
				{
					for (int i = 0; i < n; i++)
					{
						unsigned char value;
						bitStream >> value;
					}
				}
			}
		}

		RoundRobinPhysicsSender::RoundRobinPhysicsSender(Replicator* replicator)
		    : replicator(replicator),
		      lastSendTime(G3D::System::time())
		{
		}

		// Writes a position, compressed when it is within range.
		void IPhysicsSender::writePosition(
		    RakNet::BitStream& bitStream, const G3D::Vector3& position, bool fullPrecision)
		{
			// INFERRED: written as negated comparisons, which differ from <= and >= for NaN.
			if (!fullPrecision && !(position.x > 1024.0f) && !(position.x < -1024.0f) && !(position.y > 512.0f) &&
			    !(position.y < -512.0f) && !(position.z > 1024.0f) && !(position.z < -1024.0f))
			{
				bitStream << true;
				unsigned short x = static_cast<unsigned short>((position.x - -1024.0f) * 16.0f);
				unsigned short y = static_cast<unsigned short>((position.y - -512.0f) * 16.0f);
				unsigned short z = static_cast<unsigned short>((position.z - -1024.0f) * 16.0f);
				if (x >= 0x8000)
					x = 0xffff;
				if (y >= 0x4000)
					y = 0xffff;
				if (z >= 0x8000)
					z = 0xffff;
				bitStream.WriteBits((const unsigned char*)&x, 15);
				bitStream.WriteBits((const unsigned char*)&y, 14);
				bitStream.WriteBits((const unsigned char*)&z, 15);
			}
			else
			{
				bitStream << false;
				bitStream.WriteVector(position.x, position.y, position.z);
			}
		}

		void RoundRobinPhysicsSender::step() {}

		class RoundRobinPhysicsSender::JobSender
		{
		private:
			const Assembly* firstA;
			const SimJob* firstM;
			RoundRobinPhysicsSender& sender;
			RakPeerInterface* peer;
			bool hasOpenPacket;
			int maxStreamSize;
			RakNet::BitStream bitStream;
			PacketPriority packetPriority;
		public:
			int packetCount;

		private:
			void closePacket();
		public:
			JobSender(RoundRobinPhysicsSender& sender, RakPeerInterface* peer);
			~JobSender();
			bool report(SimJob* job);
		};

		RoundRobinPhysicsSender::JobSender::JobSender(RoundRobinPhysicsSender& sender, RakPeerInterface* peer)
		    : firstA(NULL),
		      firstM(NULL),
		      sender(sender),
		      peer(peer),
		      hasOpenPacket(false),
		      maxStreamSize(
		          peer->GetMTUSize(sender.replicator->remotePlayerId) + NetworkSettings::singleton().physicsMtuAdjust),
		      bitStream(maxStreamSize),
		      packetPriority(MEDIUM_PRIORITY),
		      packetCount(0)
		{
		}

		RoundRobinPhysicsSender::JobSender::~JobSender()
		{
			if (hasOpenPacket)
				closePacket();
		}

		// Terminates and sends the open packet.
		void RoundRobinPhysicsSender::JobSender::closePacket()
		{
			if (bitStream.GetNumberOfBytesUsed() > 0)
			{
				sender.replicator->serializeId(bitStream, NULL);
				peer->Send(&bitStream, packetPriority, RELIABLE_SEQUENCED, 0, sender.replicator->remotePlayerId, false);
			}
			hasOpenPacket = false;
		}

		// Starts a packet if needed and writes one mechanism into it.
		bool RoundRobinPhysicsSender::JobSender::report(SimJob* job)
		{
			if (!hasOpenPacket)
			{
				bitStream.Reset();
				bitStream << static_cast<unsigned char>(ID_TIMESTAMP);
				bitStream << static_cast<int>(RakNet::GetTime());
				bitStream << static_cast<unsigned char>(ID_PHYSICS);
				++packetCount;
				hasOpenPacket = true;
			}
			sender.sendPhysicsData(bitStream, job->getAssemblyConst());
			return bitStream.GetNumberOfBytesUsed() < maxStreamSize;
		}

		// Sends the player's character first, then other moving mechanisms in turn.
		int RoundRobinPhysicsSender::sendPackets(int maxPackets)
		{
			JobSender jobSender(*this, replicator->peer);
			if (Workspace* workspace = ServiceProvider::find<Workspace>(replicator))
			{
				SimJobStage& stage = workspace->getWorld()->getSimJobStage();
				SimJob* characterJob = findTargetPlayerCharacterMechanism();
				if (characterJob)
				{
					G3D::RealTime now = G3D::System::time();
					if (now > lastSendTime + 0.1f)
					{
						jobSender.report(characterJob);
						lastSendTime = now;
					}
					else
					{
						characterJob = NULL;
					}
				}
				stage.reportMechanisms(jobSender, tracker, characterJob);
			}
			return jobSender.packetCount;
		}

		void DirectPhysicsReceiver::step(unsigned int) {}

		// Returns the simulation job of the remote player's character.
		SimJob* RoundRobinPhysicsSender::findTargetPlayerCharacterMechanism()
		{
			Player* player = replicator->findTargetPlayer();
			if (player && player->getCharacter())
			{
				PartInstance* part = player->getCharacter()->getPrimaryPart();
				if (part)
					return SimJob::getSimJobFromPrimitive(part->getPrimitive());
			}
			return NULL;
		}

		// Writes one assembly's part ID, frame and velocity.
		void RoundRobinPhysicsSender::sendPhysicsData(RakNet::BitStream& bitStream, const Assembly* assembly)
		{
			if (!assembly)
				return;

			PartInstance* part = PartInstance::fromPrimitive(assembly->getRootClump()->getRootPrimitive());
			if (!part || replicator->isSerializePending(part))
				return;

			if (!replicator->trySerializeId(bitStream, part))
				return;

			const G3D::CoordinateFrame& cf = part->getCoordinateFrame();

			Player* player = replicator->findTargetPlayer();
			IPhysicsSender::writePosition(bitStream, cf.translation,
			    player && player->getCharacter() && player->getCharacter()->isAncestorOf(part));

			Quaternion q(cf.rotation);
			q.normalize();
			bitStream.WriteNormQuat(q.w, q.x, q.y, q.z);

			Assembly* a = const_cast<Assembly*>(assembly);
			int motors = a->numMotors();
			bitStream << static_cast<unsigned char>(motors);
			for (int i = 0; i < motors; i++)
			{
				float angle = 0.0f;
				if (MotorJoint* motor = a->getMotor(i))
					angle = motor->getCurrentAngle();
				unsigned char value = Math::rotationToByte(angle);
				bitStream << value;
			}
		}
	}

	std::size_t hash_value(const boost::shared_ptr<PartInstance>& part)
	{
		return boost::hash<PartInstance*>()(part.get());
	}

	namespace Network
	{
		PhysicsSender::PhysicsSender(Replicator* replicator) : replicator(replicator), stepCount(0) {}

		PhysicsSender::~PhysicsSender() {}

		// Adds a part to the tracked set if it is new.
		void PhysicsSender::addPhysicsInstance(boost::shared_ptr<Instance> instance)
		{
			boost::shared_ptr<PartInstance> part = boost::shared_dynamic_cast<PartInstance>(instance);

			PartItems::nth_index<0>::type& index = items.get<0>();
			PartItems::nth_index<0>::type::iterator it = index.find(part);
			if (it == index.end())
				index.insert(PartItem(part));
		}

		inline InterpolatingPhysicsReceiver::InterpolatingPhysicsReceiver(Replicator* replicator)
		    : replicator(replicator)
		{
		}
	}
}
