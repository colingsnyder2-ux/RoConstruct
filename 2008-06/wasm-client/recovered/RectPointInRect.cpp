// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/widget-rect-2008
// RBX::Rect::pointInRect(G3D::Vector2int16) recovered from Roblox.exe 00573130 (gui/GUI.cpp unit, `ret 4`): the
// point's x / y (cwde / movsx) are compared as floats with low.x [ecx], high.x [ecx+8], low.y [ecx+4],
// high.y [ecx+0xc]; true only when low <= p <= high on both axes. That is the header's inline pointInRect(int, int),
// called out of line by Widget::processMouse 00642007 and UnifiedWidget::processShown 00574de0.
#include "util/Rect.h"

namespace RBX
{
	bool Rect::pointInRect(G3D::Vector2int16 point)
	{
		return pointInRect(point.x, point.y);
	}
}
