// CContent.h
// Declares CContent COM object for uploading serialized content.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <atlbase.h>
#include <atlcom.h>
#include <sstream>
#include "RobloxLib.h"

extern "C" const IID IID_IContent;
extern "C" const IID LIBID_RobloxLib;
extern "C" const CLSID CLSID_Content;

class ATL_NO_VTABLE CContent :
    public ATL::CComObjectRootEx<ATL::CComSingleThreadModel>,   // base order from original RTTI R2 (owner item 12-07)
    public ATL::CComCoClass<CContent, &CLSID_Content>,
    public ATL::ISupportErrorInfoImpl<&IID_IContent>,
    public ATL::IDispatchImpl<IContent, &IID_IContent, &LIBID_RobloxLib, 1, 0> {
public:
    DECLARE_REGISTRY_RESOURCEID(116)
    std::stringstream stream;

    BEGIN_COM_MAP(CContent)
        COM_INTERFACE_ENTRY(IContent)
        COM_INTERFACE_ENTRY(IDispatch)
        COM_INTERFACE_ENTRY(ISupportErrorInfo)
    END_COM_MAP()
    DECLARE_PROTECT_FINAL_CONSTRUCT()
    STDMETHOD(Upload)(BSTR);
};
