// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Service.h"
#include "v8datamodel/ModelInstance.h"
#include "script/Script.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Selection.h"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }

	template const Name& Name::declare<sModel>();
	template const Name& Name::declare<sScript>();
	template const Name& Name::declare<sLocalScript>();
	template const Name& Name::declare<sChangeHistoryService>();
	template size_t ServiceProvider::doGetClassIndex<Selection>();
	template void ServiceProvider::callDoGetClassIndex<Selection>();
}
