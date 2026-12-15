// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// NOT BYTE-EXACT 224 B vs 191 B (ms1): target releases `instance` once after both paths (find-hit copy / factory create into the return slot); if/else, ternary (263), named result (275), const-ref spellings all keep two release blocks.
// 00572e40: ServiceProvider::createChild (vtable slot 13): the existing service of that class name, otherwise a new
// instance from the Instance factory. Uses the committed v8tree/Service.h declarations (createChild already declared).
#include "v8tree/Service.h"

namespace RBX
{
	boost::shared_ptr<Instance> ServiceProvider::createChild(const Name& className)
	{
		boost::shared_ptr<Instance> instance = findServiceByClassName(className);
		if (instance)
			return instance;

		return AbstractFactoryProduct<Instance>::create(className);
	}
}
