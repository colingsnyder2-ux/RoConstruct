// =============================================================================
// WinMiscZ.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/WinMiscZ.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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

boost::scoped_ptr<std::exception> pendingPlayError;          // 0096dcf4

void setPendingPlayError(const std::exception& e)
{
    pendingPlayError.reset(new std::runtime_error(e.what()));
}

void throwPendingPlayError()
{
    if (pendingPlayError)
    {
        std::runtime_error error(pendingPlayError->what());
        pendingPlayError.reset();
        throw error;
    }
}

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

#include <ostream>

// INFERRED: standalone instance of std::basic_ostream<char>::sentry::~sentry (MSVC 2008 STL).
extern "C" void __fastcall fn_0044a3d0(std::ostream::sentry* self, int unusedEdx)
{
    self->~sentry();
}
