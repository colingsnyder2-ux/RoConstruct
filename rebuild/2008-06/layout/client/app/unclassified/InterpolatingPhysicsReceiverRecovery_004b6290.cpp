// =============================================================================
// InterpolatingPhysicsReceiverRecovery_004b6290.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/InterpolatingPhysicsReceiverRecovery_004b6290.cpp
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

#include "Network/PhysicsSenders2008.h"

namespace RBX
{
	namespace Network
	{

	}
}

#include "Network/NetworkSettings.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "util/standardout.h"
#include "util/Math.h"
#include "util/Quaternion.h"
#include <BitStream.h>
#include <stdexcept>

namespace RBX
{
	namespace Network
	{
		void InterpolatingPhysicsReceiver::PartItem::receive(RakNet::BitStream& bitStream, unsigned int timestamp, ModelInstance* character)
		{
			head = (head + 9) % 8;
			if (count < 8)
				count++;

			History& item = history[head];
			item.timestamp = timestamp;

			IPhysicsSender::readPosition(bitStream, item.frame.translation);

			Quaternion q;
			if (!bitStream.ReadNormQuat(q.w, q.x, q.y, q.z))
				throw std::runtime_error("Failed to read Quaternion");
			q.toRotationMatrix(item.frame.rotation);

			unsigned char numMotors;
			bitStream >> numMotors;
			if (numMotors > 50 && NetworkSettings::singleton().printPhysicsErrors)
				StandardOut::singleton()->print(MESSAGE_WARNING, "Physics-in has %d motors", numMotors);

			int n = numMotors;
			item.motorAngles.resize(n, 0.0f);
			for (int i = 0; i < n; i++)
			{
				unsigned char value;
				bitStream >> value;
				float angle = Math::rotationFromByte(value);
				item.motorAngles[i] = angle;
			}

			Instance* parent;
			if (character && part && (character == (parent = part->getParent()) || (parent && parent->isDescendentOf(character))))
			{
				interval = 0.0;
			}
			else if (count >= 2)
			{
				const History& previous = history[(head + 7) % 8];
				// Signed delta: clock normalization can shift timestamps backward by the offset
				// improvement between packets; as unsigned that is a ~4e9 ms "interval" that poisons
				// playback (frozen on the oldest sample) for dozens of subsequent samples.
				int deltaSigned = (int)(item.timestamp - previous.timestamp);
				double delta = deltaSigned < 0 ? 0.0 : (double)deltaSigned;
				if (delta > interval)
					interval = interval * 0.2 + delta * 0.8;
				else
					interval = interval * 0.8 + delta * 0.2;
				// The browser cap (interval > 120 -> 80) is gone: the 2008 code has no cap, and the
				// loose-part regression measures the owner view against the server without it.
			}
		}
	}
}

#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "Network/ClientProxy2008.h" // Server::ClientProxy: the server-side Replicator (receiver exclusion is client-only)
#include "util/Object.h"
#include "v8world/Assembly.h" // Assembly::getAnchored (the 2008 Clump::getAnchored 005e60e0)
#include <GetTime.h>          // RakNet::GetTime for sender-clock normalization below
#include <boost/bind.hpp>

