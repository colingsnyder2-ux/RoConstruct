// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "util/NativeContentProvider.h"
#include "CContent.h"
#include <boost/iostreams/copy.hpp>
#include "CWebToolbox.h"
#include "script/ScriptContext.h"
#include "LuaArgs.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "v8xml/SerializerV2.h"

extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID workspaceSiteErrorContext;

HRESULT __stdcall CWorkspace::SaveToFile(BSTR path) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    try {
        std::ofstream stream;
        stream.open(CStringA(path), std::ios::out | std::ios::binary);
        RBX::DataModel::Lock lock(dataModel);
        return write(writeXmlModel().get(), stream);
    } catch (const std::exception& e) {
        return reportWorkspaceSiteError(workspaceSiteErrorContext, e.what(), 0);
    }
}

HRESULT __stdcall CWorkspace::SaveSelectionToFile(BSTR path) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    std::ofstream stream;
    stream.open(CStringA(path), std::ios::out | std::ios::binary);
    RBX::DataModel::Lock lock(dataModel);
    write(writeXmlSelection().get(), stream);
    return S_OK;
}

HRESULT __stdcall CWorkspace::Close() {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    cleanup();
    return S_OK;
}

extern HRESULT validateWorkspaceSiteUrl(const wchar_t*);
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID workspaceSiteErrorContext;

void CWorkspace::insert(RBX::ContentId id, bool tree) {
    std::auto_ptr<std::istream> content(RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get())->getContent(id));
    insert(*content, tree);
}

HRESULT __stdcall CWorkspace::Insert(BSTR url) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    try {
        HRESULT result = validateWorkspaceSiteUrl(url);
        if (result) {
            CStringA message;
            message.Format("Untrusted Url: %s", CStringA(url));
            return reportWorkspaceSiteError(workspaceSiteErrorContext, message, result);
        }
        insert(RBX::ContentId(CStringA(url)), false);
        return S_OK;
    } catch (const std::exception& e) {
        return reportWorkspaceSiteError(workspaceSiteErrorContext, e.what(), 0);
    }
}

extern const CLSID workspaceSiteErrorContext;
extern void __cdecl reportWorkspaceHResult(int, HRESULT, const char*, int);
extern __declspec(noreturn) void __cdecl raiseWorkspaceError(HRESULT, REFCLSID);
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);

#define CHECK_RESULT(expr, line) ((void)(!(expr) || (reportWorkspaceHResult(1, (expr), ".\\Workspace.cpp", line), raiseWorkspaceError((expr), workspaceSiteErrorContext), 0)))

HRESULT __stdcall CWorkspace::Write(IContent** result) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    try {
        ATL::CComObject<CContent>* object;
        {
            ATL::CComObject<CContent>* p;
            CHECK_RESULT(ATL::CComObject<CContent>::CreateInstance(&p), 300);
            __assume(p != 0);
            IContent* q = p;
            __assume(q != 0);
            object = static_cast<ATL::CComObject<CContent>*>(q);
        }
        CHECK_RESULT(write(writeXmlModel().get(), object->stream), 304);
        ATL::CComPtr<IContent> p(object);
        CHECK_RESULT(p.CopyTo(result), 308);
    } catch (const std::exception& e) {
        return reportWorkspaceSiteError(workspaceSiteErrorContext, e.what(), 0);
    } catch (CException* e) {
        HRESULT hr = COleException::Process(e);
        e->Delete();
        return hr;
    }
    return S_OK;
}

HRESULT __stdcall CWorkspace::WriteSelection(IContent** result) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    try {
        ATL::CComObject<CContent>* object;
        {
            ATL::CComObject<CContent>* p;
            CHECK_RESULT(ATL::CComObject<CContent>::CreateInstance(&p), 331);
            __assume(p != 0);
            IContent* q = p;
            __assume(q != 0);
            object = static_cast<ATL::CComObject<CContent>*>(q);
        }
        CHECK_RESULT(write(writeXmlSelection().get(), object->stream), 334);
        ATL::CComPtr<IContent> p(object);
        CHECK_RESULT(p.CopyTo(result), 338);
    } catch (const std::exception& e) {
        return reportWorkspaceSiteError(workspaceSiteErrorContext, e.what(), 0);
    } catch (CException* e) {
        HRESULT hr = COleException::Process(e);
        e->Delete();
        return hr;
    }
    return S_OK;
}

