// Workspace.cpp
// COM CWorkspace/CContent/CLuaFunction automation objects and workspace site-zone checks.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxDHtmlDialog.h"
#include "CRobloxDoc.h"
#include "CMainFrame.h"
#include "StandardVerbs.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "LogManager.h"
#include "Marshaller.h"     // first: MFC/ATL before anything that includes windows.h
#include "EventHandler.h"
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
#include <reflection/type.h>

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
#include "CContent.h"
#include "util/Http.h"
#include <boost/iostreams/copy.hpp>
#include "script/ScriptContext.h"
#include "LuaArgs.h"
#include "LogReports.h"
#include "v8tree/ServiceFind.h"

// ATL/base constructors and both shared owners initialize themselves.
CWorkspace::CWorkspace() {}

// return the retained DataModel owner by value.
boost::shared_ptr<RBX::DataModel> CWorkspace::getDataModel()
{
	return dataModel;
}

// serialize DataModel children under its native lock.
std::auto_ptr<XmlElement> CWorkspace::writeXmlModel()
{
	std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
	RBX::DataModel::Lock lock(dataModel);
	getDataModel()->writeChildren(root.get());
	return root;
}

// detach typed notifier listeners before releasing owners.

// Returns the data model's workspace, or null.
RBX::Workspace* CWorkspace::getWorkspace()
{
	if (dataModel)
		return dataModel->getWorkspace();
	return 0;
}

// Disconnects listeners and closes the data model.
void CWorkspace::cleanup()
{
	if (dataModel)
	{
		{
			RBX::DataModel::Lock lock(dataModel);
			RBX::Listener<RBX::Selection, RBX::SelectionChanged>* first = this;
			RBX::Selection* selection = dataModel->find<RBX::Selection>();
			if (selection)
				selection->RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::removeListener(first);
			RBX::Listener<RBX::Workspace, RBX::DrawChanged>* second = this;
			RBX::Workspace* workspace = dataModel->getWorkspace();
			if (workspace)
				workspace->RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::removeListener(second);
		}
		runService.reset();
		RBX::DataModel::closeDataModel(dataModel, true);
		dataModel.reset();
	}
}

// declares ("INFERRED: 0046b740 tail-jumps to cleanup 0046b0e0") and no unit defined: the ATL FinalRelease hook a
void CWorkspace::FinalRelease()
{
	cleanup();
}

// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by
// /OPT:REF)

void CWorkspace::onEvent(const RBX::Workspace*, RBX::DrawChanged)
{
	runService->invalidateRunViews();
}

void CWorkspace::onEvent(const RBX::Selection*, RBX::SelectionChanged)
{
	runService->invalidateRunViews();
}

// Creates a data model and subscribes to draw and selection changes.
HRESULT CWorkspace::FinalConstruct()
{
	dataModel = RBX::DataModel::createDataModel(true);
	RBX::DataModel::Lock lock(dataModel);
	runService = RBX::shared_from(dataModel->create<RBX::RunService>());
	RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::connect(dataModel->getWorkspace(), this);
	// Calls ServiceProvider::create<Selection>, not find.
	RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::connect(dataModel->create<RBX::Selection>(), this);
	return S_OK;
}

// Writes an XML tree to a stream with content embedded.
HRESULT CWorkspace::write(XmlElement* element, std::ostream& stream)
{
	// INFERRED: 0046b860 numbers the writer's cleanup 1, not 0, so an object with a destructor came first in code the
	// compiler
	// dropped, such as a compiled-out check or log line.
	if (false)
	{
		std::string message;
		message.clear();
	}
	TextXmlWriterWithEmbeddedContent writer(
	    dataModel ? RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get()) : 0, stream);
	writer.serialize(element);
	return S_OK;
}

// Inserts a model from a stream into the tree or the 3D view, unless connected as a client.
void CWorkspace::insert(std::istream& stream, bool tree)
{
	if (dataModel->findFirstChildByClassName("NetworkClient"))
		return;
	RBX::DataModel::Lock lock(dataModel);
	RBX::Selection* selection =
	    RBX::ServiceProvider::create<RBX::Selection>(dataModel ? dataModel->getWorkspace() : NULL);
	RBX::Instance* parent =
	    tree && selection->size() == 1 ? selection->front().get() : (dataModel ? dataModel->getWorkspace() : NULL);
	RBX::InsertMode mode = tree ? RBX::INSERT_TO_TREE : RBX::INSERT_TO_3D_VIEW;
	RBX::PromptMode prompts = tree ? RBX::SUPPRESS_PROMPTS : RBX::ALLOW_PROMPTS;
	std::vector<boost::shared_ptr<RBX::Instance> > instances;
	try
	{
		{
			TextXmlParser parser(stream.rdbuf());
			std::auto_ptr<XmlElement> root(parser.parse());
			SerializerV2 serializer;
			serializer.loadInstances(root.get(), instances);
		}
		(dataModel ? dataModel->getWorkspace() : NULL)->insertInstances(instances, parent, mode, prompts);
		if (runService->getRunState() == RBX::RS_NORMAL)
			selection->setSelection(instances.begin(), instances.end());
	}
	catch (std::exception&)
	{
		std::for_each(instances.begin(), instances.end(),
		    boost::bind(&RBX::Instance::setParent, _1, static_cast<RBX::Instance*>(NULL)));
		throw;
	}
}

