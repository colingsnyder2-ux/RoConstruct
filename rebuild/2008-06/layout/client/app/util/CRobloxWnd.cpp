// =============================================================================
// CRobloxWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/CRobloxWnd.cpp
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

#include <algorithm>
#include "CRobloxView.h"
#include "util/DxUserInput.h"
#include "OgreRbx/VisualEngine2008.h"
#include <OgreCamera.h>
#include <OgreRenderTarget.h>
#include <OgreRenderWindow.h>
#include <OgreMath.h>
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"
#include <afxwin.h>

BEGIN_MESSAGE_MAP(CRobloxWnd, CWnd)
ON_WM_CREATE()
ON_WM_DESTROY()
ON_WM_ERASEBKGND()
ON_WM_PAINT()
{ WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(AFX_PMSGW)static_cast<void (AFX_MSG_CALL CWnd::*)(UINT, int, int)>(&CRobloxWnd::OnSizeMessage) },   // 0045d7c0
{ WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(AFX_PMSGW)static_cast<void (AFX_MSG_CALL CWnd::*)(UINT_PTR)>(reinterpret_cast<void (AFX_MSG_CALL CRobloxWnd::*)(UINT_PTR)>(&CRobloxWnd::handle)) },   // 0045cba0
	ON_WM_SETFOCUS()
ON_WM_KILLFOCUS()
ON_MESSAGE(0x4bb, &CRobloxWnd::OnMessage4bb)
ON_WM_WINDOWPOSCHANGING()
ON_WM_CLOSE()
END_MESSAGE_MAP()

// INFERRED: the 2008 source used a flat 7-dword keyboard input record (the bytes write wVk and wScan as whole dwords).
struct RbxKeyInput { DWORD type; DWORD vk; DWORD scan; DWORD flags; DWORD time; DWORD extra; DWORD pad; };

void CRobloxWnd::windowCommand()
{
	ATL::CComCritSecLock<DxCriticalSection> lock(userInput->mutex);
	bool acquired = userInput->keyboardAcquired;
	if (acquired)
		userInput->setKeyboardWanted(false);

	RbxKeyInput in[4];
	in[0].type = 1; in[0].vk = 0x12;
	in[0].scan = MapVirtualKeyA(0x12, 0);
	in[0].flags = 0; in[0].time = 0; in[0].extra = 0; in[0].pad = 0;
	in[1].type = 1; in[1].vk = 0x2c;
	in[1].scan = MapVirtualKeyA(0x2a, 0);
	in[1].flags = 0; in[1].time = 0; in[1].extra = 0; in[1].pad = 0;
	in[2].type = 1; in[2].vk = 0x2c;
	in[2].scan = MapVirtualKeyA(0x2a, 0);
	in[2].flags = 2; in[2].time = 0; in[2].extra = 0; in[2].pad = 0;
	in[3].type = 1; in[3].vk = 0x12;
	in[3].scan = MapVirtualKeyA(0x12, 0);
	in[3].flags = 2; in[3].time = 0; in[3].extra = 0; in[3].pad = 0;
	SendInput(4, (LPINPUT)in, sizeof(RbxKeyInput));

	if (acquired)
		userInput->setKeyboardWanted(true);
}
