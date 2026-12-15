// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// Roblox.cpp (CRobloxApp) document-opening helpers, targets 0044a2e0 and 0044a300.
// CRobloxApp.h is shared/proposal-only, so this unit keeps its own minimal declaration (as CRbxDocTemplate units do).
// Both methods read this+0x58 (CWinApp::m_pDocManager, a CIDEDocManager, native-headers/AppLeaves2008/IDEDocManager2008.h)
// and call the template's CDocTemplate::OpenDocumentFile(NULL, TRUE) (vtable +0x88).
#include <afxwin.h>
#include "AppLeaves2008/IDEDocManager2008.h"
#define protected public   // INFERRED: 0044a300 tail-calls the (message-handler) CRobloxDoc::handle_455c30 on the new document
#include "CRobloxDoc.h"
#undef protected

class CRobloxApp : public CWinApp {
public:
    void openObjectBrowser();   // INFERRED name: 0044a2e0 opens the object-browser template (+0x2c)
    void insertIntoNewPlayDoc();  // INFERRED name: 0044a300 opens the play template (+0x24), then calls 455c30 on it
};

void CRobloxApp::openObjectBrowser()
{
    static_cast<CIDEDocManager*>(m_pDocManager)->objectBrowserTemplate->OpenDocumentFile(NULL, TRUE);
}

void CRobloxApp::insertIntoNewPlayDoc()
{
    static_cast<CRobloxDoc*>(static_cast<CIDEDocManager*>(m_pDocManager)->playTemplate->OpenDocumentFile(NULL, TRUE))->handle_455c30();
}
