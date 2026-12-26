// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CUploadPlaceDialog.h"
#include "CRobloxDoc.h"
#include "CMainFrame.h"
#include "StandardVerbs.h"
#include "NativeExitCommand.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Selection.h"
#include "LogManager.h"
#include "LuaFunctionCom2008.h"

// 0046ab60: ATL/base constructors and both shared owners initialize themselves.
CWorkspace::CWorkspace() {}

// 0046a940: return the retained DataModel owner by value.
boost::shared_ptr<RBX::DataModel> CWorkspace::getDataModel()
{
	return dataModel;
}

// 0046ab90: serialize DataModel children under its native lock.
std::auto_ptr<XmlElement> CWorkspace::writeXmlModel()
{
	std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
	RBX::DataModel::Lock lock(dataModel);
	getDataModel()->writeChildren(root.get());
	return root;
}

// 0046b0e0: detach typed notifier listeners before releasing owners.

RBX::Workspace* CWorkspace::getWorkspace()
{
	if (dataModel)
		return dataModel->getWorkspace();
	return 0;
}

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

template class ATL::IDispatchImpl<IWorkspace, &IID_IWorkspace, &LIBID_RobloxLib, 1, 2, ATL::CComTypeInfoHolder>;
template class ATL::IObjectWithSiteImpl<CWorkspace>;
template class RBX::Listener<RBX::Workspace, RBX::DrawChanged>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Workspace, RBX::DrawChanged>*,
    std::allocator<RBX::Listener<RBX::Workspace, RBX::DrawChanged>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Workspace, RBX::DrawChanged>*,
    std::allocator<RBX::Listener<RBX::Workspace, RBX::DrawChanged>*> >;

// ---- merged from CWorkspace_FinalRelease.cpp ----
// declares ("INFERRED: 0046b740 tail-jumps to cleanup 0046b0e0") and no unit defined: the ATL FinalRelease hook a
void CWorkspace::FinalRelease()
{
	cleanup();
}

typedef boost::detail::tss_adapter<ThreadLogManager> F;

// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_FunctorInst_0042a330_1(F g)
{
	boost::function1<void, void*, std::allocator<boost::function_base> > f(g);
}

void CWorkspace::onEvent(const RBX::Workspace*, RBX::DrawChanged)
{
	runService->invalidateRunViews();
}

void CWorkspace::onEvent(const RBX::Selection*, RBX::SelectionChanged)
{
	runService->invalidateRunViews();
}

HRESULT CWorkspace::FinalConstruct()
{
	dataModel = RBX::DataModel::createDataModel(true);
	RBX::DataModel::Lock lock(dataModel);
	runService = RBX::shared_from(dataModel->create<RBX::RunService>());
	RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::connect(dataModel->getWorkspace(), this);
	// 0046b5c0 calls ServiceProvider::create<Selection>, not find.
	RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::connect(dataModel->create<RBX::Selection>(), this);
	return S_OK;
}

CLuaFunction::CLuaFunction() : identity() {}

// 0042b330

void __cdecl f(void* a, void* b)
{
	typedef void(__cdecl * Fn)(void*, void*, void*);
	void** p = (void**)a;
	Fn fn = (Fn)p[0];
	fn(b, p[1], p[2]);
}

// 0042a3d0: boost machinery instantiated for the functor whose typeid the binary names here
typedef boost::detail::tss_adapter<ThreadLogManager> F;

template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CLuaFunction> >::CreateInstance(void*, REFIID, LPVOID*);
template class ATL::CComObject<CLuaFunction>;
template boost::thread_specific_ptr<ThreadLogManager>::thread_specific_ptr();

struct LaneDummy
{
	~LaneDummy();
	void g();
}; // defs in LaneDummy.cpp (separate TU: defining here perturbs write() EH numbering)

__forceinline void lane_swallow(bool b)
{
	if (b)
	{
		LaneDummy d;
		d.g();
	}
}

HRESULT CWorkspace::write(XmlElement* element, std::ostream& stream)
{
	lane_swallow(false);
	TextXmlWriterWithEmbeddedContent writer(
	    dataModel ? RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get()) : 0, stream);
	writer.serialize(element);
	return S_OK;
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::ContentId> >;
template class std::_Tree<
    std::_Tset_traits<RBX::ContentId, std::less<RBX::ContentId>, std::allocator<RBX::ContentId>, 0> >;
template class std::allocator<RBX::ContentId>;
template class std::allocator<std::_Tree_nod<
    std::_Tset_traits<RBX::ContentId, std::less<RBX::ContentId>, std::allocator<RBX::ContentId>, 0> >::_Node*>;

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

extern const IID IID_IWorkspace = {0x0730c3c6, 0x092d, 0x4f45, {0xb8, 0xb9, 0xbd, 0xeb, 0x82, 0xde, 0x1c, 0x7b}};
extern const IID LIBID_RobloxLib = {0x03e1c8ed, 0xc1c6, 0x47bf, {0xb9, 0xb9, 0xa3, 0x7b, 0x67, 0x73, 0x18, 0xdd}};
extern const CLSID CLSID_Workspace = {0xabb1fabf, 0xe42e, 0x45b8, {0x81, 0xb4, 0x39, 0xb1, 0xcf, 0x16, 0x01, 0x42}};

CString applicationBaseUrl();

CUploadPlaceDialog::CUploadPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/Game/Upload.aspx", parent)
{
}

void ExitCommand::doIt(RBX::IDataState*)
{
	CMainFrame* frame = static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
	if (frame->state104)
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

void CWorkspace::load(std::istream& stream)
{
	RBX::DataModel::Lock lock(dataModel);
	SerializerV2 serializer;
	serializer.load(stream, dataModel.get());
	(dataModel ? dataModel->getWorkspace() : NULL)->joinAllHack();
}

typedef HRESULT(WINAPI* WorkspaceFactory)(ATL::CComObject<CWorkspace>**);
WorkspaceFactory nativeWorkspaceFactory = &ATL::CComObject<CWorkspace>::CreateInstance;

HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown*)
{
	return ATL::CComObject<CWorkspace>::CreateInstance(result);
}

// ---- merged from Content.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include "CContent.h"
#include "util/Http.h"

typedef char HttpSizeCheck[sizeof(RBX::Http) == 0x38 ? 1 : -1];

extern HRESULT validateWorkspaceSiteUrl(const wchar_t*);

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

namespace RBX
{
	template const Name& Name::declare<sContentProvider>();
}

template boost::shared_ptr<RBX::ContentProvider> RBX::Creatable<RBX::Instance>::create<RBX::ContentProvider>();

template class boost::shared_ptr<RBX::ContentProvider>;

extern const IID IID_IContent = {0xd63f927a, 0x1170, 0x4239, {0x9c, 0x1d, 0x06, 0xe8, 0xa6, 0x58, 0xf3, 0x00}};
extern const CLSID CLSID_Content = {0x19821fdd, 0x546e, 0x4284, {0xa9, 0x25, 0xb2, 0xc5, 0xd7, 0xcc, 0x30, 0x84}};
