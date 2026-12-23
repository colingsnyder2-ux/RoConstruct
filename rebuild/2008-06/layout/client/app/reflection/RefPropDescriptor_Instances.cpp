// =============================================================================
// RefPropDescriptor_Instances.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/reflection/RefPropDescriptor_Instances.cpp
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
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "util/Object.h"

namespace RBX
{
	namespace Reflection
	{

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::getVariant(const DescribedBase* instance, Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = shared_from(getset->getValue(instance));
			value = sp;
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setVariant(DescribedBase* instance, const Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = value.cast<boost::shared_ptr<DescribedBase> >();
			setRefValue(instance, sp.get());
		}

#define STG3_INST(X, Y) \
	template bool RefPropDescriptor<X, Y>::isWriteOnly() const; \
	template void RefPropDescriptor<X, Y>::getVariant(const DescribedBase*, Value&) const; \
	template void RefPropDescriptor<X, Y>::setVariant(DescribedBase*, const Value&) const;

		STG3_INST(Humanoid, PartInstance)
		STG3_INST(Camera, Instance)
		STG3_INST(Network::Players, Network::Player)
		STG3_INST(Network::Player, ModelInstance)

	}
}
