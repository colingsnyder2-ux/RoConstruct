// Players.cpp
// Players service: player list, local player, chat and abuse reports.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Players.h"
#include "util/Region2.h"
#include "util/Streaming.h"
#include "Network/Client.h"
#include "Network/Server.h"
#include "Network/PacketIds.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/BodyMovers.h"
#include "script/ScriptContext.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/GameSettings.h"
#include "util/GuidItemRegistry.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	namespace Network
	{
		// Sends a chat message from the local player to everyone.
		void Players::chat(std::string message)
		{
			if (!localPlayer)
				throw std::runtime_error("No local Player to chat from");

			RakNet::BitStream bitStream;
			bitStream << static_cast<unsigned char>(ID_CHAT_ALL);

			Guid::Data data;
			localPlayer->getGuid().extract(data);

			bitStream << data.scope->toString();
			bitStream << data.index;
			bitStream << message;

			peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 2, UNASSIGNED_SYSTEM_ADDRESS, true);

			ChatMessage event(message.c_str(), localPlayer);
			Notifier<Players, ChatMessage>::raise(event);
		}
	}
}

template <class Class>
class PluginInterfaceAdapter : public PluginInterface
{
private:
	Class* c;

protected:
	PluginInterfaceAdapter(Class* c) : PluginInterface(), c(c) {}

public:
	virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet);
};

// Forwards to the owner, then maps the bool to a RakNet result.
template <class Class>
PluginReceiveResult PluginInterfaceAdapter<Class>::OnReceive(RakPeerInterface* peer, Packet* packet)
{
	return c->OnReceive(peer, packet) ? RR_CONTINUE_PROCESSING : RR_STOP_PROCESSING_AND_DEALLOCATE;
}

namespace RBX
{
	namespace Network
	{
		char sPlayers[] = "Players";
	}
}

using namespace RBX;
using namespace RBX::Network;

