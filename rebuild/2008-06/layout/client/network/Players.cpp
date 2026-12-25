// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Players.h"
#include "util/Region2.h"
#include <boost/bind.hpp>
#include "AppUnit49C_2008/Streaming2008.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/BodyMovers.h"
#include "script/ScriptContext.h"
#include "v8datamodel/ClickDetector.h"

namespace RBX
{
	namespace Network
	{
		// 0049cb30
		void Players::chat(std::string message)
		{
			if (!localPlayer)
				throw std::runtime_error("No local Player to chat from");

			RakNet::BitStream bitStream;
			bitStream << (unsigned char)0x51; // ID_CHAT_ALL (2008 numbering: ID_DATA is 0x4e, ID_PHYSICS 0x50)

			// INFERRED: the target registers the guid (0049bba0) before reading it inline (+8 scope, +0xc index); the
			Player* player = localPlayer.get();
			player->registerGuid();
			Guid::Data data;
			player->getGuid().extract(data);

			bitStream << data.scope->toString();
			bitStream << data.index;
			bitStream << message;

			peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 2, UNASSIGNED_SYSTEM_ADDRESS, true);

			ChatMessage event(message.c_str(), localPlayer);
			Notifier<Players, ChatMessage>::raise(event);
		}
	}
}

// Network::Client / Network::Server come from the native 2008
// headers Network/Client2008.h / Network/Server2008.h (clientIsPresent 0049fe20, serverIsPresent 004a40d0); they
// replace the earlier declaration-only stand-ins "Client.h" / "Server.h" (tests/NativeNetworkPlayersPeers.h).

template<class Class>
class PluginInterfaceAdapter : public PluginInterface
{
private:
	Class* c;

protected:
	PluginInterfaceAdapter(Class* c) : PluginInterface(), c(c) {}

public:
	virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet);
};

// PluginInterfaceAdapter<Players>::OnReceive 0049df50: forward to owner at +4, then map bool to RakNet result.
template<class Class>
PluginReceiveResult PluginInterfaceAdapter<Class>::OnReceive(RakPeerInterface* peer, Packet* packet)
{
	return c->OnReceive(peer, packet) ? RR_CONTINUE_PROCESSING : RR_STOP_PROCESSING_AND_DEALLOCATE;
}

namespace RBX
{
	namespace Network
	{
		char sPlayers[] = "Players"; // 0093784c (.data; classDescriptor 0049a8a0)
	}

	// Template members the shared headers only declare (same definitions as Feature.cpp).
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const
	{
		return className();
	}

	namespace Reflection
	{
		// Declared (not defined) in reflection/reflection.h; ReportAbuse 0049b3b0 is its instance.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2()
		{
			declareSignature(arg1Name, arg2Name);
		}
	}
}

using namespace RBX;
using namespace RBX::Network;

// Dynamic initializers 007f17c0..007f1a30, in this order.
// ReportAbuse (007f18c0) and SetAbuseReportUrl (007f1980) push security level 4; the current reflection/function.h
// FunctionDescriptor::Security names only 0 and 1, so the value is cast until that header gains the 2008 enumerator.
static Reflection::PropDescriptor<Players, int> propPlayerCount(
    "NumPlayers", "Data", &Players::numPlayers, NULL, Reflection::PropertyDescriptor::UI); // 009703a8
static Reflection::PropDescriptor<Players, int> propPlayerMaxCount("MaxPlayers", "Data", &Players::getMaxPlayers,
    &Players::setMaxPlayers, Reflection::PropertyDescriptor::STANDARD); // 0097029c
Reflection::RefPropDescriptor<Players, Player> Players::propLocalPlayer(
    "LocalPlayer", "Data", &Players::getLocalPlayer, NULL, Reflection::PropertyDescriptor::STANDARD); // 00970388
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(int), 1> func_GetPlayerByID(
    &Players::getPlayerByID, "GetPlayerByID", "userID", Reflection::FunctionDescriptor::AnyCaller); // 00970340
