// =============================================================================
// CRobloxApp.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/CRobloxApp.cpp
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

// INFERRED: local names, CPath use and the helper at 0044c620 (GlobalSettings state dump, called last) from the disassembly.
#include "CRobloxApp.h"
#include <atlbase.h>
#include <atlpath.h>
#include <afxpriv.h>
#include "CMainFrame.h"
#include "CRenderSettings.h"
#include "AuthoringSettings.h"
#include "AppLeaves2008/RobloxCrashReporter2008.h"
#include "util/ContentProvider.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/GameSettings.h"

extern CString nativeCrashReportText;   // 0096dcf0: the BaseUrl string
void nativeLogGlobalSettings();         // 0044c620

void CRobloxApp::initializeSettings()
{
    SetRegistryKey("ROBLOX Corporation");
    LoadStdProfileSettings(6);

    CXTPPropExchangeXMLNode px(TRUE, NULL, "Settings");
    px.SetCompactMode(FALSE);

    CString moduleFileName;
    AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, moduleFileName);
    ATL::CPath path(moduleFileName);
    path.RemoveFileSpec();
    px.LoadFromFile(path.m_strPath + "\\AppSettings.xml");

    {
        BOOL silent = TRUE;
        if (!PX_Bool(&px, "SilentCrashReport", silent) || silent) {
            silent = FALSE;
            ATL::CRegKey key;
            if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS) {
                DWORD value = 0;
                key.QueryDWORDValue("SilentCrashReport", value);
                silent = value;
                nativeCrashReportText.ReleaseBuffer();
            }
        }
        silentCrashReport = silent != FALSE;
    }

    PX_String(&px, "BaseUrl", nativeCrashReportText);
    if (nativeCrashReportText.IsEmpty()) {
        ATL::CRegKey key;
        if (key.Open(HKEY_LOCAL_MACHINE, "Software\\Roblox", KEY_READ) == ERROR_SUCCESS) {
            ULONG length = 1024;
            key.QueryStringValue("BaseUrl", nativeCrashReportText.GetBuffer(1024), &length);
            nativeCrashReportText.ReleaseBuffer();
        }
    }

    CString contentFolder;
    PX_String(&px, "ContentFolder", contentFolder);
    if (!contentFolder.IsEmpty()) {
        ATL::CPath assetFolder;
        assetFolder.Combine(path, contentFolder);
        RBX::ContentProvider::setAssetFolder(assetFolder);   // static 00560590: no singleton() call in 0044c760
    }

    CRenderSettings::singleton();
    AuthoringSettings::singleton();
    RBX::DebugSettings::singleton();
    RBX::GameSettings::singleton();
    RBX::GlobalSettings::singleton()->loadState();
    nativeLogGlobalSettings();
}
