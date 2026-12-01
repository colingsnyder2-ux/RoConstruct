// =============================================================================
// name__SubchatRecovery2008F.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/name__SubchatRecovery2008F.cpp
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

#include "CRenderSettings.h"
#include "reflection/reflection.h"
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "v8xml/XmlElement.h"

// INFERRED: the 2008 client's body looks the enum up through enumDescPtr (+0x20) with Name::lookup(const char*) 00554290
namespace RBX { namespace Reflection {
template<>
void EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	CRenderSettings::AASamples val;
	if (!element->isXsiNil())
	{
		if (element->isValueType<std::string>())
		{
			std::string text;
			if (element->getValue(text))
			{
				if (static_cast<const EnumDesc<CRenderSettings::AASamples>*>(enumDescPtr)->convertToValue(Name::lookup(text.c_str()), val))
				{
					setValue(instance, val);
					return;
				}

				if (text.size() == 0)
				{
					if (setIndexValue(instance, 0))
						return;
				}
			}
		}

		int value;
		if (element->getValue(value))
			setValue(instance, (CRenderSettings::AASamples) value);
	}
}
} }

template class RBX::Reflection::EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>;
