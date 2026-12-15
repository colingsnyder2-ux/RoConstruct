// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}/std-noinline-string
// hand-written: 00448800 EnumPropDescriptor<CRenderSettings,GraphicsMode> ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_00448800@?$EnumPropDescriptor@VCRenderSettings@@W4GraphicsMode@1@@Reflection@RBX@@QBEXPAVDescribedBase@23@PBVXmlElement@@AAVIReferenceBinder@3@@Z
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
void EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::sub_00448800(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		if (element->isValueType<std::string>())
		{
			std::string text;
			if (element->getValue(text))
			{
				CRenderSettings::GraphicsMode val;
				if ((*static_cast<const EnumDesc<CRenderSettings::GraphicsMode>*>(enumDescPtr)).convertToValue(text.c_str(), val))
				{
					setValue(instance, val);
					return;
				}

				if (text.size() == 0)
				{
					if (setIndexValue(instance, 0))
					{
						return;
					}
				}
			}
		}

		int value;
		if (element->getValue(value))
		{
			setValue(instance, (CRenderSettings::GraphicsMode) value);
		}
		else
		{
			RBXASSERT(false);
		}
	}
}

}}
