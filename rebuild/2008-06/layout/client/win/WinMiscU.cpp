// =============================================================================
// RobloxWnd__Inferred_0045b0d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxWnd__Inferred_0045b0d0.cpp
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

// INFERRED: sub_0045b0d0 (placeholder name for 0045b0d0 from the identity tier): when the main frame's stateF8 (fullscreen) flag is set, posts ID 0x80f4 (toggle fullscreen); body byte-proved
#include "CMainFrame.h"

void sub_0045b0d0()
{
	CMainFrame* frame = static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
	if (frame->stateF8)
		frame->PostMessage(WM_COMMAND, 0x80f4);
}
