// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxView.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"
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