// ReportAbuse and SetAbuseReportUrl require security level 4, which FunctionDescriptor::Security does not name.
static Reflection::PropDescriptor<Players, int> propPlayerCount(
    "NumPlayers", "Data", &Players::numPlayers, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Players, int> propPlayerMaxCount(
    "MaxPlayers", "Data", &Players::getMaxPlayers, &Players::setMaxPlayers, Reflection::PropertyDescriptor::STANDARD);
Reflection::RefPropDescriptor<Players, Player> Players::propLocalPlayer(
    "LocalPlayer", "Data", &Players::getLocalPlayer, NULL, Reflection::PropertyDescriptor::STANDARD);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(int), 1> func_GetPlayerByID(
    &Players::getPlayerByID, "GetPlayerByID", "userID", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Players, void(std::string), 1> funcChat(
    &Players::chat, "Chat", "message", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Players, void(boost::shared_ptr<Instance>, std::string), 2> funcReportAbuse(
    &Players::reportAbuse, "ReportAbuse", "player", "message",
    static_cast<Reflection::FunctionDescriptor::Security>(4));
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void), 0>
    func_players(&Players::getPlayers, "players", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void), 0>
    func_GetPlayers(&Players::getPlayers, "GetPlayers", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(int), 1> func_createLocalPlayer(
    &Players::createLocalPlayer, "CreateLocalPlayer", "userId", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<Players, void(std::string), 1> func_setAbuseReportUrl(
    &Players::setAbuseReportUrl, "SetAbuseReportUrl", "url", static_cast<Reflection::FunctionDescriptor::Security>(4));
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(boost::shared_ptr<Instance>), 1>
    func_playerFromCharacterOld(&Players::playerFromCharacter, "playerFromCharacter", "character",
        Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<Players, boost::shared_ptr<Instance>(boost::shared_ptr<Instance>), 1>
    func_playerFromCharacter(&Players::playerFromCharacter, "GetPlayerFromCharacter", "character",
        Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::SignalDesc<Players, void(boost::shared_ptr<Instance>)> event_PlayerAdded("PlayerAdded", "player");
static Reflection::SignalDesc<Players, void(boost::shared_ptr<Instance>)> event_PlayerRemoving(
    "PlayerRemoving", "player");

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

		// Detaches the network plugin.
		Players::~Players()
		{
			if (peer)
				peer->DetachPlugin(plugin.get());

			peer = NULL;
		}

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

		// Adds a new player, replacing one with the same user id, then assigns a team and fires PlayerAdded.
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

		// Removes a leaving player and fires PlayerRemoving on the server.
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

		// Moves the plugin to a new network peer.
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

		// Creates or removes the abuse reporter for the given URL.
		void Players::setAbuseReportUrl(std::string value)
		{
			if (value.empty())
				abuseReporter.reset(NULL);
			else
				abuseReporter.reset(new AbuseReporter(value));
		}

		// Sets the player limit and notifies.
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

		// Finds the player who controls a character model.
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

		// Finds a player by user id.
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

		// Raises an event when the local player's safe chat setting changes.
		void Players::onChildChanged(Instance* instance, const PropertyChanged& event)
		{
			if (instance == localPlayer.get() && &event.getProperty().getDescriptor() == &Player::prop_SuperSafeChat)
			{
				bool superSafe = localPlayer ? Player::prop_SuperSafeChat.getValue(localPlayer.get()) : false;
				Notifier<Players, SuperSafeChanged>::raise(SuperSafeChanged(superSafe));
			}
		}

		// Creates the local player, failing if one already exists.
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

			bool superSafe = localPlayer ? Player::prop_SuperSafeChat.getValue(localPlayer.get()) : false;
			Notifier<Players, SuperSafeChanged>::raise(SuperSafeChanged(superSafe));

			return localPlayer;
		}
	}

	void makeGuidString(std::string& result);

	namespace Network
	{
		// Returns the player who owns the given character.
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
		    : message(message), source(source)
		{
			makeGuidString(time);
		}

		// Adds a message to chat history and fires the chat events.
		void Players::addChatMessage(const ChatMessage& message)
		{
			chatHistory.push_front(message);

			while (chatHistory.size() > static_cast<size_t>(GameSettings::singleton().chatHistory))
				chatHistory.pop_back();

			Notifier<Players, ChatMessage>::raise(message);
			Player::event_Chatted.fire(message.source.get(), message.message, message.destination);
		}
	}
}

// Returns the local player's safe chat setting.
bool RBX::Network::Players::superSafeOn() const
{
	if (localPlayer)
		return Player::prop_SuperSafeChat.getValue(localPlayer.get());
	return false;
}

using namespace RBX::Reflection;

template class BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1>;
template class BoundFuncDesc<Lighting, float(void), 0>;
template class BoundFuncDesc<PartInstance, float(void), 0>;

namespace RBX
{
	namespace Network
	{
		// Handles incoming chat packets.
		bool Players::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			switch (packet->data[0])
			{
				case ID_CHAT_ALL:
					try
					{
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);

						std::string scope;
						inBitstream >> scope;

						Guid::Data id;
						id.scope = &Name::lookup(scope);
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

							peer->Send(reinterpret_cast<const char*>(packet->data), packet->length, HIGH_PRIORITY,
							    RELIABLE, 2, packet->systemAddress, true);
						}
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Players::OnReceive packet %d: %s", packet->data[0], e.what());
					}
					return false;

				case ID_REPORT_ABUSE:
					try
					{
						if (abuseReporter)
						{
							RakNet::BitStream inBitstream(packet->data, packet->length, false);
							inBitstream.IgnoreBits(8);

							AbuseReport report;
							inBitstream >> report.submitterID;
							inBitstream >> report.allegedAbuserID;
							inBitstream >> report.comment;

							abuseReporter->add(report, chatHistory);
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

		// Attaches chat history to a report and queues it for sending.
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

		// Submits an abuse report about a player.
		void Players::reportAbuse(Player* player, std::string comment)
		{
			if (abuseReporter)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Submitting abuse report from %s",
				    player ? player->getName().c_str() : "[[[anonymous]]]");

				AbuseReport report;
				report.submitterID = localPlayer ? localPlayer->getUserID() : 0;
				report.allegedAbuserID = player ? player->getUserID() : 0;
				report.comment = comment;
				abuseReporter->add(report, chatHistory);
			}
			else
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Sending abuse report to game server via Raknet");

				if (!peer)
					throw std::runtime_error("Can't report abuse: Not in a networked game");

				RakNet::BitStream bitStream;
				bitStream << static_cast<unsigned char>(ID_REPORT_ABUSE);
				bitStream << (localPlayer ? localPlayer->getUserID() : 0);
				bitStream << (player ? player->getUserID() : 0);
				bitStream << comment;

				peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 2, UNASSIGNED_SYSTEM_ADDRESS, true);
			}
		}

		// Appends a player's simulation region to the region list.
		void Players::addClientRegion(boost::shared_ptr<Instance> child, Region2& region)
		{
			if (Player* player = dynamic_cast<Player*>(child.get()))
			{
				G3D::Vector4 r(player->clientSimulateLow.x, player->clientSimulateLow.y, player->clientSimulateHigh.x,
				    player->clientSimulateHigh.y);
				region.regions.append(r);
			}
		}

		void Players::buildClientRegion(Region2& region)
		{
			region.invert = true;
			visitChildren(boost::bind(&Players::addClientRegion, this, _1, region));
		}

		AbuseReporter::AbuseReporter(std::string abuseUrl) : _data(new data())
		{
			requestProcessor.reset(
			    new worker_thread(boost::bind(&AbuseReporter::processRequests, _data, abuseUrl), "rbx_abusereporter"));
		}

		// Adds a chat line with its sender id to the report.
		void AbuseReport::addMessage(const ChatMessage& cm)
		{
			int userID = cm.source ? cm.source->getUserID() : 0;
			Message m = {userID, cm.message, cm.time};
			messages.push_back(m);
		}
	}
}