HRESULT __stdcall CWorkspace::ExecScript(BSTR script, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    BSTR original = script;
    std::string text(static_cast<const char*>(CStringA(original)));
    if (RBX::ContentProvider::isUrl(text))
        return ExecUrlScript(original, a, b, c, d, result);
    return execScript(text.c_str(), a, b, c, d, result);
}

extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID workspaceSiteErrorContext;

HRESULT __stdcall CWorkspace::ExecUrlScript(BSTR url, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result) {
    try {
        AFX_MANAGE_STATE(AfxGetAppModuleState());
        std::ostringstream stream;
        try {
            CStringA path(url);
            std::auto_ptr<std::istream> content(RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get())->getContent(RBX::ContentId((const char*)path)));
            boost::iostreams::copy(*content, stream, 4096);
        } catch (std::exception& e) {
            std::string message = G3D::format("Failed to get URL, %s", e.what());
            return reportWorkspaceSiteError(workspaceSiteErrorContext, message.c_str(), 0);
        }
        return execScript(stream.str().c_str(), a, b, c, d, result);
    } catch (CException* e) {
        char buffer[255];
        e->GetErrorMessage(buffer, 255);
        std::string message = G3D::format("CException %s", buffer);
        return reportWorkspaceSiteError(workspaceSiteErrorContext, message.c_str(), 0);
    } catch (ATL::CAtlException e) {
        std::string message = G3D::format("CAtlException %d", e.m_hr);
        return reportWorkspaceSiteError(workspaceSiteErrorContext, message.c_str(), 0);
    } catch (...) {
        return reportWorkspaceSiteError(workspaceSiteErrorContext, "Unexpected exception", 0);
    }
}

CString applicationBaseUrl();

void CWebToolbox::showPage(int page)
{
    CString url;
    url.Format("%s/IDE/ClientToolbox.aspx?Category=%d", static_cast<LPCSTR>(applicationBaseUrl()), page);
    Navigate(static_cast<LPCSTR>(url));
}

template class ATL::CComPtrBase<IContent>;

typedef char LuaArgsSizeCheck[sizeof(LuaArgs) == 24 ? 1 : -1];
typedef char LuaValueSizeCheck[sizeof(RBX::Reflection::Value) == 8 ? 1 : -1];

extern SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection*);

HRESULT CWorkspace::execScript(const char* script, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result) {
    HRESULT hr = checkSite();
    if (hr)
        return hr;
    try {
        RBX::DataModel::Lock lock(dataModel);
        LuaArgs args;
        args.push(a);
        args.push(b);
        args.push(c);
        args.push(d);
        std::auto_ptr<RBX::Reflection::ValueCollection> ret = getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
            RBX::Security::TrustedCOM,
            script,
            0,
            args.values);
        if (result)
            *result = makeSafeArray(ret.get());
        return S_OK;
    } catch (std::exception& e) {
        std::string s(script);
        std::string msg = G3D::format("DoExecScript failed because %s.  %s", e.what(), s.substr(0, 64).c_str());
        hr = reportWorkspaceSiteError(workspaceSiteErrorContext, msg.c_str(), 0);
    }
    return hr;
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Reflection::Value> >;
template class std::auto_ptr<std::vector<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> > >;
template class std::vector<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >;

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance);

std::auto_ptr<XmlElement> CWorkspace::writeXmlSelection()
{
	std::auto_ptr<XmlElement> result(SerializerV2::newRootElement());
	RBX::DataModel::Lock lock(dataModel);
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(dataModel ? dataModel->getWorkspace() : 0);
	std::for_each(
	    selection->selection->begin(), selection->selection->end(), boost::bind(&collectSelection, result.get(), _1));
	return result;
}

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance)
{
	if (XmlElement* node = instance->write())
		root->addChild(node);
}
