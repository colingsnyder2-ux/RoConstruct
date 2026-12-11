// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// RBX::UnifiedWidget virtuals of gui/GUI.cpp that the recovered units only reference. Read from the UnifiedWidget
// vtable 0082fbe4 (RTTI .?AVUnifiedWidget@RBX@@), whose neighbouring slots are the recovered getChildPosition
// 00574400 (19), render2d 00574300 (24), firstChildPosition 00574330 (26), childOffset 005735a0 (27) and
// render2dMe 00574170 (28), in the declaration order of gui/Gui.h:
//   slot 17 canLoseFocus       -> 00565950 `mov al, 1; ret` (COMDAT-folded true getter)
//   slot 20 getFontSize        -> 006670a0 `mov eax, 0xa; ret` (folded with a 10 getter)
//   slot 25 onMenuStateChanged -> 0047d410 `ret` (folded empty body)
#include "gui/Gui.h"

namespace RBX
{
	bool UnifiedWidget::canLoseFocus() { return true; }        // 00565950
	int UnifiedWidget::getFontSize() const { return 10; }      // 006670a0
	void UnifiedWidget::onMenuStateChanged() {}                 // 0047d410
}
