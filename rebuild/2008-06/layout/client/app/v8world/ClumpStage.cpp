// =============================================================================
// ClumpStage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ClumpStage.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8world/ClumpStage2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (getCanSleep inline, onPrimitiveCanSleepChanged 005e6530)
#include "v8world/AssemblyLayout.h"
#include "v8world/SleepStage2008.h"

namespace RBX
{

	Joint* getJoint(Primitive* p, Joint::JointType jointType);

	void ClumpStage::onPrimitiveRemoving(Primitive* p)
	{
		Joint* j = p->getFirstJoint();
		static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveRemoving(p);
		j->removeFromPipeline(this);
		delete j;
		p->removeFromStage(this);
	}

	void ClumpStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
		static_cast<TreeStage*>(getDownstream())->onPrimitiveAdded(p);

		Joint* joint;

		if (p->getAnchor())
			joint = new AnchorJoint(p);
		else
			joint = new FreeJoint(p);

		joint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(joint);
	}

	void ClumpStage::stepUi(int uiStepId)
	{
		for (std::set<Edge*>::iterator it = set10.begin(); it != set10.end(); ++it)
			static_cast<Joint*>(*it)->stepUi(uiStepId);
	}

	void ClumpStage::onPrimitiveAddedAnchor(Primitive* p)
	{
		Joint* freeJoint = getJoint(p, Joint::FREE_JOINT);
		Joint* anchorJoint = new AnchorJoint(p);
		anchorJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(anchorJoint);   // plain cast: no rbx_static_cast check in 2008
		onEdgeRemoving(freeJoint);
	}

	void ClumpStage::onPrimitiveRemovedAnchor(Primitive* p)
	{
		Joint* anchorJoint = getJoint(p, Joint::ANCHOR_JOINT);
		Joint* freeJoint = new FreeJoint(p);
		freeJoint->putInStage(this);
		static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(freeJoint);
		onEdgeRemoving(anchorJoint);
	}

	ClumpStage::ClumpStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new TreeStage(this, world), world)
	{
	}

	ClumpStage::~ClumpStage()
	{
	}

	void ClumpStage::process()
	{
		static_cast<TreeStage*>(getDownstream())->process();
	}

	void ClumpStage::onPrimitiveCanSleepChanged(Primitive* p)
	{
		static_cast<TreeStage*>(getDownstream())->process();

		Assembly* assembly = p->getAssemblyNoCheck();
		bool before = assembly->getCanSleep();
		assembly->onPrimitiveCanSleepChanged(p);

		if (before != assembly->getCanSleep())
			static_cast<SleepStage*>(findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, false);
	}
}