CUploadPlaceDialog::CUploadPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/Game/Upload.aspx", parent)
{
}

// Closes the whole window in game layout, otherwise closes this document.
void ExitCommand::doIt(RBX::IDataState*)
{
	CMainFrame* frame = static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
	if (frame->gameLayout)
	{
		::PostMessage(frame->m_hWnd, WM_CLOSE, 0, 0);
		return;
	}
	POSITION position = doc->GetFirstViewPosition();
	if (position)
	{
		CView* view = doc->GetNextView(position);
		::PostMessage(view->m_hWnd, WM_COMMAND, ID_FILE_CLOSE, 0);
	}
}

// Loads a place from a stream and joins its parts.
void CWorkspace::load(std::istream& stream)
{
	RBX::DataModel::Lock lock(dataModel);
	SerializerV2 serializer;
	serializer.load(stream, dataModel.get());
	(dataModel ? dataModel->getWorkspace() : NULL)->joinAllHack();
}

// Uploads content to a trusted URL, reporting errors through COM.
HRESULT __stdcall CContent::Upload(BSTR url)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (HRESULT hr = validateWorkspaceSiteUrl(url))
	{
		CStringA msg;
		msg.Format("Untrusted Url: %s", CStringA(url));
		return LogManager::ReportCOMError(CLSID_Content, msg, hr);
	}
	try
	{
		std::string error;
		RBX::Http(CStringA(url)).post(stream, true, error);
	}
	catch (std::exception& e)
	{
		return LogManager::ReportExceptionAsCOMError(CLSID_Content, e);
	}
	return S_OK;
}

HRESULT __stdcall CWorkspace::SaveToFile(BSTR path)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	try
	{
		std::ofstream stream;
		stream.open(CStringA(path), std::ios::out | std::ios::binary);
		RBX::DataModel::Lock lock(dataModel);
		return write(writeXmlModel().get(), stream);
	}
	catch (const std::exception& e)
	{
		return LogManager::ReportCOMError(CLSID_Workspace, e.what(), 0);
	}
}

HRESULT __stdcall CWorkspace::SaveSelectionToFile(BSTR path)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	std::ofstream stream;
	stream.open(CStringA(path), std::ios::out | std::ios::binary);
	RBX::DataModel::Lock lock(dataModel);
	write(writeXmlSelection().get(), stream);
	return S_OK;
}

HRESULT __stdcall CWorkspace::Close()
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	cleanup();
	return S_OK;
}

void CWorkspace::insert(RBX::ContentId id, bool tree)
{
	std::auto_ptr<std::istream> content(
	    RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get())->getContent(id));
	insert(*content, tree);
}

HRESULT __stdcall CWorkspace::Insert(BSTR url)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	try
	{
		HRESULT result = validateWorkspaceSiteUrl(url);
		if (result)
		{
			CStringA message;
			message.Format("Untrusted Url: %s", CStringA(url));
			return LogManager::ReportCOMError(CLSID_Workspace, message, result);
		}
		insert(RBX::ContentId(CStringA(url)), false);
		return S_OK;
	}
	catch (const std::exception& e)
	{
		return LogManager::ReportCOMError(CLSID_Workspace, e.what(), 0);
	}
}

namespace ATL
{
	HRESULT __stdcall AtlReportError(REFCLSID, const char*, DWORD, const char*, REFIID, HRESULT);
}

// Reports a COM error and throws it as an OLE exception.
__declspec(noreturn) void __cdecl raiseWorkspaceError(HRESULT hr, REFCLSID context)
{
	char buffer[1024];
	COleException* e = new COleException;
	e->m_sc = E_NOTIMPL;
	e->GetErrorMessage(buffer, 1024, 0);
	ATL::AtlReportError(context, buffer, 0, NULL, IID_NULL, hr);
	throw e;
}

#define CHECK_RESULT(expr, line) \
	((void)(!(expr) || \
	    (reportWorkspaceHResult(1, (expr), ".\\Workspace.cpp", line), \
	        raiseWorkspaceError((expr), CLSID_Workspace), 0)))

HRESULT __stdcall CWorkspace::Write(IContent** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	try
	{
		ATL::CComObject<CContent>* object;
		{
			ATL::CComObject<CContent>* created;
			CHECK_RESULT(ATL::CComObject<CContent>::CreateInstance(&created), 300);
			__assume(created != 0);
			IContent* content = created;
			__assume(content != 0);
			object = static_cast<ATL::CComObject<CContent>*>(content);
		}
		CHECK_RESULT(write(writeXmlModel().get(), object->stream), 304);
		ATL::CComPtr<IContent> holder(object);
		CHECK_RESULT(holder.CopyTo(result), 308);
	}
	catch (const std::exception& e)
	{
		return LogManager::ReportCOMError(CLSID_Workspace, e.what(), 0);
	}
	catch (CException* e)
	{
		HRESULT hr = COleException::Process(e);
		e->Delete();
		return hr;
	}
	return S_OK;
}