namespace RBX
{
	namespace Network
	{
		void InterpolatingPhysicsReceiver::receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp)
		{
			// Sender RakNet clocks are per-process under Wasm (performance.now origins differ per tab/Node
			// process), so raw sample timestamps skew against step()'s local RakNet time and playback falls
			// permanently behind (oldest-ring-sample lag: remote parts trail by a fixed distance, bombs
			// appear to explode studs from where they were seen to land). Normalize by the sender clock
			// offset: transit delay is >= 0, so senderTs - localRx <= trueOffset for every packet and the
			// running maximum over the first packets converges to the true offset (a single first-packet
			// estimate is biased by that packet's transit delay, future-shifting every sample by the same
			// amount). The estimate freezes after 30 packets: later transit jitter (tab throttling bursts)
			// must not shift timestamps, or the history ring goes non-monotonic and interpolation jumps.
			// All samples through one receiver instance come from the single remote peer.
#ifdef __EMSCRIPTEN__
			if (clockSamples < 30)
			{
				long long candidate = (long long)timeStamp - (long long)RakNet::GetTime();
				if (!clockSynced || candidate > clockOffsetMs)
					clockOffsetMs = candidate;
				clockSynced = true;
				clockSamples++;
			}
			unsigned int normalizedTimeStamp = (unsigned int)((long long)timeStamp - clockOffsetMs);
#else
			unsigned int normalizedTimeStamp = timeStamp;
#endif

			PartItems::nth_index<0>::type& index = items.get<0>();

			Player* player = replicator->findTargetPlayer();
			ModelInstance* character = player ? player->getCharacter() : NULL;
			// The exclusion below is for the CLIENT only (it owns its character's simulation).
			// A server's replicator is a Server::ClientProxy: there the target player is the
			// connecting client, and its character samples are exactly what the server must
			// apply -- otherwise the server copy simulates on its own (it walked on the ground
			// while the client climbed) or freezes when the samples are discarded.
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

				if (part)
				{
					if (!PartInstance::nonNullInWorkspace(part))
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(
							MESSAGE_INFO,
							"Physics-in of part not in workspace %s",
							id.readableString(4).c_str());
						part.reset();
					}
					else if (!part->getPrimitive()->getAssembly())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(
							MESSAGE_INFO,
							"Physics-in of primitive with no assembly %s",
							id.readableString(4).c_str());
						part.reset();
					}
					else if (part->getPrimitive()->getAssembly()->getAnchored())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(
							MESSAGE_INFO,
							"Physics-in of anchored assembly %s",
							id.readableString(4).c_str());
						part.reset();
					}
				}

				// Server-side character resolution: ClientProxy::remotePlayer is only set by the
				// 2008 character request, which this compat client never sends, so findTargetPlayer()
				// is null there. Without a character the samples get interpolated playback (a ~0.5 s
				// delay: the mirror advanced at half speed and sat studs behind at rest) instead of
				// the zero-delay pinning PartItem::receive does for a character's parts. Walk up from
				// the part: the model under Players is its character.
				ModelInstance* partCharacter = character;
				if (part && !partCharacter && !ownCharacter)
				{
					Instance* node = part->getParent();
					while (node)
					{
						Instance* above = node->getParent();
						if (above && dynamic_cast<Players*>(above) && dynamic_cast<ModelInstance*>(node))
						{
							partCharacter = static_cast<ModelInstance*>(node);
							break;
						}
						node = above;
					}
				}

				// On the CLIENT, own/target character parts are read (stream stays in sync) but never
				// inserted or updated: applying the server's copy over the locally simulated character
				// pins it at spawn whenever the server-side copy lags. On the SERVER (ownCharacter
				// false) the same samples drive the mirror of the client's character, so they are applied.
				bool isTargetCharacter = false;
				if (part && character && ownCharacter)
				{
					Instance* parent = part->getParent();
					isTargetCharacter = (character == parent || (parent && parent->isDescendentOf(character)));
				}

				PartItems::nth_index<0>::type::iterator it = index.find(part);
				if (isTargetCharacter)
				{
					// Read the sample into a throwaway item (stream MUST stay in sync or every later
					// part in the packet desyncs -- the packet-24 "Bad string length" join errors).
					// Erase any item inserted before the character existed so step() stops pinning
					// the character part to that stale history.
					PartItem discard(part);
					discard.receive(bitStream, normalizedTimeStamp, partCharacter);
					if (it != index.end())
						index.erase(it);
				}
				else if (it != index.end())
				{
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
	}
}

#include "v8world/MotorJoint.h" // MotorJoint::setCurrentAngle 005e5da0
#include <G3D/g3dmath.h>

namespace RBX
{
	namespace Network
	{
		void InterpolatingPhysicsReceiver::PartItem::interpolate(const History& from, const History& to, float alpha)
		{
			part->setPhysics(from.frame.lerp(to.frame, alpha));
			if (from.motorAngles.size() == to.motorAngles.size())
			{
				Assembly* assembly = part->getPrimitive()->getAssembly();
				if (assembly && assembly->numMotors() == from.motorAngles.size())
				{
					for (unsigned int i = 0; i < from.motorAngles.size(); i++)
						assembly->getMotor(i)->setCurrentAngle(G3D::lerp(from.motorAngles[i], to.motorAngles[i], alpha));
				}
			}
		}