static Reflection::BoundFuncDesc<Players, void(std::string), 1> funcChat(
    &Players::chat, "Chat", "message", Reflection::FunctionDescriptor::AnyCaller); // 009704d8
static Reflection::BoundFuncDesc<Players, void(boost::shared_ptr<Instance>, std::string), 2> funcReportAbuse(
    &Players::reportAbuse, "ReportAbuse", "player", "message",
    static_cast<Reflection::FunctionDescriptor::Security>(4)); // 00970408
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void), 0>
    func_players(&Players::getPlayers, "players", Reflection::FunctionDescriptor::NeedTrustedCaller); // 009702b8
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void), 0>
    func_GetPlayers(&Players::getPlayers, "GetPlayers", Reflection::FunctionDescriptor::NeedTrustedCaller); // 009703c8
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(int), 1> func_createLocalPlayer(
    &Players::createLocalPlayer, "CreateLocalPlayer", "userId", Reflection::FunctionDescriptor::AnyCaller); // 009702f8
static Reflection::BoundFuncDesc<Players, void(std::string), 1> func_setAbuseReportUrl(&Players::setAbuseReportUrl,
    "SetAbuseReportUrl", "url", static_cast<Reflection::FunctionDescriptor::Security>(4)); // 00970558
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(boost::shared_ptr<Instance>), 1>
    func_playerFromCharacterOld(&Players::playerFromCharacter, "playerFromCharacter", "character",
        Reflection::FunctionDescriptor::NeedTrustedCaller); // 009705a0
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(boost::shared_ptr<Instance>), 1>
    func_playerFromCharacter(&Players::playerFromCharacter, "GetPlayerFromCharacter", "character",
        Reflection::FunctionDescriptor::NeedTrustedCaller); // 00970458
static Reflection::SignalDesc<Players, void(boost::shared_ptr<Instance>)> event_PlayerAdded(
    "PlayerAdded", "player"); // 009704a0
static Reflection::SignalDesc<Players, void(boost::shared_ptr<Instance>)> event_PlayerRemoving(
    "PlayerRemoving", "player"); // 00970520

namespace RBX
{
	namespace Network
	{
		class Players::Plugin : public PluginInterfaceAdapter<Players>
		{
		public:
			Plugin(Players* players) : PluginInterfaceAdapter<Players>(players) {}
		};

		Players::Players() : players(std::vector<boost::shared_ptr<Instance> >()), peer(NULL), maxPlayers(12)
		{
			setName("Players");
			plugin.reset(new Plugin(this));
		}

		Players::~Players()
		{
			if (peer)
				peer->DetachPlugin(plugin.get());

			peer = NULL;
		}

		// 00495e60
		bool Players::clientIsPresent(const Instance* context, bool testInDatamodel)
		{
			return Client::clientIsPresent(context, testInDatamodel);
		}

		bool Players::serverIsPresent(const Instance* context, bool testInDatamodel)
		{
			return Server::serverIsPresent(context, testInDatamodel);
		}

		bool Players::frontendProcessing(const Instance* context, bool testInDatamodel)
		{
			const ServiceProvider* sp = ServiceProvider::findServiceProvider(context);
			return sp && !Server::serverIsPresent(context, testInDatamodel);
		}

		bool Players::backendProcessing(const Instance* context, bool testInDatamodel)
		{
			const ServiceProvider* sp = ServiceProvider::findServiceProvider(context);
			return sp && !Client::clientIsPresent(context, testInDatamodel);
		}

		void Players::onEvent(const Player* source, CharacterAdded event)
		{
			const_cast<Player*>(source)->rebuildBackpack();
		}

