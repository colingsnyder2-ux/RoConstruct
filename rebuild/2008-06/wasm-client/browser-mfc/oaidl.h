#pragma once
// Browser stand-in for the Windows SDK <oaidl.h>/<objbase.h> names the MIDL-generated RobloxLib.h and the ATL
// document classes use. Types only: there is no COM runtime in the page, objects are created in-process.
#include "atlbase.h"

typedef GUID IID;
typedef GUID CLSID;
typedef const IID& REFIID;
typedef const CLSID& REFCLSID;
typedef short VARIANT_BOOL;
#define VARIANT_TRUE ((VARIANT_BOOL)-1)
#define VARIANT_FALSE ((VARIANT_BOOL)0)
struct SAFEARRAYBOUND { ULONG cElements; LONG lLbound; };
struct SAFEARRAY { WORD cDims; WORD fFeatures; ULONG cbElements; ULONG cLocks; void* pvData; SAFEARRAYBOUND rgsabound[1]; };
#ifndef STDMETHOD
#define STDMETHOD(method) virtual HRESULT method
#define STDMETHOD_(type, method) virtual type method
#define STDMETHODIMP HRESULT
#define STDMETHODIMP_(type) type
#endif
#ifndef E_NOINTERFACE
#define E_NOINTERFACE ((HRESULT)0x80004002L)
#endif
#ifndef E_POINTER
#define E_POINTER ((HRESULT)0x80004003L)
#endif
#ifndef E_OUTOFMEMORY
#define E_OUTOFMEMORY ((HRESULT)0x8007000EL)
#endif
#ifndef E_NOTIMPL
#define E_NOTIMPL ((HRESULT)0x80004001L)
#endif
#ifndef S_FALSE
#define S_FALSE ((HRESULT)1L)
#endif
struct ISupportErrorInfo : public IUnknown {
    virtual HRESULT InterfaceSupportsErrorInfo(REFIID) { return 0; }
};
struct IObjectWithSite : public IUnknown {
    virtual HRESULT SetSite(IUnknown*) { return 0; }
    virtual HRESULT GetSite(REFIID, void**) { return E_NOINTERFACE; }
};
struct IObjectSafety : public IUnknown {};
