// =============================================================================
// RefPropDescriptorJointInstanceMethods.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/RefPropDescriptorJointInstanceMethods.cpp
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
#include "v8datamodel/Feature.h"
#include "v8datamodel/Rocket.h"
#include "Network/Player.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/XmlElement.h"
#include "RefPropDescriptorMembers.impl.h"
#include "RefPropDescriptorRefIO.impl.h"
namespace RBX { namespace Reflection {

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			getset->setValue(instance, static_cast<ReturnType*>(target.get()));
		}

#define RBX_REF_COMMON(C, R) \
	template bool RefPropDescriptor<C, R>::isReadOnly() const; \
	template bool RefPropDescriptor<C, R>::equalValues(const DescribedBase*, const DescribedBase*) const; \
	template void RefPropDescriptor<C, R>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const; \
	template void RefPropDescriptor<C, R>::writeValue(const DescribedBase*, XmlElement*) const;

		RBX_REF_COMMON(Camera, Instance)
		RBX_REF_COMMON(Humanoid, PartInstance)
		RBX_REF_COMMON(JointInstance, PartInstance)
		RBX_REF_COMMON(ModelInstance, PartInstance)
		RBX_REF_COMMON(Mouse, PartInstance)
		RBX_REF_COMMON(ObjectValue, Instance)
		RBX_REF_COMMON(Workspace, Camera)

		template DescribedBase* RefPropDescriptor<JointInstance, PartInstance>::getRefValue(const DescribedBase*) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
		template void RefPropDescriptor<ObjectValue, Instance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Workspace, Camera>::setRefValue(DescribedBase*, DescribedBase*) const;

		// Tier-2 startup rows (out/one-build/startup-priority.json): the property tables' vtables (Player/Rocket/VelocityMotor/AutoJoint
		// layout units, `template class` only) reference these virtuals; no unit defines the bodies.
#define RBX_REF_ALL(C, R) 	RBX_REF_COMMON(C, R) 	template void RefPropDescriptor<C, R>::setRefValue(DescribedBase*, DescribedBase*) const;
		RBX_REF_ALL(AutoJoint, PartInstance)
		RBX_REF_ALL(Rocket, PartInstance)
		RBX_REF_ALL(VelocityMotor, Hole)
		RBX_REF_ALL(Network::Player, ModelInstance)
		template bool RefPropDescriptor<Instance, Instance>::isReadOnly() const;
#undef RBX_REF_ALL

#undef RBX_REF_COMMON

}}
