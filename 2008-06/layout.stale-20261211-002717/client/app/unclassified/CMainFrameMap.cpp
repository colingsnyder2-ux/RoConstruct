// =============================================================================
// CMainFrameMap.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CMainFrameMap.cpp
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

#include "CMainFrame.h"

BEGIN_MESSAGE_MAP(CMainFrame, CXTPMDIFrameWnd)
    ON_WM_ACTIVATE()
    ON_WM_GETMINMAXINFO()
    ON_WM_ACTIVATEAPP()
    ON_WM_CREATE()
    ON_COMMAND(0x88b9, handle_42fbf0)
    ON_MESSAGE(0x2aad, handle_4314e0)
    ON_WM_CLOSE()
    ON_WM_PAINT()
    ON_COMMAND(0x809f, handle_42fbb0)
    ON_UPDATE_COMMAND_UI(0x809f, handle_42e550)
    ON_COMMAND(0x8042, handle_42fb80)
    ON_UPDATE_COMMAND_UI(0x8042, handle_42e550)
    ON_COMMAND(0x8018, handle_42e5e0)
    ON_UPDATE_COMMAND_UI(0x8018, handle_42e550)
    ON_COMMAND(0x800f, handle_42e610)
    ON_UPDATE_COMMAND_UI(0x800f, handle_42e550)
    {0x2861, 0, 0, 0, AfxSig_i_v_s, (AFX_PMSG)(AFX_PMSGW)(static_cast<int (AFX_MSG_CALL CWnd::*)(void*)>(&CMainFrame::handle_42fcf0))},
    {0x285e, 0, 0, 0, AfxSig_i_v_s, (AFX_PMSG)(AFX_PMSGW)(static_cast<int (AFX_MSG_CALL CWnd::*)(void*)>(&CMainFrame::handle_42fe00))},
    ON_NOTIFY(0x64, 0x8d, handle_431260)
    ON_UPDATE_COMMAND_UI(0x8d, handle_4300d0)
    ON_NOTIFY(0x64, 0x26dd, handle_431160)
    ON_UPDATE_COMMAND_UI(0x26dd, handle_42e550)
    ON_WM_DESTROY()
    ON_COMMAND(0x80bf, handle_42ecf0)
    ON_UPDATE_COMMAND_UI(0x80bf, handle_42e550)
    ON_UPDATE_COMMAND_UI(0xbb, handle_42ed00)
    ON_UPDATE_COMMAND_UI(0xbe, handle_42ed00)
    ON_UPDATE_COMMAND_UI(0xd1, handle_42ed00)
    ON_UPDATE_COMMAND_UI(0xbd, handle_42ed20)
    ON_UPDATE_COMMAND_UI(0xbc, handle_42edd0)
    ON_COMMAND(0x80ff, handle_430bd0)
    ON_COMMAND(0x80dd, handle_42ee80)
    ON_UPDATE_COMMAND_UI(0x80dd, handle_42e550)
    ON_COMMAND(0x80f3, handle_42ee90)
    ON_UPDATE_COMMAND_UI(0x80f3, handle_42e550)
    ON_UPDATE_COMMAND_UI(0x80f5, handle_42eec0)
    ON_COMMAND(0x80f5, handle_4314c0)
    ON_COMMAND(0x80f4, handle_431ce0)
    ON_UPDATE_COMMAND_UI(0x80f4, handle_42eef0)
    ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

void CMainFrame::OnPaint() { Default(); }
