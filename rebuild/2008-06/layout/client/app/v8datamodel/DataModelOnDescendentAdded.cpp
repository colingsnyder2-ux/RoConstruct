// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "gui/Gui.h"
// INFERRED: no class header available; callees declared by address. Target is a
// __thiscall member with one stack arg, written as __fastcall(self, edx, arg) -> ret 4.

#include "Network/Players.h"
#include "v8datamodel/Selection.h"
#include "v8world/World2008.h"

// INFERRED: Static initialization generates the target atexit destructor.
// removed: prop_SkyRt is initialized by its gated unit.

// 0057b040

namespace RBX
{
	void __thiscall DataModel::onDescendentAdded(Instance* instance)
	{
		ServiceProvider::onDescendentAdded(instance);
		setDirty(true);
	}

}

// INFERRED: RBX::Workspace::update (placeholder name for 005a0e30)

void RBX::Workspace::update()
{
	world->update();
}

#ifdef RBX_NATIVE_DATAMODEL_HTTPGET
#include <string>

namespace RBX
{
	// 007f3530 (initializer) / 007fd4e0 (atexit destructor): object 00974e68
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, bool), 2> httpGetFunction(&DataModel::httpGet,
	    "HttpGet", "url", "synchronous", false, static_cast<Reflection::FunctionDescriptor::Security>(4));
}
#endif

// 00575060
#ifdef RBX_NATIVE_DATAMODEL_DOHTTP
#include "util/Http.h"
#include <sstream>

namespace RBX
{
	// 00575060
	std::string DataModel::doHttpGet(std::string url)
	{
		std::string result;
		Http(url.c_str()).get(result);
		return result;
	}

	// 00575120
	std::string DataModel::doHttpPost(std::string url, std::string data)
	{
		std::string result;
		Http(url).post(std::istringstream(data), true, result);
		return result;
	}
}
#endif

template class RBX::FilteredSelection<class RBX::ModelInstance>;
template class RBX::Reflection::BoundFuncDesc<class RBX::DataModel, void __cdecl(void), 0>;

namespace RBX
{
	DataModel::DataModel()
	    : VerbContainer(NULL),
	      workspace(Creatable<Instance>::create<Workspace>(this)),
	      guiRoot(Creatable<Instance>::create<GuiRoot>()),
	      guiHooks(Creatable<Instance>::create<GuiRoot>()),
	      guiTarget(NULL),
	      forceArrowCursor(true),
	      drawId(0),
	      dirty(false),
	      renderEnabled(false),
	      mutex(new boost::recursive_mutex)
	{
		setName("Level");
	}
}

template boost::shared_ptr<RBX::DataModel> RBX::Creatable<RBX::Instance>::create<RBX::DataModel>();