		void InterpolatingPhysicsReceiver::PartItem::setPosition(const History& history)
		{
			part->setPhysics(history.frame);
			Assembly* assembly = part->getPrimitive()->getAssembly();
			if (assembly && assembly->numMotors() == history.motorAngles.size())
			{
				for (unsigned int i = 0; i < history.motorAngles.size(); i++)
					assembly->getMotor(i)->setCurrentAngle(history.motorAngles[i]);
			}
		}

		bool InterpolatingPhysicsReceiver::PartItem::step(unsigned int time)
		{
			if (part->getDragging())
				return false;
			if (!part->getPrimitive()->getAssembly())
				return false;
			if (count == 0)
				return true;
			if (count == 1)
			{
				setPosition(history[head]);
				return true;
			}

			double t = time - interval;
			const History* newer = NULL;
			for (int i = 0; i < count; i++)
			{
				const History& item = history[(head + 8 - i) % 8];
				if (!(item.timestamp > t))
				{
					if (newer)
					{
						int denom = (int)(newer->timestamp - item.timestamp);
						if (denom <= 0)
						{
							setPosition(*newer);
							return true;
						}
						interpolate(item, *newer, (float)(t - item.timestamp) / (float)denom);
						return true;
					}
					newer = &item;
					break;
				}
				newer = &item;
			}
			// Playback time is past the newest sample (sender starved this part): the original code
			// pins the part to that sample, so a fast falling part is drawn up to (sample age x speed)
			// behind where it really is when it lands/explodes. Dead-reckon from the last segment,
			// bounded: at most 300 ms past the newest sample, at most 3 segment lengths, and at most
			// 25 studs of taxi-cab displacement. Resting parts have ~zero segment velocity, so this
			// is a no-op for them; rotation is not extrapolated. Consistency guard (3+ samples):
			// extrapolate only when the last segment still agrees with the previous one (direction
			// dot > 0 and speed not collapsed) -- across a bounce or a landing the velocity reverses
			// or drops sharply, and dead-reckoning there overshoots through the floor ("parts fly up"
			// / bombs exploding away from the visible part).
			if (count >= 2 && !(newer->timestamp > t))
			{
				const History& prev = history[(head + 7) % 8];
				int segMs = (int)(newer->timestamp - prev.timestamp);
				bool consistent = true;
				if (count >= 3 && segMs > 0)
				{
					const History& prev2 = history[(head + 6) % 8];
					int segMs2 = (int)(prev.timestamp - prev2.timestamp);
					if (segMs2 > 0)
					{
						G3D::Vector3 velNew = (newer->frame.translation - prev.frame.translation) * (1000.0f / (float)segMs);
						G3D::Vector3 velPrev = (prev.frame.translation - prev2.frame.translation) * (1000.0f / (float)segMs2);
						float dot = velNew.x * velPrev.x + velNew.y * velPrev.y + velNew.z * velPrev.z;
						float spNew = velNew.magnitude();
						float spPrev = velPrev.magnitude();
						if (dot <= 0.0f || (spPrev > 1.0f && spNew < 0.5f * spPrev))
							consistent = false;
					}
				}
				double extraMs = t - (double)newer->timestamp;
				double capMs = 300.0;
				if (segMs > 0 && 3.0 * segMs < capMs)
					capMs = 3.0 * segMs;
				if (consistent && segMs > 0 && extraMs > 0)
				{
					if (extraMs > capMs)
						extraMs = capMs;
					G3D::Vector3 vel = (newer->frame.translation - prev.frame.translation) * (1000.0f / (float)segMs);
					G3D::Vector3 disp = vel * (float)(extraMs / 1000.0);
					float taxi = fabsf(disp.x) + fabsf(disp.y) + fabsf(disp.z);
					if (taxi > 25.0f)
						disp = disp * (25.0f / taxi);
					History extrapolated = *newer;
					extrapolated.frame.translation = newer->frame.translation + disp;
					setPosition(extrapolated);
					return true;
				}
			}
			setPosition(*newer);
			return true;
		}

		void InterpolatingPhysicsReceiver::step(unsigned int time)
		{
			PartItems::nth_index<0>::type& index = items.get<0>();
			PartItems::nth_index<0>::type::iterator it = index.begin();
			PartItems::nth_index<0>::type::iterator end = index.end();
			while (it != end)
			{
				if (!const_cast<PartItem&>(*it).step(time))
					it = index.erase(it);
				else
					++it;
			}
		}
	}
}
