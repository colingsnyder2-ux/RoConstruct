// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			static BoundProp<bool, 1> prop_Browsable(
			    "Browsable", "Reflection", &Item::unknown_130, PropertyDescriptor::STANDARD); // 0096d2ac
			static BoundProp<bool, 1> prop_Deprecated(
			    "Deprecated", "Reflection", &Item::unknown_131, PropertyDescriptor::STANDARD); // 0096d2c8
			static BoundProp<bool, 1> prop_Preliminary(
			    "Preliminary", "Reflection", &Item::unknown_132, PropertyDescriptor::STANDARD); // 0096d2e4
			static BoundProp<std::string, 1> prop_summary(
			    "summary", "Reflection", &Item::unknown_134, PropertyDescriptor::STANDARD); // 0096d300
			static BoundProp<int, 1> prop_ExplorerOrder(
			    "ExplorerOrder", "Reflection", &Class::unknown_150, PropertyDescriptor::STANDARD); // 0096d31c
			static BoundProp<int, 1> prop_ExplorerImageIndex(
			    "ExplorerImageIndex", "Reflection", &Class::unknown_154, PropertyDescriptor::STANDARD); // 0096d338

			void initMetadataStatics()
			{
				(void)&prop_Browsable;
				(void)&prop_Deprecated;
				(void)&prop_Preliminary;
				(void)&prop_summary;
				(void)&prop_ExplorerOrder;
				(void)&prop_ExplorerImageIndex;
			}
		}
	}
}
