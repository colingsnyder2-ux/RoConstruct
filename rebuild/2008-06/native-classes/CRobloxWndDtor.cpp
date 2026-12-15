// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native CRobloxWnd::~CRobloxWnd 0045fbe0: the body is setDataModel(0) (0045f7b0); every member from 0x64 to 0xb4
// is then destroyed in reverse order (EH states 8..0, see the CRobloxView.h member comment), then ~CWnd.
#include "CRobloxView.h"
#include "util/DxUserInput.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"
#include "RbxGraphics/Adorn.h"
#include "util/Profiling.h"
#include "v8datamodel/DataModel.h"

CRobloxWnd::~CRobloxWnd()
{
    setDataModel(0);
}
