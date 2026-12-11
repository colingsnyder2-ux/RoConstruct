// =============================================================================
// AutoRecover_0045b0d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045b0d0.cpp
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

#include <windows.h>

// INFERRED: AFX_MODULE_STATE is private to MFC sources, so it is forward-declared
// here and accessed by raw offsets to match the disassembly.
class AFX_MODULE_STATE;
AFX_MODULE_STATE* __stdcall AfxGetModuleState();

// INFERRED: layout from the disassembly:
// state+4    = m_pCurrentWinApp
// app+0x20   = m_pMainWnd (CWinThread)
// wnd+0x20   = m_hWnd (CWnd)
// wnd+0xf8   = a byte flag in the derived main window class
extern "C" void fn_0045b0d0()
{
    char* state = reinterpret_cast<char*>(AfxGetModuleState());
    char* app = *reinterpret_cast<char**>(state + 4);
    char* wnd = *reinterpret_cast<char**>(app + 0x20);

    if (*reinterpret_cast<unsigned char*>(wnd + 0xf8) != 0)
    {
        HWND hWnd = *reinterpret_cast<HWND*>(wnd + 0x20);
        PostMessageA(hWnd, WM_COMMAND, 0x80f4, 0);
    }
}
