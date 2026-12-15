// Browser override of the native physics receiver's packet handler.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#include "Network/PhysicsSenders2008.h"
#include "Network/NetworkSettings.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "humanoid/Humanoid2008.h"
#include "util/standardout.h"
#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "Network/ClientProxy2008.h" // Server::ClientProxy: the server-side Replicator (exclusion is client-only)
#include "util/Object.h"
#include "v8world/Assembly.h"
#include <GetTime.h>
#include <BitStream.h>
#include <boost/bind.hpp>
#include "PhysicsClockBrowser.h"

extern "C" bool rbxBrowserAssemblyAnchored(const void* assembly);

namespace RBX { namespace Network {
	void setMirrorAnchor(PartInstance* part, bool anchored);   // BrowserPhysicsMotorPlayback.cpp
		// BROWSER DEVIATION: keep a small playback buffer for other players. The
		// donor tracks only the packet interval, so normal arrival jitter can run
		// playback past the newest sample and make a walking character stutter.
		static void receiveRemotePlayerSample(InterpolatingPhysicsReceiver::PartItem& item,
			RakNet::BitStream& stream, unsigned int timeStamp)
		{
			item.receive(stream, timeStamp, NULL);
			if (item.count >= 2 && item.interval < 100.0)
				item.interval = 100.0;
		}
		void InterpolatingPhysicsReceiver::receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp)
		{
			// Sender and receiver clocks have different origins. Transit time makes each
			// candidate a lower bound on the offset. Keep improving the estimate throughout
			// the session: freezing it while the connection is slow makes later, faster
			// packets appear to come from the future. Rebase every existing history by the
			// same amount before accepting the new sample, preserving sample order.
			unsigned int normalizedTimeStamp = browserPhysicsTime(timeStamp, RakNet::GetTime(), clockSynced, clockOffsetMs,
				[this](long long shift) {
				PartItems::nth_index<0>::type& histories = items.get<0>();
				for (PartItems::nth_index<0>::type::iterator h = histories.begin(); h != histories.end(); ++h)
				{
					PartItem& item = const_cast<PartItem&>(*h);
					for (int i = 0; i < item.count; ++i)
					{
						History& sample = item.history[(item.head + 8 - i) % 8];
						sample.timestamp = rebaseBrowserPhysicsTime(sample.timestamp, shift);
					}
				}
			});

			PartItems::nth_index<0>::type& index = items.get<0>();

			Player* player = replicator->findTargetPlayer();
			ModelInstance* character = player ? player->getCharacter() : NULL;
			// The exclusion below is for the CLIENT only (it owns its character's simulation). A
			// server's replicator is a Server::ClientProxy: there the character samples are exactly
			// what the server must apply -- otherwise the server copy is simulated on its own (it
			// walked on the ground while the client climbed) or freezes when the samples are dropped.
			bool ownCharacter = dynamic_cast<Server::ClientProxy*>(replicator) == NULL;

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
					StandardOut::singleton()->print(MESSAGE_WARNING, "Physics-in of unidentified %s", id.readableString(4).c_str());
				}

				// BROWSER DEVIATION: the server reports moving character torsos as anchored
				// through this assembly check. Identify the connection's character first so
				// that the filter does not discard its authoritative torso frames.
				ModelInstance* partCharacter = NULL;
				bool foreignCharacter = false;
				bool remoteCharacter = false;
				bool unknownClientCharacter = false;
				bool deadCharacter = false;
				if (part)
				{
					Instance* node = part->getParent();
					while (node)
					{
						ModelInstance* model = dynamic_cast<ModelInstance*>(node);
						Player* owner = model ? Players::getPlayerFromCharacter(model) : NULL;
						if (owner)
						{
							Humanoid* humanoid = model->findModifierOfType<Humanoid>();
							deadCharacter = humanoid && (humanoid->getHealth() <= 0.0f || humanoid->getDead());
							if (ownCharacter)
							{
								// Until LocalPlayer exists, no character can safely be identified
								// as remote. Avoid applying a stale frame to the local character.
								if (!player) unknownClientCharacter = true;
								else remoteCharacter = owner != player || deadCharacter;
							}
							else if (owner == player)
								partCharacter = model;
							else
								foreignCharacter = true;
							break;
						}
						node = node->getParent();
					}
				}

