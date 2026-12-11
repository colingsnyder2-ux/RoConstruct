// =============================================================================
// Value__AppUnit424_2008ScriptContextTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Value__AppUnit424_2008ScriptContextTemplates.cpp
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

#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"   // first: MFC/ATL before windows.h; CLuaFunction
#include "LuaArgs.h"
#include "v8datamodel/DataModel.h"
#include "util/standardout.h"
#include "script/ScriptContext.h"
#include "v8tree/Service.h"
#include "util/Object.h"
#include "util/Name.h"
#include "boost/thread/once.hpp"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class> void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template const Name& Name::declare<sScriptContext>();
	template ScriptContext* ServiceProvider::create<ScriptContext>() const;
	template boost::shared_ptr<Object> FactoryProduct<ScriptContext, Instance, sScriptContext>::Creator::create() const;
}

extern void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);              // 00416370
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const std::exception&);   // 00429360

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
		return reportWorkspaceSiteError(CLSID_LuaFunction, e);
	}
}

template class boost::shared_ptr<RBX::ScriptContext>;
