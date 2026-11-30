// =============================================================================
// App__Inferred_00408870.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/App__Inferred_00408870.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_00408870 (placeholder name for 00408870 from the identity tier): ATL module registry update for resource 0x6E (CComModule/ATL _pAtlModule); body byte-proved
#include <atlbase.h>

HRESULT __stdcall sub_00408870(BOOL bRegister)
{
	return ATL::_pAtlModule->UpdateRegistryFromResource(0x6E, bRegister, NULL);
}
