// =============================================================================
// WinMiscL.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/WinMiscL.cpp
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

// 2008-06 native LuaFunctionCreator2008 (inactive): ATL CComCreator<CComObjectNoLock<CLuaFunction>>::CreateInstance (004186d0).
#include <afxwin.h>
#include "LuaFunctionCom2008.h"

template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CLuaFunction> >::CreateInstance(void*, REFIID, LPVOID*);
template class ATL::CComObject<CLuaFunction>;

CLuaFunction::CLuaFunction() : identity() {}

struct _GUID;


// INFERRED: unknown global CComTypeInfoHolder instance at 0x00928bd8
extern "C" ATL::CComTypeInfoHolder g_00928bd8;

// INFERRED: first argument is unused; the remaining five are forwarded to
// the static CComTypeInfoHolder instance.
extern "C" long __stdcall fn_00408150(void* unused,
                                      const _GUID* riid,
                                      wchar_t** rgszNames,
                                      unsigned int cNames,
                                      unsigned long lcid,
                                      long* rgdispid)
{
    return g_00928bd8.GetIDsOfNames(*riid, rgszNames, cNames, lcid, rgdispid);
}
