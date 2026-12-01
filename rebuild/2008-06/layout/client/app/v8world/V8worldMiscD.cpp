#undef _RELEASEASSERT
// 2008-06 IWorldStage::onEdgeAdded / onEdgeRemoving (inactive): the out-of-line bodies of the donor v8world/IWorldStage.h
// declarations (donor v8world/IWorldStage.cpp shape; RBXASSERTs compiled out). ClumpStage::onEdgeAdded 0064cec0 and
// onEdgeRemoving 0064cf10 call them non-virtually (0064cecc / 0064cf46). Verified by tests/record_native_app_unit668.py.
// IWorldStage::getMetric 0064a3d0 is built by native-classes/IWorldStage2008.cpp (kernel-stages owner), not here.
#include "v8world/IWorldStage.h"
#include "v8world/Edge.h"

namespace RBX
{
	// 00669cf0
	void IWorldStage::onEdgeAdded(Edge* e)
	{
		e->putInPipeline(this);
		getDownstreamWS()->onEdgeAdded(e);
	}

	// 00669d10
	void IWorldStage::onEdgeRemoving(Edge* e)
	{
		getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromStage(this);
	}
}

// 2008-06 native RBX::JointStage primitive events (inactive).
#undef _RELEASEASSERT
#include "v8world/JointStage2008.h"
#include "v8world/ClumpStage.h"
#include "v8world/Primitive.h"
#include "v8world/Joint.h"
#include <vector>

namespace RBX
{
	// 006685b0: IPipelined::putInStage 00645830, ClumpStage::onPrimitiveAdded 0064cae0, jointMap (+0x30)
	// lower_bound / upper_bound inline, vector<Joint*>::push_back 004213a0, incompleteJoints (+0x10) erase by key
	// (equal_range 004ad8b0 + erase range 0064ad30), removeFromMap 00668280, downstream slot 4 onEdgeAdded.
	// PARKED (3 hypotheses): 667 vs 671 bytes. Remaining diff: the target keeps `this` in edi (candidate ebx) and in the
	// first downstreamOfStage test calls this->getStageType() before p0's stage (spilling it to [esp + 0xc]), while the
	// second test calls p1's stage first, the order of the edgeHasPrimitivesDownstream 00667f70 body. Most likely the
	// original called edgeHasPrimitivesDownstream(it->second) and it was inlined in the original single unit; that
	// member is defined out of line in JointStage2008.cpp and cannot be repeated here.
	// Batch 25 rejected: this body moved into JointStage2008.cpp (static_cast, condition through
	// edgeHasPrimitivesDownstream(it->second)): 703 B, the multimap lower_bound / upper_bound stay out of line there
	// (the target expands them, 006685ff..) and the frame grows by 0x10. The same one-expansion stage-type evaluation-order
	// flip keeps SleepStage::changeAssemblyState 0064ae90 from matching (see SleepStage2008.cpp).
	void JointStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		rbx_static_cast<ClumpStage*>(getDownstream())->onPrimitiveAdded(p);

		std::vector<Joint*> moveJoints;

		typedef std::multimap<Primitive*, Joint*>::iterator Iterator;
		// Batch 36 rejected (target computes both bounds once before the loop, 006685ff..0066866c, `cmp [esp + 0x1c], ebx`
		// per pass): jointMap.equal_range(p) (619 B, equal_range called out of line) and lower_bound / upper_bound into
		// two locals before the loop (659 B, upper_bound inline but lower_bound 00667fd0 still called out of line).
		// Batch 37: the tree lower_bound is now called through Base:: (the noinline JointMap::lower_bound wrapper had kept it
		// out of line), so both bounds expand inline and the body builds to 667 B against 671. Remaining diff: `this` in ebx
		// (target edi) and the first downstreamOfStage test still evaluated p0's stage first (target this first with the
		// [esp + 0xc] spill, 006686c2..006686df), hence the 4-byte frame-slot shift. Batch 37 rejected: the body moved into
		// JointStage2008.cpp with an inline edgeHasPrimitivesDownstream(it->second) condition (735 B, frame 0x50, EH state
		// push order differs), and a file-local inline copy of the edgeHasPrimitivesDownstream body here (unchanged, 667 B).
		// Batch 38: the signed-enum / cast-free compare form was byte-neutral in SleepStage2008.cpp; this unit uses the
		// donor tools/rbxgs v8world/IPipelined.h compares (read-only), so it was not re-tried here.
		// The tree's lower_bound is expanded inline here (006685ff..00668637), so the call bypasses the noinline
		// JointMap::lower_bound wrapper of JointStage2008.h (that wrapper is removeFromMap's call 006682a1).
		for (Iterator it = jointMap.JointMap::Base::lower_bound(p); it != jointMap.upper_bound(p); ++it)
		{
			// The iterator is checked and dereferenced twice (00668694 and 0066870c): once for the test (the
			// edgeHasPrimitivesDownstream 00667f70 condition, inline here) and again for push_back(it->second).
			Joint* j = it->second;
			Primitive* p0 = j->getPrimitive(0);
			Primitive* p1 = j->getPrimitive(1);
			if (p0->inPipeline() && p1->inPipeline() && p0->downstreamOfStage(this) && p1->downstreamOfStage(this))
				moveJoints.push_back(it->second);
		}

