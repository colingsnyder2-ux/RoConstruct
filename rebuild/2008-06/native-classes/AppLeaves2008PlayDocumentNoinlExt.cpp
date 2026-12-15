// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr-isempty /I{headers}/std-noinline-string
// 0044b9a0 CRbxPlayDocTemplate::getPlayDocument byte-exact (590 B) with the noinline IsEmpty/operator PCXSTR profile (original imports mfc90 #4311/#910). Variant of AppLeaves2008PlayDocument.cpp that does not redefine pendingPlayError/throwPendingPlayError (WinMiscO owns them). Real headers only.
// 0044b9a0 CRbxPlayDocTemplate::getPlayDocument byte-exact (590 B) with the noinline IsEmpty/operator PCXSTR profile (original imports mfc90 #4311/#910); copy of AppLeaves2008PlayDocument.cpp (which has no native-flags line and compiles inline, 574 B). Real headers only.
// Inactive native 2008-06 CRbxPlayDocTemplate::getPlayDocument and the pending play-error helpers
// (native-headers/AppLeaves2008/RbxDocTemplates2008.h). The original imports CSimpleStringT::IsEmpty (mfc90 #4311)
// and operator PCXSTR (#910) here; the recorder compiles this unit through that noinline profile.
#include "AppLeaves2008/RbxDocTemplates2008.h"
#include <afxpriv.h>
#include <stdexcept>
#include <string>
#include "CRobloxDoc.h"

extern CRobloxDoc* activeRobloxDoc;                          // 0096c238 (ActiveDocumentData.cpp)
void setActiveDocument(bool active, CRobloxDoc* document);   // 00405aa0 (ActiveDocument.cpp)

extern boost::scoped_ptr<std::exception> pendingPlayError;   // 0096dcf4 (defined in WinMiscO)
void throwPendingPlayError();                                 // 00662d10

CDocument* CRbxPlayDocTemplate::getPlayDocument()
{
    if (playDocument == NULL)
    {
        pendingPlayError.reset();
        CDocument* document = openDocumentFile(NULL, TRUE);
        try
        {
            throwPendingPlayError();
        }
        catch (...)
        {
            AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
            if (document)
                document->OnCloseDocument();
            throw;
        }
        if (document == NULL)
        {
            if (!lastError.IsEmpty())
                throw std::runtime_error((LPCTSTR)lastError);
            throw std::runtime_error("OpenDocumentFile returned NULL");
        }
        playDocument = document;
        return document;
    }
    else
    {
        if (!playDocument->SaveModified())
            throw std::runtime_error("User cancelled");
        SetDefaultTitle(playDocument);
        if (!playDocument->OnNewDocument())
            throw std::runtime_error("CDocument::OnNewDocument returned FALSE");
        if (activeRobloxDoc == playDocument)
            setActiveDocument(true, activeRobloxDoc);
        POSITION pos = playDocument->GetFirstViewPosition();
        while (pos)
        {
            CView* view = playDocument->GetNextView(pos);
            pendingPlayError.reset();
            ::SendMessage(view->m_hWnd, WM_INITIALUPDATE, 0, 0);
        }
        return playDocument;
    }
}