		void Players::onChildAdded(Instance* child)
		{
			Player* player = dynamic_cast<Player*>(child);
			if (!player)
				return;

			if (player->getUserID() > 0)
			{
				boost::shared_ptr<Instance> otherPlayer = getPlayerByID(player->getUserID());
				if (otherPlayer)
					otherPlayer->setParent(NULL);
			}

			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myPlayers = players.write();
			myPlayers->push_back(shared_from(child));

			if (backendProcessing(this, true))
			{
				player->Notifier<Player, CharacterAdded>::addListener(this);
				player->rebuildBackpack();

				if (Teams* teams = ServiceProvider::find<Teams>(this))
					teams->assignNewPlayerToTeam(player);

				event_PlayerAdded.fire(this, shared_from(player));
			}
		}

		void Players::onChildRemoving(Instance* child)
		{
			Player* player = dynamic_cast<Player*>(child);
			if (!player)
				return;

			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myPlayers = players.write();
			myPlayers->erase(std::find(myPlayers->begin(), myPlayers->end(), shared_from(child)));

			if (backendProcessing(this, false))
				event_PlayerRemoving.fire(this, shared_from(player));

			Notifier<Player, CharacterAdded>::disconnect(player, this);
		}

		bool Players::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Player*>(instance) != NULL;
		}

		bool Players::canReportAbuse() const
		{
			return abuseReporter || clientIsPresent(this, true);
		}

		void Players::setConnection(RakPeerInterface* peer)
		{
			if (this->peer)
				this->peer->DetachPlugin(plugin.get());

			this->peer = peer;

			if (peer)
				peer->AttachPlugin(plugin.get());
		}

		Player* Players::findLocalPlayer(const Instance* context)
		{
			Players* players = ServiceProvider::find<Players>(context);
			return players ? players->getLocalPlayer() : NULL;
		}

		ModelInstance* Players::findLocalCharacter(const Instance* context)
		{
			Player* player = Players::findLocalPlayer(context);
			return player ? player->getCharacter() : NULL;
		}

		void Players::setAbuseReportUrl(std::string value)
		{
			if (value.empty())
				abuseReporter.reset(NULL);
			else
				abuseReporter.reset(new AbuseReporter(value));
		}

		void Players::setMaxPlayers(int value)
		{
			if (value != maxPlayers)
			{
				maxPlayers = value;
				raisePropertyChanged(propPlayerMaxCount);
			}
		}

		void Players::reportAbuse(boost::shared_ptr<Instance> player, std::string comment)
		{
			reportAbuse(dynamic_cast<Player*>(player.get()), comment);
		}

		boost::shared_ptr<Instance> Players::playerFromCharacter(boost::shared_ptr<Instance> character)
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > myPlayers = getPlayers();

			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = myPlayers->begin();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = myPlayers->end();

			for (; iter != end; iter++)
			{
				if (static_cast<Player*>(iter->get())->getCharacter() == static_cast<ModelInstance*>(character.get()))
					return *iter;
			}

