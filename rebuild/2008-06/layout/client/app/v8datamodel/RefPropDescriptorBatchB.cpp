// =============================================================================
// RefPropDescriptorBatchB.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/RefPropDescriptorBatchB.cpp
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

#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "util/Handle.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Value.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* object) const
		{
			return getset->getValue(object);
		}

		template<typename Class, typename ReturnType>
		DescribedBase* RefPropDescriptor<Class, ReturnType>::getRefValue(const DescribedBase* object) const
		{
			return getValue(object);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			// INFERRED: static_cast (no pointer adjustment, no RTTI): every instance is identical-code folded with the
			getset->setValue(instance, static_cast<ReturnType*>(target.get()));
		}

#define INSTANTIATE(C, R) \
		template DescribedBase* RefPropDescriptor<C, R>::getRefValue(const DescribedBase*) const; \
		template void RefPropDescriptor<C, R>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
		INSTANTIATE(AutoJoint, PartInstance)
		INSTANTIATE(Camera, Instance)
		INSTANTIATE(Humanoid, PartInstance)
		INSTANTIATE(ModelInstance, PartInstance)
		INSTANTIATE(Mouse, PartInstance)
		INSTANTIATE(ObjectValue, Instance)
		INSTANTIATE(Network::Player, ModelInstance)
		INSTANTIATE(Network::Players, Network::Player)
		INSTANTIATE(Rocket, PartInstance)
		INSTANTIATE(VelocityMotor, Hole)
		INSTANTIATE(Workspace, Camera)
#undef INSTANTIATE
	}
}
