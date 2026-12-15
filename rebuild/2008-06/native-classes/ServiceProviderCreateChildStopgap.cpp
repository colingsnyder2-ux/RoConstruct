// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_service
// 2008-06 native RBX::ServiceProvider::ServiceProvider::createChild 00572e40 (STOPGAP, not exact, never census-exact). Bodies moved out of the NATIVE_APPUNIT570_PENDING block of AppUnit570_2008ServiceProvider.cpp (batch 32
// measured them IDENTICAL against a Service.h with ServiceAdded/ServiceRemoving(Instance*)); v8tree/Service.h is read-only, so
// this unit includes the copy in native-headers/_scratch_service (original + those two constructors).
#include "v8tree/Service.h"
#include <G3D/format.h>
#include <stdexcept>

namespace RBX
{
	// STOPGAP, NOT byte-exact: 224 B vs 191 B (the target shares one release of `instance` between both returns; ternary 263 B,
	// single-exit 182-271 B all rejected). Behaviour identical.
	boost::shared_ptr<Instance> ServiceProvider::createChild(const Name& className)            // 00572e40
	{
		boost::shared_ptr<Instance> instance = findServiceByClassName(className);
		if (instance)
			return instance;
		return AbstractFactoryProduct<Instance>::create(className);
	}
}
