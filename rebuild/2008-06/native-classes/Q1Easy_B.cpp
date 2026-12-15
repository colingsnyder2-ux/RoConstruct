// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Q1 batch B (inactive): static ServiceProvider::create<ControllerService>(const Instance*) 005a3330 (65 B), the same
// parent walk as AppUnit4C8_2008PhysicsServiceCreate.cpp; tail-jumps to the member create<ControllerService>() 0045de20.
#include "v8datamodel/UserController.h"

namespace RBX
{
	template<class Class> Class* ServiceProvider::create(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<Class>();
			context = context->getParent();
		}
		return NULL;
	}

	template ControllerService* ServiceProvider::create<ControllerService>(const Instance* context);
}

// STOPGAP: bind the address-named caller to the real 2008 service hierarchy.
extern "C" RBX::ControllerService* fn_005a3330(const RBX::Instance* context)
{
	return RBX::ServiceProvider::create<RBX::ControllerService>(context);
}
