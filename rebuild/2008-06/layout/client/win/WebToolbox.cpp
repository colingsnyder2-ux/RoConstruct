// WebToolbox.cpp
// CWebToolbox, DHTMLWindow, DHTMLWindowService, and CContent COM host.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _ATL_APARTMENT_THREADED
#include <atlbase.h>
#include <atlcom.h>
#include "CBrowserView.h"
#include "CBrowserDoc.h"
#include <SensAPI.h>
#include "util/Http.h"
#include "CRobloxDoc.h"
#include "LogManager.h"
#include "CChatPrompt.h"
#include "Network/Players.h"
#include "v8datamodel/DataModel.h"
#include "ChatEnter.h"
#include "v8tree/ServiceFind.h"
#include "CSelectionCaption.h"
#include "COutputView.h"
#include <atlenc.h>
#include "CWebToolbox.h"
#include "DHTMLWindow.h"
#include "CContent.h"
#include "Network/Client.h"
#include "LuaHtmlBinder.h" // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include "v8datamodel/Workspace.h"
#include "reflection/Metadata.h"
#include "v8xml/SerializerV2.h"
#include "CInsertObjectDialog.h"
#include "InsertObject.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Sound.h"
#include "ClipboardVerbs.h"
#include <intrin.h>
#include "util/LDrawEntities.h"


IMPLEMENT_DYNCREATE(CWebToolbox, CSecureHtmlView)

BEGIN_MESSAGE_MAP(CWebToolbox, CHtmlView)
ON_WM_GETMINMAXINFO()
ON_WM_SETFOCUS()
ON_WM_MOUSEACTIVATE()
ON_WM_LBUTTONUP()
ON_WM_ACTIVATE()
END_MESSAGE_MAP()

CWebToolbox::CWebToolbox() {}

CWebToolbox::~CWebToolbox() {}

// Loads the toolbox web page.
void CWebToolbox::OnInitialUpdate()
{
	CSecureHtmlView::OnInitialUpdate();
	CString url = applicationBaseUrl() + "/IDE/ClientToolbox.aspx";
	Navigate(url);
}

// Returns focus to the owner window when activated.
void CWebToolbox::OnActivateView(BOOL activate, CView* activateView, CView* deactiveView)
{
	CSecureHtmlView::OnActivateView(activate, activateView, deactiveView);
	if (owner)
		owner->SetFocus();
}

// Exposes the script external object to the page.
HRESULT CWebToolbox::OnGetExternal(LPDISPATCH* dispatch)
{
	if (owner)
		owner->SetFocus();
	CComPtr<IDispatch> result = external;
	return result.CopyTo(dispatch);
}

// Sets browser host UI flags.
HRESULT CWebToolbox::OnGetHostInfo(DOCHOSTUIINFO* info)
{
	HRESULT hr = CSecureHtmlView::OnGetHostInfo(info);
	if (hr == S_OK)
		info->dwFlags |= 0x1844017;
	return hr;
}

// Returns focus to the owner window.
HRESULT CWebToolbox::OnDocWindowActivate(BOOL)
{
	if (owner)
		owner->SetFocus();
	return CSecureHtmlView::OnDocWindowActivate(FALSE);
}

// Returns focus to the owner window.
HRESULT CWebToolbox::OnFrameWindowActivate(BOOL)
{
	if (owner)
		owner->SetFocus();
	return CSecureHtmlView::OnFrameWindowActivate(FALSE);
}

void CWebToolbox::OnGetMinMaxInfo(MINMAXINFO* info)
{
	CSecureHtmlView::OnGetMinMaxInfo(info);
	info->ptMaxSize.y = 50;
}

// Passes focus on to the owner window.
void CWebToolbox::OnSetFocus(CWnd* oldWnd)
{
	CSecureHtmlView::OnSetFocus(oldWnd);
	if (owner)
		owner->SetFocus();
}

// Gives focus to the owner without activating the toolbox.
int CWebToolbox::OnMouseActivate(CWnd*, UINT, UINT)
{
	if (owner)
		owner->SetFocus();
	return MA_NOACTIVATE;
}

// Returns focus to the owner after a click.
void CWebToolbox::OnLButtonUp(UINT flags, CPoint point)
{
	CSecureHtmlView::OnLButtonUp(flags, point);
	if (owner)
		owner->SetFocus();
}

// Returns focus to the owner on activation.
void CWebToolbox::OnActivate(UINT state, CWnd* other, BOOL minimized)
{
	CSecureHtmlView::OnActivate(state, other, minimized);
	if (owner)
		owner->SetFocus();
}

// Opens a toolbox category page.
void CWebToolbox::showPage(int page)
{
    CString url;
    url.Format("%s/IDE/ClientToolbox.aspx?Category=%d", static_cast<LPCSTR>(applicationBaseUrl()), page);
    Navigate(static_cast<LPCSTR>(url));
}

char sDHTMLWindowService[] = "HtmlService";

static std::map<DWORD, Marshaller*> marshallers;
static boost::recursive_mutex marshallersLock;

Marshaller* acquireMarshaller()
{
	boost::recursive_mutex::scoped_lock lock(marshallersLock);
	DWORD threadId = ::GetCurrentThreadId();
	std::map<DWORD, Marshaller*>::iterator iter = marshallers.find(threadId);
	if (iter != marshallers.end())
	{
		iter->second->useCount++;
		return iter->second;
	}
	Marshaller* marshaller = new Marshaller(threadId);
	marshallers[threadId] = marshaller;
	marshaller->useCount++;
	return marshaller;
}