			return boost::shared_ptr<Instance>();
		}

		boost::shared_ptr<Instance> Players::getPlayerByID(int userID)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = players->begin();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = players->end();

			for (; iter != end; iter++)
			{
				if (static_cast<Player*>(iter->get())->getUserID() == userID)
					return *iter;
			}

			return boost::shared_ptr<Instance>();
		}

		void Players::onChildChanged(Instance* instance, const PropertyChanged& event)
		{
			if (instance == localPlayer.get() && &event.getProperty().getDescriptor() == &Player::prop_SuperSafeChat)
			{
				bool s = localPlayer ? Player::prop_SuperSafeChat.getValue(localPlayer.get()) : false;
				Notifier<Players, SuperSafeChanged>::raise(SuperSafeChanged(s));
			}
		}

		boost::shared_ptr<Instance> Players::createLocalPlayer(int userId)
		{
			if (localPlayer)
				throw std::runtime_error("Local player already exists");

			{
				Security::Impersonator impersonate(Security::Replicator);
				localPlayer = Creatable<Instance>::create<Player>();
			}
			localPlayer->setUserID(userId);
			localPlayer->setParent(this);
			raisePropertyChanged(propLocalPlayer);

			bool s = localPlayer ? Player::prop_SuperSafeChat.getValue(localPlayer.get()) : false;
			Notifier<Players, SuperSafeChanged>::raise(SuperSafeChanged(s));

			return localPlayer;
		}
	}

	void makeGuidString(std::string& result); // 005a80d0 (body in Guid.cpp / GuidGeneration.cpp)

	namespace Network
	{
		// 00496c20: callers Players::chat 0049cb30 and 0049d770; default-constructs
		// time +0x00, message +0x1c from the const char*, copies source +0x38, clears destination +0x40, then
		// makeGuidString 005a80d0 fills +0x00 (EH states 1..4 follow the member order).
		// 0049acd0: static Players::getPlayerFromCharacter (callers include
		// SpawnLocation touched 005d1ec0 and Inferred_006195b0): find<Players> 00491d50, shared_from 00618a40,
		Player* Players::getPlayerFromCharacter(Instance* character)
		{
			Players* players = ServiceProvider::find<Players>(character);
			if (players)
			{
				boost::shared_ptr<Instance> found = players->playerFromCharacter(shared_from(character));
				return static_cast<Player*>(found.get());
			}
			else
			{
				return NULL;
			}
		}

		ChatMessage::ChatMessage(const char* message, boost::shared_ptr<Player> source)
		    : message(message),
		      source(source)
		{
			makeGuidString(time);
		}
	}
}

#ifdef PLAYER_HEADER_DECLARES_EVENT_CHATTED
#include "v8datamodel/GameSettings.h"
#include "util/standardout.h"
#include <algorithm>
#include <boost/bind.hpp>
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include <boost/thread/once.hpp>
#include <intrin.h>

namespace RBX
{
	namespace Network
	{
		void Players::addChatMessage(const ChatMessage& message)
		{
			chatHistory.push_front(message);

			while (chatHistory.size() > (size_t)GameSettings::singleton().chatHistory)
				chatHistory.pop_back();

			Notifier<Players, ChatMessage>::raise(message);
			Player::event_Chatted.fire(message.source.get(), message.message, message.destination);
		}

	}
}
#endif

// 00496ff0: std::list<ChatMessage>::_Incsize (max_size 0x38e38e3 = ~0u / 0x48,
// "list<T> too long"); its only caller is the chatHistory push 0049d630 (Players::addChatMessage, not built here).

bool RBX::Network::Players::superSafeOn() const
{
	if (localPlayer)
		return Player::prop_SuperSafeChat.getValue(localPlayer.get());
	return false;
}

namespace RBX
{
	namespace Network
	{
	}
}

using namespace RBX;
using namespace RBX::Reflection;

struct Fn0049d450Self
{
	char padding[0x1ac];
	int value; // INFERRED: field at +0x1ac compared and stored by target
};

extern "C" void __fastcall fn_0049d450(Fn0049d450Self* self, int unusedEdx, int v)
{
	if (v != self->value)
	{
		self->value = v;
		// edx is passed through unchanged, so the tail call emits no "xor edx, edx"
		((RBX::Instance*)self)
		    ->raisePropertyChanged(*(const RBX::Reflection::PropertyDescriptor*)(reinterpret_cast<void*>(0x97029c)));
	}
}

// ---- merged from Players_backendProcessing.cpp ----
// INFERRED: unknown globals (property descriptor desc_FrontendMouseClick and signal descriptor event_MouseClick)
extern "C" char g_0097bf64[];
extern "C" char g_0097bf80[];

