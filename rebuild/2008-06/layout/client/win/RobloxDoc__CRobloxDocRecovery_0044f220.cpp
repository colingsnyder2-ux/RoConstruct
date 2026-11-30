// =============================================================================
// RobloxDoc__CRobloxDocRecovery_0044f220.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxDoc__CRobloxDocRecovery_0044f220.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 0044f220 is the ATL inline operator+(PCXSTR, const CStringT&) instantiated for MFC DLL CString (mfc90 imports).
#include <afxwin.h>

CString __cdecl sub_0044f220(const char* psz, const CString& str)
{
	return psz + str;
}
