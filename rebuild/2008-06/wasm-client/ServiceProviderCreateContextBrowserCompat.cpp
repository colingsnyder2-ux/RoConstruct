// Browser-only RBX::ServiceProvider::create<Class>(const Instance* context) for services referenced by the
// recovered units but not emitted by any linked unit. v8tree/Service.h declares the static template; the body is
// the parent-chain walk of the recovered AppUnit48C_2008Services.cpp generic template (find the nearest
// ServiceProvider ancestor, then its member create<Class>()).
#include "v8tree/Service.h"
#include "v8tree/Instance.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Teams.h"
#include "script/ScriptContext.h"

namespace RBX
{
	// Static create<Class>(context) for the remaining referenced services: same parent-chain body as
	// create<Selection>(context) above (recovered AppUnit48C_2008Services.cpp generic template).
#define RBX_BROWSER_CREATE_FROM_CONTEXT(Class) 	template<> 	Class* ServiceProvider::create<Class>(const Instance* context) 	{ 		for (const Instance* instance = context; instance; instance = instance->getParent()) 		{ 			if (ServiceProvider* provider = dynamic_cast<ServiceProvider*>(const_cast<Instance*>(instance))) 				return provider->create<Class>(); 		} 		return NULL; 	}
	RBX_BROWSER_CREATE_FROM_CONTEXT(StarterPackService)
	RBX_BROWSER_CREATE_FROM_CONTEXT(Teams)
	RBX_BROWSER_CREATE_FROM_CONTEXT(FilteredSelection<Instance>)
	// BrowserDhtmlCompat.cpp's JS->Lua callback (CLuaFunction::Call without VARIANT) creates the
	// ScriptContext the same way: ServiceProvider::create<ScriptContext>(dataModel.get()) 0042e229.
	RBX_BROWSER_CREATE_FROM_CONTEXT(ScriptContext)
#undef RBX_BROWSER_CREATE_FROM_CONTEXT
}
