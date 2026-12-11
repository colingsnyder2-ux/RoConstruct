// =============================================================================
// CRobloxApp__WinRecovery2008Roblox.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CRobloxApp__WinRecovery2008Roblox.cpp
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
