// 2008-06 native RBX::PVInstance::readProperty (006089a0) as its own unit: the linked PVInstance layout obj omits it.
// Same body as ContactUnit2008PVInstance.cpp (exact 100.00 vs 006089a0); instance readProperties is declared in native Instance.h (INFERRED 00557920).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
#include "v8datamodel/PVInstance.h"
#include "v8xml/XmlElement.h"

namespace RBX
{
	// 006089a0: "Feature" (00830598) element whose name attribute is "Part" (008329ec) or "Item" (00830584).
	void PVInstance::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		if (propertyElement->getTag() == "Feature")
		{
			const Name* name = NULL;
			propertyElement->findAttributeValue(name_name, name);

			if (*name == "Part")
			{
				readProperties(propertyElement, binder);
				return;
			}
			if (*name == "Item")
			{
				readProperties(propertyElement, binder);
				return;
			}
		}

		Instance::readProperty(propertyElement, binder);
	}
}
