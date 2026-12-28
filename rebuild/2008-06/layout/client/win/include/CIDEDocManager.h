// CIDEDocManager.h
// Declares CIDEDocManager.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <afxwin.h>
#include "RbxDocTemplates.h"

class CIDEDocManager : public CDocManager {
    friend class CRobloxApp;
public:
    union {
        CDocTemplate* templates[4];
        struct {
            CRbxDocTemplate* browserTemplate;
            CRbxPlayDocTemplate* playTemplate;
            CRbxDocTemplate* scriptTemplate;
            CRbxDocTemplate* objectBrowserTemplate;
        };
    };
    CIDEDocManager(bool);
    virtual BOOL DoPromptFileName(CString& fileName, UINT nIDSTitle, DWORD lFlags, BOOL bOpenFileDialog,
                                  CDocTemplate* pTemplate);
    virtual void OnFileNew();
};
