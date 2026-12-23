// =============================================================================
// SaveToRobloxSubDialogs.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/SaveToRobloxSubDialogs.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr
#include "CSaveToRobloxDialog.h"

// Original unit at 0044f500..0044f6ff: the ctors of the dialogs derived from CSaveToRobloxDialog
// (0044f500 Publish, 0044f5c0 Upload, 0044f660 SaveModel; one shared __ehhandler 007c16d2) and
// ??_GCPublishAsPlaceDialog 0044f5a0, which calls ??1CSaveToRobloxDialog 0045fe20 out of line.
// The base class (0045fe20..0045ff20) is another TU, so its dtor is declared only here and the
// derived scalar-deleting dtors stay out-of-line calls (Publish and SaveModel fold to 0044f5a0).
// CUploadPlaceDialog (0044f5c0, /Game/Upload.aspx) is not used by this build.

// Original 004060d0 returns the application-owned base URL CString.
CString applicationBaseUrl();

CPublishAsPlaceDialog::CPublishAsPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/IDE/Upload.aspx", parent) {}

CSaveModelToRobloxDialog::CSaveModelToRobloxDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/UI/Save.aspx?type=Model", parent) {}
