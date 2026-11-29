// =============================================================================
// Roblox__AppLeaves2008IDEDocManagerCtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/Roblox__AppLeaves2008IDEDocManagerCtor.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include <Platform.h>
#include "CBrowserView.h"
#include "CScriptEditor.h"
#include "AppLeaves2008/IDEDocManager2008.h"
#include "CRobloxDoc.h"
#include "CChildFrame.h"
#include "CRobloxView.h"
#include "CRobloxReportSubViews.h"
#include "CBrowserDoc.h"
#include "CObjectBrowser.h"

CIDEDocManager::CIDEDocManager(bool noStartPage)
{
    playTemplate = new CRbxPlayDocTemplate(0x81, RUNTIME_CLASS(CRobloxDoc), RUNTIME_CLASS(CRbxChildFrame),
                                           noStartPage ? RUNTIME_CLASS(CRobloxReportDocView) : RUNTIME_CLASS(CRobloxView));
    AddDocTemplate(playTemplate);
    browserTemplate = new CRbxDocTemplate(0xb9, RUNTIME_CLASS(CBrowserDoc), RUNTIME_CLASS(CChildFrame),
                                          RUNTIME_CLASS(CIDEBrowserView));
    AddDocTemplate(browserTemplate);
    scriptTemplate = new CRbxDocTemplate(0xcf, RUNTIME_CLASS(CScriptDoc), RUNTIME_CLASS(CMDIChildWnd),
                                         RUNTIME_CLASS(CScriptEditor));
    AddDocTemplate(scriptTemplate);
    objectBrowserTemplate = new CRbxDocTemplate(0x8a, RUNTIME_CLASS(CNullDoc), RUNTIME_CLASS(CMDIChildWnd),
                                                RUNTIME_CLASS(CObjectBrowser));
    AddDocTemplate(objectBrowserTemplate);
}
