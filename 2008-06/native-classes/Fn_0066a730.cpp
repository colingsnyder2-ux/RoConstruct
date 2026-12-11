// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 0066a730 RBX::GroupDragTool::onMouseMove hand-written unit (R3 manual, body from AppUnit660_2008GroupDragTool.cpp).
#include "tool/GroupDragTool.h"
#include "v8datamodel/Workspace.h"
#include "util/Math.h"
#include "tool/Dragger.h"
#include "StandardVerbs.h"
namespace RBX {
void GroupDragTool::onMouseMove(const UIEvent& uiEvent)
{
	if (!dragging && (G3D::Vector2(uiEvent.mousePosition) - downPoint).length() > 4.0f)
	{
		dragging = true;

		megaDragger->startDragging();
		megaDragger->alignAndCleanParts();
		lastHit = megaDragger->hitObjectOrPlane(uiEvent);
	}

	onMouseIdle(uiEvent);
}
}
