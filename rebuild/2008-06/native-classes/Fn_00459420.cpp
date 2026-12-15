// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /GS- /I{headers}/mfc-noinline-pcxstr
// 00459420 hand-written: CRobloxView::insertFromFile(int) (File > Insert: open dialog, rbxm, CWorkspace::insert(istream)).
#include "../native-headers/CRobloxView.h"
#include "../native-headers/CRobloxDoc.h"
#include "../native-headers/CWorkspace.h"
#include <afxdlgs.h>
#include <fstream>

void CRobloxView::insertFromFile(int mode)
{
    CString filter;
    filter.LoadString(0xb8);
    CFileDialog dialog(TRUE, "rbxm", NULL, 6, filter, this);
    if (dialog.DoModal() == IDOK)
    {
        std::ifstream file(dialog.GetPathName(), std::ios::in | std::ios::binary, _SH_DENYNO);
        CRobloxDoc* document = reinterpret_cast<CRobloxDoc*>(m_pDocument);
        document->workspace->insert(file, false);
    }
}
