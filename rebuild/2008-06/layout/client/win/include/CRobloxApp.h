// CRobloxApp.h
// Declares ErrorUploader, CRobloxApp.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <afxwin.h>
#include <string>
#include <vector>
#include <queue>
#include <boost/thread/recursive_mutex.hpp>
#include <boost/scoped_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include "util/boost.hpp"

// Log manager embedded in CRobloxApp at +0xa4 (constructed with "Roblox" by 0042a1c0), sizeof 0x4c.
// Uses the Dec 2007 client class (rebuild/2008-06/native-donor-2007/LogManager.h, OpenRBX): same size,
// RBX::ILogProvider + LogManager bases; 2008 split crash-reporter start into startCrashReporter 00428180.
#include "LogManager.h"

// Crash-report uploader owned through CRobloxApp+0x10c: 28 bytes (new(0x1c) in InitInstance).
// Constructor 0044d610 allocates the 72-byte state; destructor 0044a830.
class ErrorUploader {
    struct data;
    boost::shared_ptr<data> state;   // +0
    RBX::worker_thread thread;       // +8
public:
    ErrorUploader();
    ~ErrorUploader();
    bool IsUploading();
    void Upload(std::string url, bool synchronous);
    static RBX::worker_thread::work_result upload(boost::shared_ptr<data>); // 0041d760
};

namespace RBX { class Script; }

// No DECLARE_DYNAMIC: original vtable 00816a64 slot 0 is the imported CWinApp::GetRuntimeClass (mfc90 #3659); 0044d440 is GetMessageMap. Constructor 0044c3d0:
// CWinApp(NULL) (sizeof 0xa4), MainLogManager("Roblox") at +0xa4, std::string at +0xf0,
// scoped_ptr<ErrorUploader> at +0x10c; vptr 00816a64.
class CRobloxApp : public CWinApp {
    DECLARE_MESSAGE_MAP()  // INFERRED: openrbx Client/win/Roblox.cpp BEGIN_MESSAGE_MAP(CRobloxApp, CWinApp)
public:
    CRobloxApp();
    virtual ~CRobloxApp();                         // 0044c440
    virtual BOOL InitInstance();                   // 0044d810 (slot 22)
    virtual int Run();                             // 0044d790 (slot 23)
    virtual int ExitInstance();                    // 0044ad60 (slot 28)
    afx_msg void OnAppAbout();                     // 00449d20 (ID_APP_ABOUT, first entry of the original map at 00816c58)
    // Remaining entries of the original map at 00816c58 (names INFERRED from behavior; no symbols exist).
    afx_msg void OnHelp();                         // 00449d90 (ID_HELP: opens wiki.roblox.com through rundll32 url.dll)
    afx_msg void OnUpdateAlwaysEnable(CCmdUI*);    // 0042e550 (ID_HELP and 0x80de update-UI; ICF-shared with CBrowserView::OnUpdateRefresh)
    afx_msg void OnObjectBrowser();                // 0044a2e0 (0x80de: opens IDE template +0x2c, the CObjectBrowser template)
    afx_msg void OnQuitMessage(WPARAM, LPARAM);    // 00449550 (WM_USER+2 thread message: flash main window, string 0xc4, quit)
    afx_msg void OnNewPlayDocument();              // 0044a300 (0x80f1: opens play template +0x24, then CRobloxDoc 00455c30)
    afx_msg void OnUpdateReportErrors(CCmdUI*);    // 0044ce20 (0x80f1 update-UI: DebugSettings errorReporting + CApp::hasErrorFiles)
    afx_msg void OnReportErrors();                 // 0044ce70 (0x8101: error report dialog or Dmp.ashx upload)
    BOOL initializeFramework(bool);                // 00449bf0
    void initializeSettings();                     // 0044c760
    void initializeEmptyDocument();                // 0044a2c0
    void openScript(boost::shared_ptr<RBX::Script>); // 0044ae00 (INFERRED name)
    BOOL openFile(std::string);                    // 0044a1f0
    int openFileFailed(std::string);               // 0044a950
    BOOL openFiles(std::vector<std::string>::iterator, std::vector<std::string>::iterator); // 0044d1b0
    MainLogManager logManager;                     // +0xa4
    std::string version;                           // +0xf0
    boost::scoped_ptr<ErrorUploader> errorUploader; // +0x10c
public:
	void apply(boost::shared_ptr<void>);
};

struct ErrorUploader::data {
    std::queue<std::string> files;
    boost::recursive_mutex sync;
    std::string url;
    data();
    static RBX::worker_thread::work_result uploadNext(boost::shared_ptr<data> state);
};

inline bool ErrorUploader::IsUploading()
{
    return !state->files.empty();
}