HRESULT __stdcall CWorkspace::WriteSelection(IContent** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	try
	{
		ATL::CComObject<CContent>* object;
		{
			ATL::CComObject<CContent>* created;
			CHECK_RESULT(ATL::CComObject<CContent>::CreateInstance(&created), 331);
			__assume(created != 0);
			IContent* content = created;
			__assume(content != 0);
			object = static_cast<ATL::CComObject<CContent>*>(content);
		}
		CHECK_RESULT(write(writeXmlSelection().get(), object->stream), 334);
		ATL::CComPtr<IContent> holder(object);
		CHECK_RESULT(holder.CopyTo(result), 338);
	}
	catch (const std::exception& e)
	{
		return LogManager::ReportCOMError(CLSID_Workspace, e.what(), 0);
	}
	catch (CException* e)
	{
		HRESULT hr = COleException::Process(e);
		e->Delete();
		return hr;
	}
	return S_OK;
}

HRESULT __stdcall CWorkspace::ExecScript(BSTR script, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	BSTR original = script;
	std::string text(static_cast<const char*>(CStringA(original)));
	if (RBX::ContentProvider::isUrl(text))
		return ExecUrlScript(original, a, b, c, d, result);
	return execScript(text.c_str(), a, b, c, d, result);
}

HRESULT __stdcall CWorkspace::ExecUrlScript(BSTR url, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result)
{
	try
	{
		AFX_MANAGE_STATE(AfxGetAppModuleState());
		std::ostringstream stream;
		try
		{
			CStringA path(url);
			std::auto_ptr<std::istream> content(RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get())
			        ->getContent(RBX::ContentId((const char*)path)));
			boost::iostreams::copy(*content, stream, 4096);
		}
		catch (std::exception& e)
		{
			std::string message = G3D::format("Failed to get URL, %s", e.what());
			return LogManager::ReportCOMError(CLSID_Workspace, message.c_str(), 0);
		}
		return execScript(stream.str().c_str(), a, b, c, d, result);
	}
	catch (CException* e)
	{
		char buffer[255];
		e->GetErrorMessage(buffer, 255);
		std::string message = G3D::format("CException %s", buffer);
		return LogManager::ReportCOMError(CLSID_Workspace, message.c_str(), 0);
	}
	catch (ATL::CAtlException e)
	{
		std::string message = G3D::format("CAtlException %d", e.m_hr);
		return LogManager::ReportCOMError(CLSID_Workspace, message.c_str(), 0);
	}
	catch (...)
	{
		return LogManager::ReportCOMError(CLSID_Workspace, "Unexpected exception", 0);
	}
}

HRESULT CWorkspace::execScript(const char* script, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result)
{
	HRESULT hr = checkSite();
	if (hr)
		return hr;
	try
	{
		RBX::DataModel::Lock lock(dataModel);
		LuaArgs args;
		args.push(a);
		args.push(b);
		args.push(c);
		args.push(d);
		std::auto_ptr<RBX::Reflection::ValueCollection> ret =
		    getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
		        RBX::Security::TrustedCOM, script, 0, args.values);
		if (result)
			*result = makeSafeArray(ret.get());
		return S_OK;
	}
	catch (std::exception& e)
	{
		std::string s(script);
		std::string msg = G3D::format("DoExecScript failed because %s.  %s", e.what(), s.substr(0, 64).c_str());
		hr = LogManager::ReportCOMError(CLSID_Workspace, msg.c_str(), 0);
	}
	return hr;
}

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance);

// Serialises the selected objects to a new XML tree.
std::auto_ptr<XmlElement> CWorkspace::writeXmlSelection()
{
	std::auto_ptr<XmlElement> result(SerializerV2::newRootElement());
	RBX::DataModel::Lock lock(dataModel);
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(dataModel ? dataModel->getWorkspace() : 0);
	std::for_each(
	    selection->selection->begin(), selection->selection->end(), boost::bind(&collectSelection, result.get(), _1));
	return result;
}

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

// INFERRED: noinline, checkSite calls these out of line in the shipped code.
HRESULT validateWorkspaceSiteUrl(const wchar_t* url)
{
	return RBX::Http::trustCheck(CString(url)) ? S_OK : E_FAIL;
}

// Rejects URLs from the untrusted zone, then validates the site address.
__declspec(noinline) HRESULT validateWorkspaceSiteZone(const wchar_t* url, DWORD zone)
{
	if (zone == URLZONE_UNTRUSTED)
		return E_FAIL;
	return validateWorkspaceSiteUrl(url);
}
