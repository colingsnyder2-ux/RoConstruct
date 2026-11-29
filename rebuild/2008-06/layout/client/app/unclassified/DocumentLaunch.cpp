// =============================================================================
// DocumentLaunch.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DocumentLaunch.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include <afxpriv.h>
#include <shlobj.h>
#include <stdexcept>

void AFXAPI AfxGetModuleShortFileName(HINSTANCE, CString&);

void launchDocumentProcess(const char* first, const char* second)
{
    CString folder;
    if (SHGetFolderPathA(NULL, CSIDL_COMMON_DOCUMENTS, NULL, 0, folder.GetBuffer(MAX_PATH)) != S_OK)
        throw std::runtime_error("Unable to get common document folder");
    folder.ReleaseBuffer();
    CString executable;
    AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, executable);
    CString arguments;
    if (first) arguments += first;
    if (second) arguments += second;
    CWnd* main = AfxGetMainWnd();
    if ((UINT_PTR)ShellExecuteA(main->m_hWnd, "open", executable, arguments, folder, SW_SHOW) <= 32)
        throw std::runtime_error("ShellExecute failed");
}