// INFERRED: the dummy filter follows the disassembly; no original source.
#include "Network/CrashReporter.h"

bool WriteFileWithDirectories(const char* path, char* data, unsigned dataLength);
void AddSlash(char* input);

enum
{
	AOC_WRITE_TO_DISK = 4,
	AOC_SILENT_MODE = 8
};

LONG CrashReporter::ProcessException(_EXCEPTION_POINTERS* ExceptionInfo)
{
	_MINIDUMP_EXCEPTION_INFORMATION eInfo;
	char dumpFilepath[MAX_PATH];
	char appDescriptor[MAX_PATH];
	char dumpFilename[MAX_PATH];

	if (!(controls.actionToTake & AOC_SILENT_MODE))
	{
		sprintf(appDescriptor, "%s has crashed.\nGenerate a report?", controls.appName);
		if (MessageBox(NULL, appDescriptor, "Crash Reporter", MB_YESNO) == IDNO)
		{
			return EXCEPTION_CONTINUE_SEARCH;
		}
	}

	sprintf(appDescriptor, "%s %s", controls.appName, controls.appVersion);

	if (controls.actionToTake & AOC_WRITE_TO_DISK)
	{
		strcpy(dumpFilepath, controls.pathToMinidump);
		WriteFileWithDirectories(dumpFilepath, NULL, 0);
		AddSlash(dumpFilepath);

		strcpy(dumpFilename, appDescriptor);
		unsigned int length = strlen(appDescriptor);
		for (unsigned int i = 0; i < length; i++)
		{
			if (dumpFilename[i] == ':')
			{
				dumpFilename[i] = '.';
			}
		}

		strcat(dumpFilepath, dumpFilename);
		strcat(dumpFilepath, ".dmp");

		HANDLE hFile =
		    CreateFile(dumpFilepath, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			return EXCEPTION_CONTINUE_SEARCH;
		}

		eInfo.ThreadId = GetCurrentThreadId();
		eInfo.ExceptionPointers = ExceptionInfo;
		eInfo.ClientPointers = FALSE;

		LONG result = EXCEPTION_EXECUTE_HANDLER;
		if (!MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, (MINIDUMP_TYPE)controls.minidumpType,
		        ExceptionInfo ? &eInfo : NULL, NULL, NULL))
		{
			result = EXCEPTION_CONTINUE_SEARCH;
		}

		CloseHandle(hFile);
		return result;
	}

	return EXCEPTION_EXECUTE_HANDLER;
}

LPTOP_LEVEL_EXCEPTION_FILTER WINAPI MyDummySetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER)
{
	return NULL;
}

// Patches SetUnhandledExceptionFilter so later callers cannot replace the crash handler.
BOOL PreventSetUnhandledExceptionFilter()
{
	HMODULE kernel = LoadLibraryA("kernel32.dll");
	if (!kernel)
		return FALSE;
	void* entry = GetProcAddress(kernel, "SetUnhandledExceptionFilter");
	if (!entry)
		return FALSE;
	unsigned char jump[100];
	DWORD relative = (DWORD)&MyDummySetUnhandledExceptionFilter - ((DWORD)entry + 5);
	jump[0] = 0xE9;
	memcpy(&jump[1], &relative, sizeof(relative));
	SIZE_T written;
	return WriteProcessMemory(GetCurrentProcess(), entry, jump, sizeof(relative) + 1, &written);
}

LONG WINAPI CrashExceptionFilter(_EXCEPTION_POINTERS* ExceptionInfo)
{
	return CrashReporter::singleton->ProcessException(ExceptionInfo);
}

void CrashReporter::Start()
{
	SetUnhandledExceptionFilter(CrashExceptionFilter);
	PreventSetUnhandledExceptionFilter();
}

CrashReporter* CrashReporter::singleton = 0;

#include "Network/NetworkSettings.h"