		for (size_t i = 0; i < moveJoints.size(); ++i)
		{
			Joint* j = moveJoints[i];
			incompleteJoints.erase(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));
			getDownstreamWS()->onEdgeAdded(j);
		}
	}

	void JointStage::onPrimitiveRemoving(Primitive* p)
	{
		std::vector<Joint*> moveJoints;

		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getJointType() != Joint::ANCHOR_JOINT && j->getJointType() != Joint::FREE_JOINT && j->downstreamOfStage(this))
				moveJoints.push_back(j);
		}

		for (size_t i = 0; i < moveJoints.size(); ++i)
		{
			Joint* j = moveJoints[i];
			getDownstreamWS()->onEdgeRemoving(j);
			insertToListAndMap(j);
		}

		rbx_static_cast<ClumpStage*>(getDownstream())->onPrimitiveRemoving(p);
		p->removeFromStage(this);
	}
}

// 2008-06 v8world/Primitive.cpp rows of the application range 005e4000..005e8000 (inactive native unit) declared by the
// committed part-embedded Primitive declaration (native-headers/part-embedded/v8world/Primitive.h, read-only, put first
// on the include path as for the app-unit5ec / app-unit5f0 surface rows) and the engine-world v8world/World.h
// (read-only). /fp:fast. The bodies follow the bytes (2008 setCanCollide / setCanSleep have no drag test and
// setCanSleep no world notification). Verified by tests/record_native_app_unit5e4.py.
#undef _RELEASEASSERT
#include "v8world/World.h"
#include "v8kernel/Body.h"
#include "util/NormalId.h"

namespace RBX
{
	// 005e7450: Guid::assign(Data) 005a8200 on guid +0x8 (Data passed by value), then guidSetExternally +0x10.
	void Primitive::setGuid(const Guid& value)
	{
		guid.copyDataFrom(value);
		guidSetExternally = true;
	}

	// 005e7550: clump +0x5c.
	void Primitive::setClump(Clump* set)
	{
		if (set != clump)
			clump = set;
	}

	// 005e75b0: canCollide +0xac; world +0x58 -> World 005e9460 (tail jump).
	void Primitive::setCanCollide(bool value)
	{
		if (value != canCollide)
		{
			canCollide = value;
			if (world)
				world->onPrimitiveCanCollideChanged(this);
		}
	}

	// 005e75e0: +0xab, no notification.
	void Primitive::setCanSleep(bool _canSleep)
	{
		if (_canSleep != canSleep)
			canSleep = _canSleep;
	}

	// 005e7600: friction +0xb0; World::onPrimitiveContactParametersChanged 005e9190 (tail jump).
	void Primitive::setFriction(float _friction)
	{
		if (_friction != friction)
		{
			friction = _friction;
			if (world)
				world->onPrimitiveContactParametersChanged(this);
		}
	}

	// 005e7640: elasticity +0xb4; World::onPrimitiveContactParametersChanged 005e9190 (tail jump).
	void Primitive::setElasticity(float _elasticity)
	{
		if (_elasticity != elasticity)
		{
			elasticity = _elasticity;
			if (world)
				world->onPrimitiveContactParametersChanged(this);
		}
	}

	// 005e7680: normalIdToMatrix3 005ec800, normalIdToVector3 005ec570, gridSize at geometry (+0x9c) +0x4.
	G3D::CoordinateFrame Primitive::getFaceCoordInObject(NormalId objectFace)
	{
		return G3D::CoordinateFrame(normalIdToMatrix3(objectFace), normalIdToVector3(objectFace) * geometry->getGridSize());
	}

