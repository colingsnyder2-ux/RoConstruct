// =============================================================================
// BrowserView__BrowserViewExternalFactory.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/BrowserView__BrowserViewExternalFactory.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include "CBrowserViewExternal.h"

HRESULT __cdecl createBrowserViewExternal(ATL::CComObjectNoLock<CBrowserViewExternal>** result, int)
{
    HRESULT status = E_OUTOFMEMORY;
    ATL::CComObjectNoLock<CBrowserViewExternal>* object = NULL;
    try {
        object = new ATL::CComObjectNoLock<CBrowserViewExternal>;
    } catch (CException* exception) {
        exception->Delete();
    }
    if (object) {
        object->InternalAddRef();
        status = S_OK;
        object->InternalRelease();
    }
    *result = object;
    return status;
}

template class ATL::CComPtrBase<ITypeInfo2>;
template class ATL::CComPtrBase<IUnknown>;
