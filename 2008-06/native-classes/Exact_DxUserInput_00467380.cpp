// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 RBX::DxUserInput window helper, using the existing native declaration.
#include "util/DxUserInput.h"

namespace RBX
{
	// INFERRED: 00467380 belongs to DxUserInput, not CSettingsDialog: its caller is
	// DxUserInput::applyMouseDelta and window is the existing +0x16c CWnd member.
	bool DxUserInput::sub_00467380() const
	{
		CRect rect;
		window->GetClientRect(&rect);
		CPoint point(rect.left, rect.top);
		long x = point.x;
		long y = point.y;
		window->ClientToScreen(&point);

		if (point.x != x || point.y != y)
			return false;
		return true;
	}
}