	// 005e76f0: Face::fromExtentsSide of the local extents (+-gridSize / 2).
	Face Primitive::getFaceInObject(NormalId objectFace)
	{
		return Face::fromExtentsSide(getExtentsLocal(), objectFace);
	}

	// 005e7760: body +0xa0, Body::setVelocity 00614040 (tail jump).
	void Primitive::setVelocity(const Velocity& vel)
	{
		body->setVelocity(vel);
	}
}

// 2008-06 native RBX::World rows of the World.cpp unit 005e9150..005eaeef (inactive), application range
// 005e8000..005f4000. Built against Colin's native-headers/engine-world/v8world/World.h and ContactManager.h (read-only;
// the recorder puts native-headers/engine-world first, as record_native_geometry_service.py does) and the native
// v8world/JointStage2008.h. Layout evidence used by these bodies (World() 005ea920): four Notifier bases at +0x0 /
// +0x20 / +0x40 / +0x60 (vtables 0083f8d8 / 0083f8c8 / 0083f8b8 / 0083f8a8), contactManager +0x84 (new 0x14,
// ContactManager(World*) 0060d260), first stage +0x88 (new 0x10, CleanStage(NULL, this) 0064a310), touch +0x8c,
// touchOther +0x98, inJointNotification +0xa5, primitives +0xac (size +0xb0). Members past +0xb8 (numJoints +0xe4,
// numContacts +0xe8, numLinkCalls +0xec) are off by 0xc in the header (see the recorder's PROPOSALS) and are not used.
// Verified by tests/record_native_app_unit5e8_2008.py.
#undef _RELEASEASSERT
#include "v8world/ContactManager.h"
#include "v8world/Contact.h"
#include "v8world/CleanStage2008.h"

namespace RBX
{
	Kernel& World::getKernel()
	{
		return *jointStage->getKernel();
	}

	int World::getMetric(IWorldStage::MetricType metricType) const
	{
		return jointStage->getMetric(metricType);
	}

	void World::onPrimitiveContactParametersChanged(Primitive* p)
	{
		for (Contact* curContact = p->getFirstContact(); curContact != NULL; curContact = p->getNextContact(curContact))
		{
			curContact->onPrimitiveContactParametersChanged();
		}
	}

	void World::onPrimitiveExtentsChanged(Primitive* p)
	{
		contactManager->onPrimitiveExtentsChanged(p);
	}

	void World::onPrimitiveGeometryTypeChanged(Primitive* p)
	{
		contactManager->onPrimitiveGeometryTypeChanged(p);
	}

	void World::onPrimitiveTouched(Primitive* touchP, Primitive* touchOtherP)
	{
		touch.append(touchP);
		touchOther.append(touchOtherP);
	}
}

// 2008 SpatialHash layout (nodesOut +0x78, maxBucket +0x7c): 005e9170 / 005e9180; the donor SpatialHash.h is the 2009 one.
#include "v8world/SpatialHash2008.h"
#include "v8world/Assembly.h"

namespace RBX
{
	// 005e9170: mov eax, [ecx+0x84] (contactManager); mov ecx, [eax] (spatialHash); mov eax, [ecx+0x78]; ret.
	// Identity: the slot after getMetric 005e9160 and before onPrimitiveContactParametersChanged 005e9190 in donor
	// World.cpp order; registry placeholder func_005e9170.
	int World::getNumHashNodes() const
	{
		return contactManager->getSpatialHash().getNodesOut();
	}

	// 005e9180: same shape, [spatialHash+0x7c] (registry placeholder func_005e9180).
	int World::getMaxBucketSize() const
	{
		return contactManager->getSpatialHash().getMaxBucket();
	}

	// 005e91d0 World::onAssemblyExtentsChanged: built in native-classes/RBXWorldRecovery_005e9170.cpp (batch 28) against
	// the 2008 Assembly of v8world/AssemblyLayout.h (assemblyPrimBegin 005e5fa0 / assemblyPrimEnd 005e5fc0), which this
	// unit's donor engine-world headers cannot reach.

	void World::createJoints(Primitive *p)
	{
		createJoints(p, NULL);
	}

	void World::destroyJoints(Primitive *p)
	{
		destroyJoints(p, NULL);
	}

