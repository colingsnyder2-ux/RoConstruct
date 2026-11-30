// =============================================================================
// interpolatingphysicsreceiver__InterpolatingPhysicsReceiverRecovery_004b6290.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/interpolatingphysicsreceiver__InterpolatingPhysicsReceiverRecovery_004b6290.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/PhysicsSenders2008.h"

namespace RBX
{
	namespace Network
	{
		InterpolatingPhysicsReceiver::InterpolatingPhysicsReceiver(Replicator* replicator)
			: replicator(replicator)
		{
		}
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
				double delta = (unsigned int)(item.timestamp - previous.timestamp);
				if (delta > interval)
					interval = interval * 0.2 + delta * 0.8;
				else
					interval = interval * 0.8 + delta * 0.2;
			}
		}
	}
}

#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "util/Object.h"
#include "v8world/Assembly.h" // Assembly::getAnchored (the 2008 Clump::getAnchored 005e60e0)
#include <boost/bind.hpp>

namespace RBX
{
	namespace Network
	{
		void InterpolatingPhysicsReceiver::receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp)
		{
			PartItems::nth_index<0>::type& index = items.get<0>();

			Player* player = replicator->findTargetPlayer();
			ModelInstance* character = player ? player->getCharacter() : NULL;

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

				PartItems::nth_index<0>::type::iterator it = index.find(part);
				if (it != index.end())
				{
					index.modify(it, boost::bind(&PartItem::receive, _1, boost::ref(bitStream), timeStamp, character));
				}
				else
				{
					PartItem item(part);
					item.receive(bitStream, timeStamp, character);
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
						interpolate(item, *newer, (float)(t - item.timestamp) / (unsigned int)(newer->timestamp - item.timestamp));
						return true;
					}
					newer = &item;
					break;
				}
				newer = &item;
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
