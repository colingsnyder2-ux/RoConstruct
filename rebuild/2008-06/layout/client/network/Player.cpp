// Player.cpp
// Network player: character spawning and appearance, backpack, idle checks and abuse reports.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Backpack.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "humanoid/Humanoid2008.h"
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
#include "v8datamodel/Clothing.h"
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

static const Security::Permissions kAdministrator2008 = static_cast<Security::Permissions>(3);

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
		// Adds a chat line with its sender id to the report.
		void AbuseReport::addMessage(const ChatMessage& cm)
		{
			int userID = cm.source ? cm.source->getUserID() : 0;
			Message m = {userID, cm.message, cm.time};
			messages.push_back(m);
		}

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
		static const Permissions kPermission3 = static_cast<Permissions>(3);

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
			low.setValue(this, G3D::Vector2int16(r.xy()));
			high.setValue(this, G3D::Vector2int16(r.zw()));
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
