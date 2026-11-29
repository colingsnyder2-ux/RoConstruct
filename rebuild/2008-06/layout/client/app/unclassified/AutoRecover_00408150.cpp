// =============================================================================
// AutoRecover_00408150.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00408150.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

struct _GUID;

namespace ATL
{
class CComTypeInfoHolder {
public:
    long GetIDsOfNames(const _GUID& riid, wchar_t** rgszNames, unsigned int cNames,
                       unsigned long lcid, long* rgdispid);
};
}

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
