// Browser override of the native physics receiver's packet handler.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#include "Network/PhysicsSenders2008.h"
#include "Network/NetworkSettings.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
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
#include <map>
#include "PhysicsClockBrowser.h"

namespace RBX { namespace Network {
		struct DebugReceive { unsigned int last; int torso, matched, foreign, anchored, applied, ineffective, remote, queued; float x,z; DebugReceive():last(0),torso(0),matched(0),foreign(0),anchored(0),applied(0),ineffective(0),remote(0),queued(0),x(0),z(0) {} };
		static std::map<const void*,DebugReceive> debugReceives;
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
			bool debug = NetworkSettings::singleton().printPhysicsErrors;
			DebugReceive& diag=debugReceives[replicator];
			unsigned int debugNow=RakNet::GetTime();
			if(debug && debugNow-diag.last>=1000) {
				StandardOut::singleton()->print(MESSAGE_WARNING,"[PD] recv %s peer=%s torso=%d matched=%d foreign=%d remote=%d anchored=%d applied=%d ineffective=%d queued=%d x=%.1f z=%.1f",player ? player->getName().c_str() : "nil",ownCharacter ? "client" : "server",diag.torso,diag.matched,diag.foreign,diag.remote,diag.anchored,diag.applied,diag.ineffective,diag.queued,diag.x,diag.z);
				diag.last=debugNow; diag.torso=diag.matched=diag.foreign=diag.anchored=diag.applied=diag.ineffective=diag.remote=diag.queued=0;
			}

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

				bool debugTorso=debug && part && part->getName()=="Torso";
				if(debugTorso) ++diag.torso;
				if(debugTorso && ownCharacter) {
					for(Instance* n=part->getParent();n;n=n->getParent()) {
						ModelInstance* m=dynamic_cast<ModelInstance*>(n); Player* o=m ? Players::getPlayerFromCharacter(m) : NULL;
						if(o) { if(o!=player) ++diag.remote; break; }
					}
				}
				// BROWSER DEVIATION: the server reports moving character torsos as anchored
				// through this assembly check. Identify the connection's character first so
				// that the filter does not discard its authoritative torso frames.
				ModelInstance* partCharacter = NULL;
				bool foreignCharacter = false;
				bool remoteCharacter = false;
				bool unknownClientCharacter = false;
				if (part)
				{
					Instance* node = part->getParent();
					while (node)
					{
						ModelInstance* model = dynamic_cast<ModelInstance*>(node);
						Player* owner = model ? Players::getPlayerFromCharacter(model) : NULL;
						if (owner)
						{
							if (ownCharacter) { if (!player) unknownClientCharacter = true; else remoteCharacter = owner != player; }
							else if (owner == player) partCharacter = model;
							else foreignCharacter = true;
							break;
						}
						node = node->getParent();
					}
				}
				if(debugTorso && partCharacter) ++diag.matched;
				if(debugTorso && foreignCharacter) ++diag.foreign;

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
					else if (!partCharacter && !remoteCharacter && part->getPrimitive()->getAssembly()->getAnchored())
					{
						if(debugTorso) ++diag.anchored;
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of anchored assembly %s", id.readableString(4).c_str());
						part.reset();
					}
				}

				// Local character physics are simulated by the client. Consume the
				// server samples without pinning the character to stale frames.
				bool isTargetCharacter = false;
				if (part && character && ownCharacter)
				{
					Instance* parent = part->getParent();
					isTargetCharacter = (character == parent || (parent && parent->isDescendentOf(character)));
				}
				PartItems::nth_index<0>::type::iterator it = index.find(part);
				if (isTargetCharacter || foreignCharacter || unknownClientCharacter)
				{
					PartItem discard(part);
					discard.receive(bitStream, normalizedTimeStamp, character);
					if (it != index.end()) index.erase(it);
				}
				else if (part && partCharacter && !ownCharacter)
				{
					// The server's mirror of a player's character: apply every sample immediately,
					// never queue it for interpolated playback. Queued history replays a backlog at
					// real-time pace after a server stall, which leaves the mirror permanently
					// behind (the stalled-server regression: a 1.5 s stall kept a ~21-39 stud gap).
					PartItem item(part);
					item.receive(bitStream, normalizedTimeStamp, partCharacter);
					if(debugTorso) { ++diag.applied; diag.x=item.history[item.head].frame.translation.x; diag.z=item.history[item.head].frame.translation.z; }
					part->setPhysics(item.history[item.head].frame);   // frame only: motor angles are the client's simulation
					if(debugTorso && (part->getCoordinateFrame().translation-item.history[item.head].frame.translation).magnitude()>0.2f) ++diag.ineffective;
					if (it != index.end())
						index.erase(it);
				}
				else if (it != index.end())
				{
					if(debugTorso && ownCharacter) ++diag.queued;
					// BROWSER DEVIATION: update the existing history; inserting another
					// item with the same part key is rejected by the unique index and
					// silently leaves the mirror frozen on its first sample.
					index.modify(it, boost::bind(&PartItem::receive, _1, boost::ref(bitStream), normalizedTimeStamp, partCharacter));
				}
				else
				{
					if(debugTorso && ownCharacter && part) ++diag.queued;
					PartItem item(part);
					item.receive(bitStream, normalizedTimeStamp, partCharacter);
					if (part)
						index.insert(item);
				}
			}
		}
} }
