// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/DragTool.h"
#include "tool/PartDragTool.h"
#include "tool/GroupDragTool.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/GeometryService.h"

namespace RBX
{
	MouseCommand* DragTool::onMouseDown(PartInstance* hitPart, const G3D::Vector3& hitWorld,
	    const std::vector<Instance*>& instances, const UIEvent& input, Workspace* workspace,
	    boost::shared_ptr<Instance> decal)
	{
		std::vector<boost::weak_ptr<PartInstance> > parts;
		DragUtilities::instancesToParts(instances, parts);
		if (parts.size() == 1)
			return static_cast<MouseCommand*>(new PartDragTool(hitPart, hitWorld, workspace, decal))
			    ->onMouseDown(input);
		else
			return static_cast<MouseCommand*>(new GroupDragTool(hitPart, hitWorld, parts, workspace))
			    ->onMouseDown(input);
	}
}

// ---- merged from FindRayQuery.cpp ----
namespace RBX
{
	template<>
	FilteredSelection<Instance>* ServiceProvider::create<FilteredSelection<Instance> >(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<FilteredSelection<Instance> >();
			context = context->getParent();
		}
		return NULL;
	}

	template<>
	GeometryService* ServiceProvider::create<GeometryService>(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<GeometryService>();
			context = context->getParent();
		}
		return NULL;
	}
}
