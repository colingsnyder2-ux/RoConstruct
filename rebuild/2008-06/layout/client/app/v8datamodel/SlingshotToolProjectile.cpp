// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"

namespace RBX
{
	boost::shared_ptr<PartInstance> SlingshotTool::createProjectile()
	{
		std::vector<boost::shared_ptr<Instance> > result;
		ServiceProvider::create<ContentProvider>(workspace)->load(
		    ContentId::fromAssets("Fonts\\SlingshotPellet.rbxm"), result);
		return boost::shared_static_cast<PartInstance>(result.front());
	}
}