extern "C" void __fastcall fn_00629ac0(RBX::ClickDetector* self, int unusedEdx, RBX::PartInstance* part, float distance)
{
	float& maxActivationDistance = *reinterpret_cast<float*>(reinterpret_cast<char*>(self) + 0x144);
	bool& frontendMouseClick = *reinterpret_cast<bool*>(reinterpret_cast<char*>(self) + 0x148);
	if (distance < maxActivationDistance)
	{
		frontendMouseClick = !frontendMouseClick;
		self->raisePropertyChanged(*reinterpret_cast<const RBX::Reflection::PropertyDescriptor*>(g_0097bf64));
		if (RBX::Network::Players::backendProcessing(self, true))
		{
			reinterpret_cast<RBX::Reflection::SignalDesc<RBX::ClickDetector, void(void)>*>(g_0097bf80)->fire(self);
		}
	}
}

template void std::list<RBX::Network::ChatMessage>::_Incsize(std::list<RBX::Network::ChatMessage>::size_type);
template class boost::scoped_ptr<RBX::Network::Players::Plugin>;
template class boost::shared_ptr<RBX::Network::AbuseReporter::data>;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Network::Players, RBX::Network::ChatMessage>*> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Network::ChatMessage> >;
template class std::allocator<RBX::Network::ChatMessage>;
template class std::allocator<
    std::_List_nod<RBX::Network::ChatMessage, std::allocator<RBX::Network::ChatMessage> >::_Node*>;
template class std::vector<RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>*,
    std::allocator<RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>*> >;
template class BoundFuncDesc<Network::Server, int(void), 0>;
template class BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1>;
template class BoundFuncDesc<Lighting, float(void), 0>;
template class BoundFuncDesc<Lighting, G3D::Vector3(void), 0>;
template class BoundFuncDesc<PartInstance, float(void), 0>;
template class BoundFuncDesc<ScriptContext, void(double), 1>;
template class BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1>;
template class BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0>;
template class BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0>;

namespace RBX
{
	namespace Network
	{
		bool Players::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			switch (packet->data[0])
			{
			case 0x51: // ID_CHAT_ALL (2008 numbering)
				try
				{
					RakNet::BitStream inBitstream(packet->data, packet->length, false);
					inBitstream.IgnoreBits(8);

					std::string foo;
					inBitstream >> foo;

					Guid::Data id;
					id.scope = &Name::lookup(foo);
					inBitstream >> id.index;

					Instance* player = NULL;
					GuidItem<Instance>::lookupByGuid(id, player);

					std::string message;
					inBitstream >> message;

					if (!player)
					{
						StandardOut::singleton()->print(MESSAGE_WARNING, "Chat message from unknown Player %s %s",
						    packet->systemAddress.ToString(true), message.c_str());
					}
					else if (player->getParent() == this)
					{
						ChatMessage event(message.c_str(), shared_from_polymorphic_downcast<Player>(player));
						addChatMessage(event);

						peer->Send(reinterpret_cast<const char*>(packet->data), packet->length, HIGH_PRIORITY, RELIABLE,
						    2, packet->systemAddress, true);
					}
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Players::OnReceive packet %d: %s", packet->data[0], e.what());
				}
				return false;

			case 0x52: // abuse report (2008 numbering)
				try
				{
					if (abuseReporter)
					{
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);

						AbuseReport r;
						inBitstream >> r.submitterID;
						inBitstream >> r.allegedAbuserID;
						inBitstream >> r.comment;

						abuseReporter->add(r, chatHistory);
					}
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Players::OnReceive packet %d: %s", packet->data[0], e.what());
				}
				return false;

