// =============================================================================
// Exact_RegistrationMode.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Exact_RegistrationMode.cpp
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

#include <atlbase.h>

void __stdcall nativeSetRegistrationMode(bool bRegister)
{
    ATL::_ATL_REGMAP_ENTRY regMapEntries[] =
    {
        { L"APPID", L"{A40F941A-3670-40DA-85B9-39A7F53511B9}" },
        { NULL, NULL }
    };
    // INFERRED: the target forwards the full 32-bit bool argument slot without movzx.
    ATL::_pAtlModule->UpdateRegistryFromResourceS(103, *(BOOL*)&bRegister, regMapEntries);
}
