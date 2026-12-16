// =============================================================================
// RefPropertyDescriptorVirtuals.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/RefPropertyDescriptorVirtuals.cpp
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

#include "reflection/property.h"
#include "reflection/type.h"
#include "reflection/reflection.h"
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>
namespace { void probe0048q2(boost::shared_ptr<RBX::Instance> v) { boost::any a; a = v; } }

namespace RBX
{
	namespace Reflection
	{

		bool RefPropertyDescriptor::isWriteOnly() const
		{
			// STOPGAP: 2008 body forwards through the typed descriptor's GetSet interface.
			// INFERRED: derived RefPropDescriptor stores getset at +0x1c; target body loads it there.
			typedef TypedPropertyDescriptor<DescribedBase*>::GetSet GetSet;
			const GetSet* getset = *reinterpret_cast<const GetSet* const*>(reinterpret_cast<const char*>(this) + 0x1c);
			return getset->isWriteOnly();
		}

		void RefPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const
		{
			value = getRefValue(instance);
		}

		void RefPropertyDescriptor::setVariant(RBX::Reflection::DescribedBase* instance, const RBX::Reflection::Value& value) const
		{
			boost::shared_ptr<RBX::Reflection::DescribedBase> ref = value.get<boost::shared_ptr<RBX::Reflection::DescribedBase> >();
			setRefValue(instance, ref.get());
		}

		std::string RefPropertyDescriptor::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		bool RefPropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& value) const
		{
			hasStringValue();
			return false;
		}

	}
}