				if (part)
				{
					if (!PartInstance::nonNullInWorkspace(part))
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of part not in workspace %s", id.readableString(4).c_str());
						part.reset();
					}
					else if (!part->getPrimitive()->getAssembly())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of primitive with no assembly %s", id.readableString(4).c_str());
						part.reset();
					}
					// BROWSER DEVIATION: the donor Assembly has a different layout from
					// 2008's Clump. Check the real assembly root's anchor through the
					// browser bridge, including parts welded to anchored structures.
					else if (!partCharacter && !remoteCharacter && rbxBrowserAssemblyAnchored(part->getPrimitive()->getAssembly()))
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of anchored assembly %s", id.readableString(4).c_str());
						part.reset();
					}
				}

				// Local character physics are simulated by the client. Consume the
				// server samples without pinning the character to stale frames.
				bool isTargetCharacter = false;
				if (part && character && ownCharacter && !deadCharacter)
				{
					Instance* parent = part->getParent();
					isTargetCharacter = (character == parent || (parent && parent->isDescendentOf(character)));
				}
				PartItems::nth_index<0>::type::iterator it = index.find(part);
				// BROWSER DEVIATION: only the live owner character is client-authoritative.
				// Client senders can temporarily have no LocalPlayer/Character during
				// respawn and then send loose parts too. Never feed those samples back
				// into the server simulation, where they can fight it and fling players.
				bool rejectClientPhysics = !ownCharacter && (!partCharacter || deadCharacter);
				if (isTargetCharacter || foreignCharacter || unknownClientCharacter || rejectClientPhysics)
				{
					PartItem discard(part);
					discard.receive(bitStream, normalizedTimeStamp, character);
					if (deadCharacter && part) setMirrorAnchor(part.get(), false);
					if (it != index.end()) index.erase(it);
				}
				else if (part && partCharacter && !ownCharacter)
				{
					// The server's mirror of a player's character: apply every sample immediately,
					// never queue it for interpolated playback. Queued history replays a backlog at
					// real-time pace after a server stall, which leaves the mirror permanently
					// behind (the stalled-server regression: a 1.5 s stall kept a ~21-39 stud gap).
					// BROWSER DEVIATION (sync lane 12-13): keep the item in the receiver, as 2008 does for a
					// character (PartItem::receive gives it interval 0): step() then holds the mirror on the
					// newest client sample every server tick and gives it the sampled velocity
					// (BrowserPhysicsMotorPlayback.cpp). Applied once and dropped, the mirror was simulated
					// by the server between samples with its own velocity and Humanoid walk forces: it
					// ran ahead and snapped back (sawtooth jitter seen by every other player), walked into
					// walls the client stopped at and was ejected at ~250 studs/s on the next sample.
					// Interval 0 always plays the newest sample, so a stall backlog is never replayed.
					if (it != index.end())
						index.modify(it, boost::bind(&PartItem::receive, _1, boost::ref(bitStream), normalizedTimeStamp, partCharacter));
					else
					{
						PartItem item(part);
						item.receive(bitStream, normalizedTimeStamp, partCharacter);
						index.insert(item);
						it = index.find(part);
					}
					if (it != index.end())
						part->setPhysics(it->history[it->head].frame);
				}
				else if (it != index.end())
				{
					// BROWSER DEVIATION: update the existing history; inserting another
					// item with the same part key is rejected by the unique index and
					// silently leaves the mirror frozen on its first sample.
					if (remoteCharacter)
						index.modify(it, boost::bind(&receiveRemotePlayerSample, _1, boost::ref(bitStream), normalizedTimeStamp));
					else
						index.modify(it, boost::bind(&PartItem::receive, _1, boost::ref(bitStream), normalizedTimeStamp, partCharacter));
				}
				else
				{
					PartItem item(part);
					item.receive(bitStream, normalizedTimeStamp, partCharacter);
					if (part)
						index.insert(item);
				}
			}
		}
} }
