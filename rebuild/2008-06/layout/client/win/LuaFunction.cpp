// LuaFunction.cpp
// COM object that hands a Lua function to the scripts of a web page.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaFunctionCom2008.h" // first: MFC/ATL before windows.h
#include "LuaArgs.h"
#include "LogManager.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "v8tree/ServiceFind.h"

void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);

OBJECT_ENTRY_AUTO(CLSID_LuaFunction, CLuaFunction)

CLuaFunction::CLuaFunction() : identity() {}

// COM entry point that calls the wrapped Lua function with the variant args and returns its result.
STDMETHODIMP CLuaFunction::Call(VARIANT arg1, VARIANT arg2, VARIANT arg3, VARIANT arg4, VARIANT* result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	try
	{
		LuaArgs args;
		args.push(arg1);
		args.push(arg2);
		args.push(arg3);
		args.push(arg4);
		std::auto_ptr<RBX::Reflection::ValueCollection> values;
		{
			RBX::DataModel::Lock lock(dataModel);
			RBX::ScriptContext* scriptContext = RBX::ServiceProvider::create<RBX::ScriptContext>(dataModel.get());
			RBX::Security::Impersonator impersonate(identity);
			values = scriptContext->call(function, args.values);
		}
		if (!values->empty())
			valueToVariant(&values->front(), result);
		return S_OK;
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "CLuaFunction::Call failed, %s", e.what());
		return LogManager::ReportExceptionAsCOMError(CLSID_LuaFunction, e);
	}
}

// COM stub that returns an empty array and reports not implemented.
STDMETHODIMP CLuaFunction::Slot8(DWORD, void** result)
{
	AFX_MAINTAIN_STATE2 state(AfxGetAppModuleState());
	if (result)
		*result = makeSafeArray(0);
	return E_NOTIMPL;
}