			default:
				return true;
			}
		}

		void AbuseReporter::add(AbuseReport& r, const std::list<ChatMessage>& chatHistory)
		{
			std::for_each(
			    chatHistory.begin(), chatHistory.end(), boost::bind(&AbuseReport::addMessage, boost::ref(r), _1));

			{
				boost::mutex::scoped_lock lock(_data->requestSync);
				_data->queue.push(r);
			}

			requestProcessor->wake();
		}

		void Players::reportAbuse(Player* player, std::string comment)
		{
			if (abuseReporter)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Submitting abuse report from %s",
				    player ? player->getName().c_str() : "[[[anonymous]]]");

				AbuseReport r;
				r.submitterID = localPlayer ? localPlayer->getUserID() : 0;
				r.allegedAbuserID = player ? player->getUserID() : 0;
				r.comment = comment;
				abuseReporter->add(r, chatHistory);
			}
			else
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Sending abuse report to game server via Raknet");

				if (!peer)
					throw std::runtime_error("Can't report abuse: Not in a networked game");

				RakNet::BitStream bitStream;
				bitStream << (unsigned char)0x52; // ID_REPORT_ABUSE (2008 numbering, FilePacketLogger 004aae00)
				bitStream << (localPlayer ? localPlayer->getUserID() : 0);
				bitStream << (player ? player->getUserID() : 0);
				bitStream << comment;

				peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 2, UNASSIGNED_SYSTEM_ADDRESS, true);
			}
		}
	}
}

template std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::list<
    RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >(
    std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> > const&);

template void std::list<RBX::Network::AbuseReport::Message,
    std::allocator<RBX::Network::AbuseReport::Message> >::_Insert<std::list<RBX::Network::AbuseReport::Message,
    std::allocator<RBX::Network::AbuseReport::Message> >::_Const_iterator<1> >(
    std::list<RBX::Network::AbuseReport::Message,
        std::allocator<RBX::Network::AbuseReport::Message> >::_Const_iterator<1>,
    std::list<RBX::Network::AbuseReport::Message,
        std::allocator<RBX::Network::AbuseReport::Message> >::_Const_iterator<1>,
    std::list<RBX::Network::AbuseReport::Message,
        std::allocator<RBX::Network::AbuseReport::Message> >::_Const_iterator<1>,
    std::forward_iterator_tag);

namespace RBX
{
	extern template boost::shared_ptr<Network::Players> Creatable<Instance>::create<Network::Players>();

	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class>
	size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class>
	Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (!service)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template Network::Players* ServiceProvider::create<Network::Players>() const;
}

template G3D::Array<G3D::Vector4>& G3D::Array<G3D::Vector4>::operator=(const G3D::Array<G3D::Vector4>&);

namespace RBX
{
	namespace Network
	{
		// 004974f0
		void Players::addClientRegion(boost::shared_ptr<Instance> child, Region2& region)
		{
			if (Player* player = dynamic_cast<Player*>(child.get()))
			{
				G3D::Vector4 r((float)player->clientSimulateLow.x, (float)player->clientSimulateLow.y,
				    (float)player->clientSimulateHigh.x, (float)player->clientSimulateHigh.y);
				region.regions.append(r);
			}
		}

		// 004995d0
		void Players::buildClientRegion(Region2& region)
		{
			region.invert = true;
			visitChildren(boost::bind(&Players::addClientRegion, this, _1, region));
		}
	}
}


namespace RBX
{
	// 00577690
	const Region2& Region2::getInfinite()
	{
		static Region2 instance;
		return instance;
	}

	namespace Network
	{
		// 00574fe0
		int Players::getGameMode(const Instance* context)
		{
			bool client = Client::clientIsPresent(context, true);
			bool server = Server::serverIsPresent(context, true);
			bool hasPlayer = Players::findLocalPlayer(context) != 0;
			if (server)
				return 0;
			if (client)
				return hasPlayer ? 1 : 2;
			return hasPlayer ? 3 : 4;
		}
	}
}

// ---- merged from PlayersAbuseReport.cpp ----
namespace RBX
{
	namespace Network
	{
		AbuseReporter::AbuseReporter(std::string abuseUrl) : _data(new data())
		{
			requestProcessor.reset(
			    new worker_thread(boost::bind(&AbuseReporter::processRequests, _data, abuseUrl), "rbx_abusereporter"));
		}
	}
}
