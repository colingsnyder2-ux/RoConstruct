// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 subchat_2 recoveries (inactive, PARKED at 82%: 317 B vs target 322 B; the target keeps element in edi and the
// value sub-object (element+0x10) in ebx with instance in ebp, this build folds the +0x10 into edi. Rejected: header body
// via EnumDesc::singleton() (50%), hoisting `val` to function scope (unchanged).) 00565970: EnumPropDescriptor<CRenderSettings, AASamples>::readValue, the
// generic body from reflection/reflection.h (isXsiNil / string enum lookup / int fallback).
#include "CRenderSettings.h"
#include "reflection/reflection.h"
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "v8xml/XmlElement.h"

// INFERRED: the 2008 client's body looks the enum up through enumDescPtr (+0x20) with Name::lookup(const char*) 00554290
// (the header's generic body goes through EnumDesc<Enum>::singleton() and Name::lookup(std::string)).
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
