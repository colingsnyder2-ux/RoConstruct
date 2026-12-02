// =============================================================================
// RoundRobinPhysicsSender__RoundRobinSendPhysicsData.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/RoundRobinPhysicsSender__RoundRobinSendPhysicsData.cpp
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

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/PhysicsReplication.h"
#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/Joints2008.h"
#include "util/Quaternion.h"
#include "util/Math.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>

namespace RBX
{
	namespace Network
	{
		// 004caaf0 (registry placeholder func_004caaf0; thiscall, ret 8; INFERRED name after the donor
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
			bitStream << (unsigned char)motors;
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
}