	void World::createJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			createJoints(primitives[i], &ignore);
	}

	void World::destroyJointsToWorld(const G3D::Array<Primitive*>& primitives)
	{
		std::set<Primitive*> ignore;
		for (int i = 0; i < primitives.size(); i++)
			ignore.insert(primitives[i]);

		for (int i = 0; i < primitives.size(); i++)
			destroyJoints(primitives[i], &ignore);
	}

	void World::joinAll()
	{
		for (int i = 0; i < primitives.size(); i++)
			createJoints(primitives[i]);
	}

	template void Notifier<World, AutoJoin>::raise(AutoJoin) const;
	template void Notifier<World, AutoDestroy>::raise(AutoDestroy) const;
	template void Notifier<World, AssemblyPhysicsOn>::raise(AssemblyPhysicsOn) const;
	template void Notifier<World, AssemblyPhysicsOff>::raise(AssemblyPhysicsOff) const;
}

// World +0x88 is a CleanStage under the kernel-stages opt-in (first native-flags include; 2008 StageType numbering).
#include "v8world/SimJobStage2008.h"
#include "v8world/SleepStage.h"

namespace RBX
{
	// 005e9240: mov ecx, [ecx+0x88]; jmp CleanStage::onJointPrimitiveNulling 0064a420
	void World::onJointPrimitiveNulling(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveNulling(j, p);
	}

	// 005e9250: tail call of CleanStage::onJointPrimitiveSet 0064a460
	void World::onJointPrimitiveSet(Joint* j, Primitive* p)
	{
		jointStage->onJointPrimitiveSet(j, p);
	}

	// 005e9260 (donor World::insertContact): the first stage (+0x88) gets the contact as a new edge (slot 4,
	// vtable +0x10), then numContacts (+0xe8) is incremented. Callers ContactManager::onNewPair 0060d8c8 / getHit.
	void World::insertContact(Contact* c)
	{
		jointStage->onEdgeAdded(c);
		numContacts++;
	}

	// 005e9280 (donor World::destroyContact): onEdgeRemoving (slot 5, vtable +0x14), the virtual deleting destructor
	// of the contact, then --numContacts. Caller ContactManager::onPrimitiveGeometryTypeChanged 0060d995.
	void World::destroyContact(Contact* c)
	{
		jointStage->onEdgeRemoving(c);
		delete c;
		numContacts--;
	}

	// 005e93b0: IStage::findStage walk (getStageType slot 1) for SIMJOB_STAGE 6
	SimJobStage& World::getSimJobStage()
	{
		return *rbx_static_cast<SimJobStage*>(jointStage->findStage(IStage::SIMJOB_STAGE));
	}

	// 005e93e0: IStage::findStage walk for SLEEP_STAGE 5
	SleepStage* World::getSleepStage()
	{
		return rbx_static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE));
	}

	// 005e9460: findStage(CLUMP_STAGE 2) walk, then ClumpStage 0064cda0 (donor World.cpp order: onPrimitiveCanSleepChanged)
	void World::onPrimitiveCanSleepChanged(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveCanSleepChanged(p);
	}

	// 005e94a0: findStage(CLUMP_STAGE 2) walk, then ClumpStage::onPrimitiveAddedAnchor 0064cc40
	void World::onPrimitiveAddedAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveAddedAnchor(p);
	}

	// 005e94e0: findStage(CLUMP_STAGE 2) walk, then ClumpStage 0064ccf0 (anchor removal)
	void World::onPrimitiveRemovingAnchor(Primitive* p)
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->onPrimitiveRemovingAnchor(p);
	}

	// 005e9520: findStage(CLUMP_STAGE 2) walk, then tail call of ClumpStage 0064cad0 (no argument: process)
	void World::update()
	{
		rbx_static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE))->process();
	}

	// 005e9dd0 (registry placeholder func_005e9dd0; `ret 4`, only caller World::insertJoint 005ea320 at 005ea34e, after
	// Primitive::getJoint(p0, p1) 005e7ce0 found an existing joint): the private World::destroyJoint(Joint*) that the
	// engine-world World.h declares (no body elsewhere). Sets inJointNotification (+0xa5), raises AutoDestroy through
	// the +0x20 Notifier base (005e99d0), clears the flag: the donor insertJoint inline block, out of line in 2008.
	void World::destroyJoint(Joint* j)
	{
		inJointNotification = true;
		Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
		inJointNotification = false;
	}
}
