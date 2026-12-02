// =============================================================================
// WinMiscK.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/WinMiscK.cpp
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

// Inactive native 2008-06 recovery: the CBrowserViewExternal COM unit at the start of the application range
// 00410000..00414000 (tests/record_native_app_unit410.py, receipt app-unit410-working.json).
//
// The class comes from the committed native-headers/CBrowserViewExternal.h (read-only). Its two interface methods are
// declared there without bodies; they are defined here:
//   * get_IsIDE 00410f90 (IDispatchImpl vtable 0080d714 slot 7): AFX_MANAGE_STATE(AfxGetAppModuleState()) and a copy
//     of the VARIANT_BOOL at +0x1c;
//   * GetApp 00410fe0 (slot 8): CoCreateInstance(CLSID_App, NULL, CLSCTX_ALL, IID_IApp) and, on failure,
//     reportWorkspaceSiteError(CLSID_BrowserViewExternal, "IBrowserViewExternal::GetApp-0x%X", hr). The CLSID
//     pushed there (00816548) is {70EBD57E-...}, the BrowserViewExternal class of REGISTRY resource 119.
// The rest are ATL templates whose arguments name CBrowserViewExternal, so no other unit emits them:
// IConnectionPointContainerImpl::EnumConnectionPoints 004100a0, the IDispatchImpl members 00410260 / 004102c0 /
// 004102f0, IConnectionPointImpl::EnumConnections 004104b0 (+ its EH pieces), CComCreator<CComAggObject<...>>::
// CreateInstance 004103e0 (+ catch funclet 0041047b) and the CComCreator2 dispatcher 00410890 of the class's
// DECLARE_AGGREGATABLE creator; the CComEnum<IEnumConnectionPoints / IEnumConnections> Clone bodies 00410670 /
// 00410740 are the enumerators these create.
//
// Threading model: the original CComEnum RTTI (vtable 0080d790, 0x1c-byte object allocated in 004100a0) names
// CComSingleThreadModel as the default ThreadModel argument, i.e. CComObjectThreadModel is CComSingleThreadModel; the
// ATL default (CComMultiThreadModel) makes the enumerator 0x38 bytes. _ATL_APARTMENT_THREADED selects it (the ATL
// wizard default; a probe with _ATL_SINGLE_THREADED gave the same EnumConnectionPoints and enumerator rows, so the
// two are not distinguished by these bytes).
// Profile: document-swap flags, VS2008 RTM 21022, native-headers/mfc-noinline-pcxstr first (GetApp calls the imported
// CSimpleStringT::operator PCXSTR, as CBrowserView.cpp does).
#define _ATL_APARTMENT_THREADED
#include <afxwin.h>
#include "CBrowserViewExternal.h"
#include "AppUnit410/BrowserViewExternalApp.h"

STDMETHODIMP CBrowserViewExternal::get_IsIDE(VARIANT_BOOL* result)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *result = isIDE;
    return S_OK;
}

STDMETHODIMP CBrowserViewExternal::GetApp(IDispatch** result)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    ATL::CComPtr<IDispatch> app;
    HRESULT hr = ::CoCreateInstance(CLSID_App, NULL, CLSCTX_ALL, IID_IApp, (void**)&app);
    if (hr != S_OK)
    {
        CString message;
        message.Format("IBrowserViewExternal::GetApp-0x%X", hr);
        return reportWorkspaceSiteError(CLSID_BrowserViewExternal, message, hr);
    }
    // 004110a2: a second reference (AddRef) is taken before CopyTo and released after it.
    ATL::CComPtr<IDispatch> dispatch(app);
    return dispatch.CopyTo(result);
}

template class ATL::IConnectionPointContainerImpl<CBrowserViewExternal>;
template class ATL::IConnectionPointImpl<CBrowserViewExternal, &__uuidof(_IBrowserViewExternalEvents),
                                         ATL::CComDynamicUnkArray>;
template class ATL::IDispatchImpl<IBrowserViewExternal, &IID_IBrowserViewExternal, &LIBID_RobloxLib, 1, 0>;
template class ATL::CComObjectNoLock<CBrowserViewExternal>;
template class ATL::CComObject<CBrowserViewExternal>;
template class ATL::CComAggObject<CBrowserViewExternal>;
template class ATL::CComContainedObject<CBrowserViewExternal>;
template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CBrowserViewExternal> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator<ATL::CComAggObject<CBrowserViewExternal> >::CreateInstance(void*, REFIID,
                                                                                                  LPVOID*);
template HRESULT WINAPI ATL::CComCreator2<ATL::CComCreator<ATL::CComObject<CBrowserViewExternal> >,
                                          ATL::CComCreator<ATL::CComAggObject<CBrowserViewExternal> > >::CreateInstance(
    void*, REFIID, LPVOID*);

// The creator createBrowserViewExternal 0040fbf0 (174 B) is owned by BrowserViewExternalFactory.cpp, where it is
// exact; it is not repeated here (a second definition would collide in a linked set). With DECLARE_PROTECT_FINAL_CONSTRUCT()
// now in CBrowserViewExternal.h, CComCreator<CComObject<CBrowserViewExternal>>::CreateInstance above builds the
// m_dwRef++ / m_dwRef-- bracket (0040fa14 / 0040fa17): its 191-byte body matches instruction for instruction (branch and relocation targets aside) the
// original's split range 0040f9a0 (0x99 B) + catch funclet / epilogue 0040fa39 (0x26 B), which prove.py (whole-function
// candidates only) does not score; tests/record_native_app_unit410.py rows 234-235 describe that split.

struct Local_00407ef0_Manager {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void release() = 0;
};

struct Local_00407ef0_Interface {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual unsigned long __stdcall release() = 0;
};

void __cdecl operator delete(void*);

// INFERRED: layout from the disassembly; vtable addresses stored as raw dwords
struct Local_00407ef0 {
    unsigned long table0;
    unsigned long table4;
    unsigned long field8;
    unsigned long table12;
    Local_00407ef0_Interface* field16;
    unsigned long table20;
    unsigned long field24;
};

// INFERRED: global at 0x0096C268 is a pointer to a manager object
extern Local_00407ef0_Manager* g_0096C268;

extern "C" Local_00407ef0* __fastcall fn_00407ef0(Local_00407ef0* self, int unusedEdx, unsigned int flags)
{
    self->table0 = 0x0080B58C;
    self->table4 = 0x0080B574;
    self->table12 = 0x0080B558;
    self->table20 = 0x0080B50C;
    self->field24 = 0xC0000001;

    g_0096C268->release();

    if (self->field16)
        self->field16->release();

    if (flags & 1)
        operator delete(self);

    return self;
}