void initializeHtmlMarshaller()
{
	htmlMarshaller = acquireMarshaller();
}

DHTMLWindowService::DHTMLWindowService()
{
	setName("WindowService");
}

Marshaller::Marshaller(DWORD threadId) : useCount(0)
{
	this->threadId = threadId;
	Create(NULL, NULL, NULL, WS_POPUP);
}

Marshaller::~Marshaller() {}

// Runs the next queued function on the UI thread.
LRESULT Marshaller::onExecute(UINT, WPARAM, LPARAM, BOOL&)
{
	try
	{
		boost::function0<void> function;
		{
			boost::mutex::scoped_lock lock(mutex);
			function = queue.front();
			queue.pop_front();
		}
		function();
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
	}
	return 0;
}

// Queues a function and posts a message to run it.
void Marshaller::post(boost::function0<void> function)
{
	{
		boost::mutex::scoped_lock lock(mutex);
		queue.push_back(function);
	}
	::PostMessage(m_hWnd, WM_USER + 0x65, 0, 0);
}

void Marshaller::OnFinalMessage(HWND)
{
	delete this;
}

char sDHTMLWindow[] = "HtmlWindow";

bool DHTMLWindow::showAllowed;
Marshaller* htmlMarshaller;

void DHTMLWindow::close()
{
	setParent(NULL);
}

void DHTMLWindow::show()
{
	if (showAllowed)
		htmlMarshaller->post(boost::bind(&DHTMLWindow::doShow, RBX::shared_from(this)));
}

void DHTMLWindow::resize(int x, int y)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doResize, RBX::shared_from(this), x, y));
}

void DHTMLWindow::setCallback(RBX::Lua::FunctionRef function)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doSetCallback, RBX::shared_from(this), function));
}

void DHTMLWindow::navigate(std::string url)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doNavigate, RBX::shared_from(this), url));
}

void DHTMLWindow::setBody(std::string html)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doSetBody, RBX::shared_from(this), html));
}

// Binds an object's property to an HTML element.
void DHTMLWindow::bind(boost::shared_ptr<RBX::Instance> object, std::string property, std::string htmlElementId)
{
	if (!object)
		throw std::runtime_error("The object to bind to must not be nil");
	RBX::Reflection::PropertyIterator iter = object->findProperty(RBX::Name::lookup(property));
	if (iter == object->properties_end())
		throw std::runtime_error(G3D::format("Instance does not have property %s", property));
	const RBX::Reflection::PropertyDescriptor& descriptor = (*iter).getDescriptor();
	htmlMarshaller->post(
	    boost::bind(&DHTMLWindow::doBind, RBX::shared_from(this), object, boost::cref(descriptor), htmlElementId));
}

void DHTMLWindow::unbind()
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doWithView, RBX::shared_from(this), &CLuaHtmlView::unbindAll));
}

// Centres and shows the window.
void DHTMLWindow::doShow()
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
	{
		view->GetParentFrame()->CenterWindow();
		view->GetParentFrame()->ShowWindow(SW_SHOW);
	}
}

// Resizes the window.
void DHTMLWindow::doResize(int x, int y)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->GetParentFrame()->SetWindowPos(NULL, 0, 0, x, y, SWP_NOMOVE | SWP_NOZORDER);
}

// Sets the script callback for page events.
void DHTMLWindow::doSetCallback(RBX::Lua::FunctionRef function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->callback->function = function;
}

// Navigates the view to a URL.
void DHTMLWindow::doNavigate(std::string url)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->Navigate(url.c_str());
}

// Replaces the page body HTML.
void DHTMLWindow::doSetBody(std::string html)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->setBody(html.c_str());
}

// Binds the property to the element in the view.
void DHTMLWindow::doBind(boost::shared_ptr<RBX::Instance> object, const RBX::Reflection::PropertyDescriptor& property,
    std::string htmlElementId)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->bindElement(object, property, htmlElementId.c_str());
}

// Runs a function on the view if it still exists.
void DHTMLWindow::doWithView(boost::function1<void, CLuaHtmlView*> function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		function(view);
}

using namespace RBX;

static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_Navigate(&DHTMLWindow::navigate, "Navigate",
    "url", "about:blank", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_SetBody(
    &DHTMLWindow::setBody, "SetBody", "html", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(Lua::FunctionRef), 1> func_SetCallback(&DHTMLWindow::setCallback,
    "SetCallback", "function", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(int, int), 2> func_Resize(
    &DHTMLWindow::resize, "Resize", "x", "y", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Show(
    &DHTMLWindow::show, "Show", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Close(
    &DHTMLWindow::close, "Close", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(boost::shared_ptr<Instance>, std::string, std::string), 3> func_Bind(
    &DHTMLWindow::bind, "Bind", "object", "property", "htmlElementId",
    Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Unbind(
    &DHTMLWindow::unbind, "Unbind", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::SignalDesc<DHTMLWindow, void(std::string)> event_DocumentComplete(
    "DocumentComplete", "url");

void acquireHtmlMarshaller()
{
	htmlMarshaller = acquireMarshaller();
}

OBJECT_ENTRY_AUTO(CLSID_Content, CContent)

bool DHTMLWindowService::askAddChild(const RBX::Instance* instance) const
{
	return dynamic_cast<const DHTMLWindow*>(instance) != 0;
}
