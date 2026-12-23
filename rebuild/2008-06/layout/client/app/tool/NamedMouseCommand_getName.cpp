// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/ToolsArrow.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PartInstance.h"
#include "util/ILocation.h"
#include "util/ISelectable3d.h"
#include "RbxGraphics/Adorn.h"
#include <G3D/Rect2D.h>
#include <G3D/Color3.h>

namespace RBX
{
	template<>
	const Name& Named<MouseCommand, sBoxSelectCommand>::getName() const
	{
		return Name::declare<sBoxSelectCommand>();
	}
}
