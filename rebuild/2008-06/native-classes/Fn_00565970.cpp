// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// hand-written: 00565970 EnumPropDescriptor<NetworkSettings,PhysicsSendMethod> ODR variant reading enumDescPtr (+0x20)
// roc-sym: ?sub_00565970@?$EnumPropDescriptor@VNetworkSettings@RBX@@W4PhysicsSendMethod@12@@Reflection@RBX@@QBEXPAVDescribedBase@23@PBVXmlElement@@AAVIReferenceBinder@3@@Z
// PARKED: bytes exact but extra COMDAT EnumDesc<PhysicsSendMethod>::convertToValue (original ICF-folded into GraphicsMode copy 5ed300); thr5 fails
#include "reflection/reflection.h"
#include "Network/NetworkSettings.h"
#include "reflection/enumconverter.h"

namespace RBX { namespace Reflection {

template<>
void EnumPropDescriptor<NetworkSettings, NetworkSettings::PhysicsSendMethod>::sub_00565970(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		if (element->isValueType<std::string>())
		{
			std::string text;
			if (element->getValue(text))
			{
				NetworkSettings::PhysicsSendMethod val;
				if ((*static_cast<const EnumDesc<NetworkSettings::PhysicsSendMethod>*>(enumDescPtr)).convertToValue(text.c_str(), val))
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
			setValue(instance, (NetworkSettings::PhysicsSendMethod) value);
		}
		else
		{
			RBXASSERT(false);
		}
	}
}

}}
