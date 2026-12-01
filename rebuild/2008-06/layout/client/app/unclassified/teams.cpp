// =============================================================================
// Recovery_00407690_IObjectSafetyRobloxImplRecovery_00407690.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Recovery_00407690_IObjectSafetyRobloxImplRecovery_00407690.cpp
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

#include "CApp2008.h"
#include <objsafe.h>

// Explicit specialization for CApp, Supported=1
template<>
HRESULT __stdcall IObjectSafetyRobloxImpl<CApp, 1>::SetInterfaceSafetyOptions(
    REFIID riid, DWORD dwOptionSetMask, DWORD dwEnabledOptions)
{
    // this is the IObjectSafetyRobloxImpl subobject; currentSafety lives at [this+4].
    // INFERRED: the binary performs QueryInterface on this+0x10 and FinalConstruct on
    // this itself (no CApp this-adjustment), so owner is expressed as raw byte offset.
    IObjectSafetyRobloxImpl<CApp, 1>* pThis = this;
    CApp* owner = reinterpret_cast<CApp*>(reinterpret_cast<char*>(pThis) + 0x10);

    IUnknown* object = 0;
    HRESULT hr = owner->QueryInterface(riid, reinterpret_cast<void**>(&object));
    HRESULT qresult = hr;
    if (FAILED(hr)) {
        return 0x80004002; // E_NOINTERFACE
    }
    if (object) {
        object->Release();
    }
    // The option mask may only be 0 or 1 (IObjectSafetyInterfacy::INTERFACE_USES... single bit).
    if (dwOptionSetMask & ~1u) {
        return 0x80004005; // E_FAIL
    }
    // FinalConstruct is invoked on the original this pointer, unadjusted.
    hr = reinterpret_cast<CApp*>(pThis)->FinalConstruct();
    if (FAILED(hr)) {
        return hr;
    }
    pThis->currentSafety = (pThis->currentSafety & ~dwOptionSetMask) | (dwOptionSetMask & dwEnabledOptions);
    return S_OK;
}

template<>
HRESULT __stdcall IObjectSafetyRobloxImpl<CApp, 1>::GetInterfaceSafetyOptions(
    REFIID riid, DWORD* pdwSupportedOptions, DWORD* pdwEnabledOptions)
{
    IObjectSafetyRobloxImpl<CApp, 1>* pThis = this;
    CApp* owner = reinterpret_cast<CApp*>(reinterpret_cast<char*>(pThis) + 0x10);

    if (!pdwSupportedOptions || !pdwEnabledOptions) {
        return 0x80004003; // E_POINTER
    }

    IUnknown* object = 0;
    HRESULT hr = owner->QueryInterface(riid, reinterpret_cast<void**>(&object));
    HRESULT qresult = hr;
    if (FAILED(hr)) {
        *pdwSupportedOptions = 0;
        *pdwEnabledOptions = 0;
        return qresult;
    }
    if (object) {
        object->Release();
    }
    hr = reinterpret_cast<CApp*>(pThis)->FinalConstruct();
    *pdwSupportedOptions = 1;
    if (FAILED(hr)) {
        *pdwEnabledOptions = 0;
        return qresult;
    }
    *pdwEnabledOptions = pThis->currentSafety;
    return qresult;
}
