// BROWSER DEVIATION: the recovered 2008 joint list can contain a null or stale
// joint while a death/BreakJoints notification is tearing down an assembly.
// A Wasm call_indirect through an empty virtual slot traps the whole client.
#define NATIVE_WORLD_LAYOUT
#include <set>
#include <cstdint>
#include <cstdio>
#include <emscripten/heap.h>
#include <G3D/Array.h>
#include "v8kernel/IPipelined2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Geometry2008.h"
#include "util/Extents.h"
#include "AppUnit658/Edge.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"

namespace {
bool hasJointTypeSlot(const RBX::Joint* joint)
{
	const uintptr_t address = reinterpret_cast<uintptr_t>(joint);
	const size_t heap = emscripten_get_heap_size();
	if (address < 1024 || address > heap - sizeof(uint32_t)) return false;
	const uintptr_t table = *reinterpret_cast<const uint32_t*>(address);
	// Wasm's Joint::getJointType virtual entry is at vtable byte offset 24.
	if (table < 1024 || table > heap - 28) return false;
	return *reinterpret_cast<const uint32_t*>(table + 24) != 0;
}
}

namespace RBX {
void World::destroyJoints(Primitive* primitive, std::set<Primitive*>* ignoreGroup)
{
	if (!primitive) return;
	for (int i = primitive->getNumJoints() - 1; i >= 0; --i) {
		// A callback can remove more than one joint, shortening the list.
		if (i >= primitive->getNumJoints()) continue;
		Joint* joint = primitive->getJoint(i);
		if (!hasJointTypeSlot(joint)) {
			static unsigned int reported = 0;
			if (reported++ < 10) std::fprintf(stderr, "[physics] skipped invalid joint during BreakJoints\n");
			continue;
		}
		Joint::JointType type = joint->getJointType();
		if (type == Joint::FREE_JOINT || type == Joint::ANCHOR_JOINT) continue;
		Primitive* other = joint->otherPrimitive(primitive);
		if (ignoreGroup && ignoreGroup->find(other) != ignoreGroup->end()) continue;
		inJointNotification = true;
		Notifier<World, AutoDestroy>::raise(AutoDestroy(joint));
		inJointNotification = false;
	}
}
}
