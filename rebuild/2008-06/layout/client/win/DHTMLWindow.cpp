// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "CContent.h"
#include "Network/Client2008.h"
#include "reflection/reflection.inl"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h" // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include "v8datamodel/Workspace.h"

char sDHTMLWindowService[] = "HtmlService"; // 0092c1f8

static std::map<DWORD, Marshaller*> marshallers; // 0096cec4 (initializer 007eef40, atexit 007fa640)
static boost::recursive_mutex marshallersLock;   // 0096cee4 (initializer 007eef70, atexit 007fa610)

// 0041b6f0 (locks 0096cee4, GetCurrentThreadId, marshallers.find 00451600 on 0096cec4)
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

void Marshaller::post(boost::function0<void> function)
{
	{
		boost::mutex::scoped_lock lock(mutex);
		queue.push_back(function);
	}
	::PostMessage(m_hWnd, 0x465, 0, 0);
}

void Marshaller::OnFinalMessage(HWND)
{
	delete this;
}

// 004495a0: register the application window class and create its MFC frame.
void nativeInitializeCom()
{
	WNDCLASS windowClass;
	windowClass.style = CS_HREDRAW | CS_VREDRAW;
	windowClass.lpfnWndProc = DefWindowProc;
	windowClass.cbClsExtra = 0;
	windowClass.cbWndExtra = 0;
	windowClass.hInstance = AfxGetModuleState()->m_hCurrentInstanceHandle;
	windowClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	windowClass.hbrBackground = NULL;
	windowClass.lpszMenuName = "Menu";
	windowClass.lpszClassName = "ROBLOX-ATOM";
	RegisterClass(&windowClass);
	CFrameWnd* frame = static_cast<CFrameWnd*>(RUNTIME_CLASS(CFrameWnd)->CreateObject());
	frame->Create(
	    windowClass.lpszClassName, "ROBLOX", WS_OVERLAPPEDWINDOW, CFrameWnd::rectDefault, NULL, NULL, 0, NULL);
}

char sDHTMLWindow[] = "HtmlWindow"; // 0092c204

bool DHTMLWindow::showAllowed; // 0096cc49
Marshaller* htmlMarshaller;    // 0096cc4c (stored by initializeHtmlMarshaller 0041bc40)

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

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 1>::FunctionSig function, const char* name, const char* arg1Name,
		    typename BoundFuncDesc<Class, Function, 1>::Arg1 default1, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(default1)
		{
			declareSignature(arg1Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2()
		{
			declareSignature(arg1Name, arg2Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 3>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 3>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3()
		{
			declareSignature(arg1Name, arg2Name, arg3Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::declareSignature(
		    const char* arg1Name, const char* arg2Name, const char* arg3Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
		}
	}
}

void DHTMLWindow::unbind()
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doWithView, RBX::shared_from(this), &CLuaHtmlView::unbindAll));
}

void DHTMLWindow::doShow()
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
	{
		view->GetParentFrame()->CenterWindow();
		view->GetParentFrame()->ShowWindow(SW_SHOW);
	}
}

void DHTMLWindow::doResize(int x, int y)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->GetParentFrame()->SetWindowPos(NULL, 0, 0, x, y, SWP_NOMOVE | SWP_NOZORDER);
}

void DHTMLWindow::doSetCallback(RBX::Lua::FunctionRef function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->callback->function = function;
}

void DHTMLWindow::doNavigate(std::string url)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->Navigate(url.c_str());
}

void DHTMLWindow::doSetBody(std::string html)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->setBody(html.c_str());
}

void DHTMLWindow::doBind(boost::shared_ptr<RBX::Instance> object, const RBX::Reflection::PropertyDescriptor& property,
    std::string htmlElementId)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->bindElement(object, property, htmlElementId.c_str());
}

void DHTMLWindow::doWithView(boost::function1<void, CLuaHtmlView*> function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		function(view);
}

using namespace RBX;

static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_Navigate(&DHTMLWindow::navigate, "Navigate",
    "url", "about:blank", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cc50
static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_SetBody(
    &DHTMLWindow::setBody, "SetBody", "html", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cc98
static Reflection::BoundFuncDesc<DHTMLWindow, void(Lua::FunctionRef), 1> func_SetCallback(&DHTMLWindow::setCallback,
    "SetCallback", "function", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cce0
static Reflection::BoundFuncDesc<DHTMLWindow, void(int, int), 2> func_Resize(
    &DHTMLWindow::resize, "Resize", "x", "y", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cd28
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Show(
    &DHTMLWindow::show, "Show", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cd78
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Close(
    &DHTMLWindow::close, "Close", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cdb8
static Reflection::BoundFuncDesc<DHTMLWindow, void(boost::shared_ptr<Instance>, std::string, std::string), 3> func_Bind(
    &DHTMLWindow::bind, "Bind", "object", "property", "htmlElementId",
    Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096cdf8
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Unbind(
    &DHTMLWindow::unbind, "Unbind", Reflection::FunctionDescriptor::NeedTrustedCaller); // 0096ce50
static Reflection::SignalDesc<DHTMLWindow, void(std::string)> event_DocumentComplete(
    "DocumentComplete", "url"); // 0096ce90

void nativeRegisterNames3()
{
	htmlMarshaller = acquireMarshaller();
}

OBJECT_ENTRY_AUTO(CLSID_Content, CContent)

bool DHTMLWindowService::askAddChild(const RBX::Instance* instance) const
{
	return dynamic_cast<const DHTMLWindow*>(instance) != 0;
}
