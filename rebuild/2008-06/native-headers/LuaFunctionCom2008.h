#pragma once
// ILuaFunction / CLuaFunction: the COM object that hands a Lua function to the scripts of a web page (win/LuaFunction.cpp).
// Names, bases and base order come from the shipped RTTI; the interface id from the COM map at 0080ec14.
#include "AppLeaves2008/Marshaller2008.h"     // first: MFC/ATL before anything that includes windows.h
#include "AppLeaves2008/EventHandler2008.h"
#include <afxext.h>
#include <afxhtml.h>
#include <atlbase.h>
#include <atlcom.h>
#include <mshtml.h>
#include <list>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/enable_shared_from_this.hpp>
#include <boost/noncopyable.hpp>
#include <boost/signals/connection.hpp>
#include "v8tree/Instance.h"
#include <script/ThreadRef.h> // <> so that a header flavour given with /I wins
#include "security/SecurityContext.h"
#include "reflection/type.h"

namespace RBX { class DataModel; }

struct __declspec(uuid("D5AB3A9C-C462-48BA-A430-34B227340E42")) __declspec(novtable) ILuaFunction : public IDispatch
{
    virtual HRESULT STDMETHODCALLTYPE Call(VARIANT arg1, VARIANT arg2, VARIANT arg3, VARIANT arg4, VARIANT* result) = 0;
    // INFERRED: slot 8 (0042da40, ret 0xc): E_NOTIMPL, *result = makeSafeArray(NULL); name and first parameter unproven.
    virtual HRESULT STDMETHODCALLTYPE Slot8(DWORD unused, void** result) = 0;
};

extern "C" const CLSID CLSID_LuaFunction;

// INFERRED: 004165e0 (SafeArray.cpp); its signature is the registry's makeSafeArray(vector<Value>*) / ValueCollection*.
SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection* values);

extern "C" const IID IID_ILuaFunction; extern "C" const IID LIBID_RobloxLib;
class ATL_NO_VTABLE CLuaFunction :
    public ATL::CComObjectRootEx<ATL::CComSingleThreadModel>,   // base order from the shipped RTTI
    public ATL::CComCoClass<CLuaFunction, &CLSID_LuaFunction>,
    public ATL::ISupportErrorInfoImpl<&IID_ILuaFunction>,
    public ATL::IDispatchImpl<ILuaFunction, &IID_ILuaFunction, &LIBID_RobloxLib, 1, 0>
{
public:
    DECLARE_REGISTRY_RESOURCEID(116) // same id as CContent: both share one UpdateRegistry in the shipped client
    BEGIN_COM_MAP(CLuaFunction)
 COM_INTERFACE_ENTRY(ILuaFunction)
 COM_INTERFACE_ENTRY(IDispatch)
 COM_INTERFACE_ENTRY(ISupportErrorInfo)
END_COM_MAP()
    DECLARE_PROTECT_FINAL_CONSTRUCT() // INFERRED: the original keeps the InternalFinalConstructAddRef/Release refcount pair
    CLuaFunction();
    STDMETHOD(Call)(VARIANT arg1, VARIANT arg2, VARIANT arg3, VARIANT arg4, VARIANT* result);
    STDMETHOD(Slot8)(DWORD unused, void** result);
    boost::shared_ptr<RBX::DataModel> dataModel;
    RBX::Lua::FunctionRef function;
    RBX::Security::Identities identity;
};
