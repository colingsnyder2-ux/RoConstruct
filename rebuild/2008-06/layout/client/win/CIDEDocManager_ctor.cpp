// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
