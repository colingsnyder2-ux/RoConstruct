// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /GS-
#include "CRbxDocTemplate.h"
#include "CRobloxApp.h"

extern CRobloxApp theApp;

CFrameWnd* CRbxDocTemplate::CreateNewFrame(CDocument* document, CFrameWnd* other)
{
    theApp.initializeFramework(true);
    return CMultiDocTemplate::CreateNewFrame(document, other);
}

// dedup: CRbxPlayDocTemplate::RemoveDocument defined in client_win_Roblox.cpp.obj