namespace RBX
{
	const char sNetworkSettings[] = "NetworkSettings";

	Reflection::EnumDesc<NetworkSettings::PhysicsSendMethod>::EnumDesc()
	    : EnumDescriptor("PhysicsSendMethod", typeid(NetworkSettings::PhysicsSendMethod))
	{
		addPair(NetworkSettings::ErrorComputation, "ErrorComputation");
		addPair(NetworkSettings::RoundRobin, "RoundRobin");
	}

	Reflection::EnumDesc<NetworkSettings::PhysicsReceiveMethod>::EnumDesc()
	    : EnumDescriptor("PhysicsReceiveMethod", typeid(NetworkSettings::PhysicsReceiveMethod))
	{
		addPair(NetworkSettings::Direct, "Direct");
		addPair(NetworkSettings::Interpolation, "Interpolation");
	}

	static Reflection::BoundProp<bool, 1> prop_PrintInstances(
	    "PrintInstances", "Diagnostics", &NetworkSettings::printInstances, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_PrintProperties(
	    "PrintProperties", "Diagnostics", &NetworkSettings::printProperties, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_PrintPacketBuffer("PrintPacketBuffer", "Diagnostics",
	    &NetworkSettings::printPacketBuffer, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_PrintPhysicsErrors("PrintPhysicsErrors", "Diagnostics",
	    &NetworkSettings::printPhysicsErrors, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test1(
	    "Test1", "Diagnostics", &NetworkSettings::test1, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test2(
	    "Test2", "Diagnostics", &NetworkSettings::test2, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test3(
	    "Test3", "Diagnostics", &NetworkSettings::test3, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_Test4(
	    "Test4", "Diagnostics", &NetworkSettings::test4, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_MaxSendBPS(
	    "MaxSendBPS", "Simulator", &NetworkSettings::maxSendBPS, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_MinExtraPing(
	    "MinExtraPing", "Simulator", &NetworkSettings::minExtraPing, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ExtraPingVariance("ExtraPingVariance", "Simulator",
	    &NetworkSettings::extraPingVariance, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<NetworkSettings, NetworkSettings::PhysicsSendMethod> prop_PhysicsSend(
	    "PhysicsSend", "Replication", &NetworkSettings::getPhysicsSendMethod, &NetworkSettings::setPhysicsSendMethod,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<NetworkSettings, NetworkSettings::PhysicsReceiveMethod> prop_PhysicsReceive(
	    "PhysicsReceive", "Replication", &NetworkSettings::getPhysicsReceiveMethod,
	    &NetworkSettings::setPhysicsReceiveMethod, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_PhysicsReplicationUpdateRate("PhysicsReplicationUpdateRate",
	    "Replication", &NetworkSettings::physicsReplicationUpdateRate, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_MaxSendBuffer(
	    "MaxSendBuffer", "Replication", &NetworkSettings::maxSendBuffer, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_PhysicsMtuAdjust("PhysicsMtuAdjust", "Replication",
	    &NetworkSettings::physicsMtuAdjust, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ReplicationMtuAdjust("ReplicationMtuAdjust", "Replication",
	    &NetworkSettings::replicationMtuAdjust, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<float, 1> prop_SendRate(
	    "SendRate", "Replication", &NetworkSettings::sendRate, Reflection::PropertyDescriptor::STANDARD);

	NetworkSettings::NetworkSettings()
	    : printPhysicsErrors(false),
	      printInstances(false),
	      printProperties(false),
	      printPacketBuffer(false),
	      physicsSendMethod(ErrorComputation),
	      physicsReceiveMethod(Interpolation),
	      physicsReplicationUpdateRate(3000),
	      test1(false),
	      test2(false),
	      test3(false),
	      test4(false),
	      physicsMtuAdjust(-80),
	      replicationMtuAdjust(-200),
	      maxSendBuffer(1),
	      sendRate(90.0f),
	      maxSendBPS(0),
	      minExtraPing(0),
	      extraPingVariance(0)
	{
		setName("Network");
	}

	// Sets how physics is sent.
	void NetworkSettings::setPhysicsSendMethod(const PhysicsSendMethod& value)
	{
		if (value != physicsSendMethod)
		{
			physicsSendMethod = value;
			raisePropertyChanged(prop_PhysicsSend);
		}
	}

	// Sets how physics is received.
	void NetworkSettings::setPhysicsReceiveMethod(const PhysicsReceiveMethod& value)
	{
		if (value != physicsReceiveMethod)
		{
			physicsReceiveMethod = value;
			raisePropertyChanged(prop_PhysicsReceive);
		}
	}
}
