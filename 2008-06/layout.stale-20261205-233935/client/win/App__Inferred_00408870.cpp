// =============================================================================
// App__Inferred_00408870.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/App__Inferred_00408870.cpp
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

// INFERRED: sub_00408870 (placeholder name for 00408870 from the identity tier): ATL module registry update for resource 0x6E (CComModule/ATL _pAtlModule); body byte-proved
#include <atlbase.h>

HRESULT __stdcall sub_00408870(BOOL bRegister)
{
	return ATL::_pAtlModule->UpdateRegistryFromResource(0x6E, bRegister, NULL);
}
