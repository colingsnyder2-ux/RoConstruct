// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 006449e0 (65 B, cdecl): static ServiceProvider::create<GeometryService>(const Instance*), the out-of-line instance called
// by HumanoidState::climbableInFront 00644a30 and findClimbable 00644c80. Walks context->getParent() until
// dynamic_cast<const ServiceProvider*> succeeds, then tail-calls the member create<GeometryService>() const 006448f0
// (ServiceCreateGeometryService.cpp). Same shape as AppUnit4C8_2008PhysicsServiceCreate.cpp.
#include "v8datamodel/GeometryService.h"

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

	template GeometryService* ServiceProvider::create<GeometryService>(const Instance* context);
}
