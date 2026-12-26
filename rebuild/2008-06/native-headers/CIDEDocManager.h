#pragma once
#include <afxwin.h>
#include "AppLeaves2008/RbxDocTemplates2008.h"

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
