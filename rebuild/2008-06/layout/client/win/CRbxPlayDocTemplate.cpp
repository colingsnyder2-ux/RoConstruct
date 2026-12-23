// =============================================================================
// CRbxPlayDocTemplate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CRbxPlayDocTemplate.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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

// 0044bbf0: the app forwards to its play template (CIDEDocManager +0x24, INFERRED from src/2008-06/0044bbf0.cpp).
struct PlayApp : CWinApp { CRobloxDoc* getPlay(); };
CRobloxDoc* PlayApp::getPlay()
{
	CRbxPlayDocTemplate* playTemplate = *reinterpret_cast<CRbxPlayDocTemplate**>(reinterpret_cast<char*>(m_pDocManager) + 0x24);
	return static_cast<CRobloxDoc*>(playTemplate->getPlayDocument());
}
