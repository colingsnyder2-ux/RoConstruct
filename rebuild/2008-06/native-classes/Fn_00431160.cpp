// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string /I{headers}/variants/fillcolor-inline
// was-PARKED (thr5 extra-COMDAT now allowed when unreferenced): body bytes match (247 B); thr5 fails only: 1 extra COMDAT FillToolColor::set (inline/__forceinline both emit it).
// hand-written: 00431160 CMainFrame::handle_431160 as its own unit (body from CMainFramePropertyGrid.cpp)
#include "CMainFrame.h"
#include "v8datamodel/ToolsPart.h"
#include <Controls/XTColorDialog.h>
#include <G3D/Color3uint8.h>


void CMainFrame::handle_431160(NMHDR*, LRESULT*)
{
    G3D::Color3uint8 rgb(RBX::FillTool::color.get().color3());
    unsigned long color = (((unsigned long)rgb.b << 8) | rgb.g) << 8;
    color |= rgb.r;
    CXTColorDialog dialog(color, color, CPS_XT_SHOW3DSELECTION, this);
    if (dialog.DoModal() == 1) {
        COLORREF selectedColor = dialog.GetColor();
        RBX::FillTool::color.set(RBX::BrickColor::closest(G3D::Color3uint8(GetRValue(selectedColor), GetGValue(selectedColor), GetBValue(selectedColor))));
    }
}
