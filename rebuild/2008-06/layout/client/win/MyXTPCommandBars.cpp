// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "MyXTPCommandBars.h"
IMPLEMENT_DYNCREATE(MyXTPCommandBars, CXTPCommandBars)

CXTPToolBar* MyXTPCommandBars::AddCustomBar(LPCTSTR caption, UINT id, BOOL tearOff)
{
	CXTPToolBar* bar = CXTPCommandBars::AddCustomBar(caption, id, tearOff);
	if (id == 0x3ed)
		bar->EnableDocking(0x10);
	return bar;
}
