// Inactive native 2008-06 DHTMLWindow (native-headers/AppLeaves2008/DHTMLWindow2008.h): the reflected members of the
// DHTMLWindowService translation unit, their descriptors and DHTMLWindowService::askAddChild. The service itself and
// the Marshaller registry of the same unit stay in AppLeaves2008DHTMLWindowService.cpp.
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"   // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include <boost/bind.hpp>
#include <stdexcept>
#include <G3D/format.h>

char sDHTMLWindow[] = "HtmlWindow";   // 0092c204

bool DHTMLWindow::showAllowed;        // 0096cc49
Marshaller* htmlMarshaller;           // 0096cc4c (stored by initializeHtmlMarshaller 0041bc40)

// 00416e60: slot 2 of the DHTMLWindowService vtable 0080efd4.
bool DHTMLWindowService::askAddChild(const RBX::Instance* instance) const
{
    return dynamic_cast<const DHTMLWindow*>(instance) != 0;
}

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
        // The std::string object itself goes through the ellipsis (the original copies its 7 dwords with rep movsd
        // at 0041d187 before calling G3D::format 00509b10).
        throw std::runtime_error(G3D::format("Instance does not have property %s", property));
    const RBX::Reflection::PropertyDescriptor& descriptor = (*iter).getDescriptor();
    htmlMarshaller->post(boost::bind(&DHTMLWindow::doBind, RBX::shared_from(this), object, boost::cref(descriptor),
                                     htmlElementId));
}

namespace RBX
{
	namespace Reflection
	{
		// BoundFuncDesc constructors reflection/reflection.h declares without a body; the descriptors below are
		// their only DHTMLWindow instances (0041be50 Navigate, 0041c220 Resize, 0041c4b0 Bind).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 1>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 1>::Arg1 default1,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1)
		{
			declareSignature(arg1Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 2>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(),
			  default2()
		{
			declareSignature(arg1Name, arg2Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 3>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 3>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			const char* arg3Name,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(),
			  default2(),
			  default3()
		{
			declareSignature(arg1Name, arg2Name, arg3Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::declareSignature(const char* arg1Name, const char* arg2Name, const char* arg3Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
		}

#ifdef NATIVE_DHTMLWINDOW_PENDING
		// 0041c610: the arguments go through a separate call<void> member (0041c560, ret 0x14) that the 3-argument
		// specialization of reflection/reflection.h does not declare yet (pending header proposal).
		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			call<typename result_type>(o, arguments.returnValue, arg1, arg2, arg3);
		}
#endif
	}
}

// 0041b660: doWithView with CLuaHtmlView::unbindAll 0042b5f0. The boost::function1<void, CLuaHtmlView*> built from the
// member pointer keeps it raw in the small buffer (Boost 1.35 member_ptr_tag): manager 00417850 reports typeid
// .P8CLuaHtmlView@@AEXXZ (0092c290) and the invoker 0041a080 copies it with the static vtable 0080ec90, hence the
// /I{headers}/boost-function-pod-vtable-memptr profile on the flags line (batch 43: +24 exact, none lost).
void DHTMLWindow::unbind()
{
    htmlMarshaller->post(boost::bind(&DHTMLWindow::doWithView, RBX::shared_from(this), &CLuaHtmlView::unbindAll));
}

// The workers. Each takes the view lock (do_lock 00563090 / do_unlock 005630e0 on this + 0x130) and does nothing
// when the view pointer (+0x13c) is null.

// 00417a10
void DHTMLWindow::doShow()
{
    boost::recursive_mutex::scoped_lock lock(viewLock);
    if (view)
    {
        view->GetParentFrame()->CenterWindow();
        view->GetParentFrame()->ShowWindow(SW_SHOW);
    }
}

// 00417aa0
void DHTMLWindow::doResize(int x, int y)
{
    boost::recursive_mutex::scoped_lock lock(viewLock);
    if (view)
        view->GetParentFrame()->SetWindowPos(NULL, 0, 0, x, y, SWP_NOMOVE | SWP_NOZORDER);
}

// 00417b40 (ret 0x24): FunctionRef::operator= 00594310 on [view + 0xfc] + 0x14, then ~FunctionRef 00594470.
void DHTMLWindow::doSetCallback(RBX::Lua::FunctionRef function)
{
    boost::recursive_mutex::scoped_lock lock(viewLock);
    if (view)
        view->callback->function = function;
}

// 00417bd0
void DHTMLWindow::doNavigate(std::string url)
{
    boost::recursive_mutex::scoped_lock lock(viewLock);
    if (view)
        view->Navigate(url.c_str());
}

// 00417c70: CLuaHtmlView::setBody 0042ae50.
void DHTMLWindow::doSetBody(std::string html)
{
    boost::recursive_mutex::scoped_lock lock(viewLock);
    if (view)
        view->setBody(html.c_str());
}

// 00417d10 (ret 0x28): CLuaHtmlView::bindElement 0042c8c0.
void DHTMLWindow::doBind(boost::shared_ptr<RBX::Instance> object, const RBX::Reflection::PropertyDescriptor& property,
                         std::string htmlElementId)
{
    boost::recursive_mutex::scoped_lock lock(viewLock);
    if (view)
        view->bindElement(object, property, htmlElementId.c_str());
}

// 004185c0
void DHTMLWindow::doWithView(boost::function1<void, CLuaHtmlView*> function)
{
    boost::recursive_mutex::scoped_lock lock(viewLock);
    if (view)
        function(view);
}

using namespace RBX;

// Dynamic initializers 007eed70..007eef20, in this order (each registers its atexit destructor).
static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_Navigate(&DHTMLWindow::navigate, "Navigate", "url", "about:blank", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096cc50
static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_SetBody(&DHTMLWindow::setBody, "SetBody", "html", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096cc98
static Reflection::BoundFuncDesc<DHTMLWindow, void(Lua::FunctionRef), 1> func_SetCallback(&DHTMLWindow::setCallback, "SetCallback", "function", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096cce0
static Reflection::BoundFuncDesc<DHTMLWindow, void(int, int), 2> func_Resize(&DHTMLWindow::resize, "Resize", "x", "y", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096cd28
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Show(&DHTMLWindow::show, "Show", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096cd78
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Close(&DHTMLWindow::close, "Close", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096cdb8
static Reflection::BoundFuncDesc<DHTMLWindow, void(boost::shared_ptr<Instance>, std::string, std::string), 3> func_Bind(&DHTMLWindow::bind, "Bind", "object", "property", "htmlElementId", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096cdf8
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Unbind(&DHTMLWindow::unbind, "Unbind", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0096ce50
static Reflection::SignalDesc<DHTMLWindow, void(std::string)> event_DocumentComplete("DocumentComplete", "url");   // 0096ce90

#include <stddef.h>

// Layout probes (mov eax, imm32; ret) read by tests/record_native_app_leaves2008_dhtml.py.

// DHTMLWindow: members right after Instance (sizeof 0x130). Every worker (00417a10..004185c0) locks the
// recursive_mutex at this + 0x130 and reads the CLuaHtmlView* at this + 0x13c.
struct DHTMLWindowLayout
{
    static int instanceSize() { return sizeof(RBX::Instance); }
    static int viewLock() { return offsetof(DHTMLWindow, viewLock); }
    static int view() { return offsetof(DHTMLWindow, view); }
    static int lockSize() { return sizeof(boost::recursive_mutex); }
};
int nativeDHTMLWindowInstanceSize() { return DHTMLWindowLayout::instanceSize(); }
int nativeDHTMLWindowViewLockOffset() { return DHTMLWindowLayout::viewLock(); }
int nativeDHTMLWindowViewOffset() { return DHTMLWindowLayout::view(); }
int nativeDHTMLWindowLockSize() { return DHTMLWindowLayout::lockSize(); }
// Member pointers to DHTMLWindow are 8 bytes (function + this adjustment): every BoundFuncDesc initializer pushes
// the function address and a 0 adjustment, and execute 0041c450 calls [desc + 0x38] with this + [desc + 0x3c].
int nativeDHTMLWindowMemberPointerSize() { return sizeof(&DHTMLWindow::show); }

// Inactive native 2008-06 recovery: the ATL template instances of the CContent COM unit inside the application range
// 00414000..00418000 (tests/record_native_app_unit414.py, receipt app-unit414-working.json).
//
// Only ATL templates whose arguments name CContent (or its IID_IContent / LIBID_RobloxLib interface map) are
// instantiated here, so no other translation unit can emit them. The class comes from the committed
// native-headers/CContent.h (included read-only): CComObject<CContent> is 0x94 bytes (CreateInstance pushes 0x94 to
// operator new at 00416b05), the stringstream is at +0xc, and the vtables are 0080eabc / 0080ea98
// (CComObject<CContent>), 0080eb4c (CComAggObject<CContent>) and 0080eb38 / 0080eb14 (CComContainedObject<CContent>),
// each named by its RTTI complete-object locator. CContent::Upload 004166a0 is recovered by CContentUpload.cpp.
// Profile: document-swap flags, VS2008 RTM 21022 (as tests/record_native_content_factory.py).
#include <afxwin.h>
#include "CContent.h"

// Vtables and members: QueryInterface 00416900 (+ adjustor 00416920), Release 004168d0 (+ adjustor 00416930), the
// AddRef adjustor 00416940, the scalar deleting destructor 00416950, and the IDispatchImpl<IContent> members
// GetTypeInfo 004169d0, GetIDsOfNames 00416a30, Invoke 00416a60 with ISupportErrorInfoImpl::InterfaceSupportsErrorInfo
// 00416880 (all through vtable 0080ea98 / 0080eabc).
template class ATL::CComObject<CContent>;
// Constructor 00416bb0, QueryInterface 00416c30, destructor 00416ca0, scalar deleting destructor 00416d00.
template class ATL::CComAggObject<CContent>;
// The IDispatch adjustor thunks 004169a0 / 004169b0 / 004169c0 of vtable 0080eb14.
template class ATL::CComContainedObject<CContent>;
// CComCreator<CComObject<CContent>>::CreateInstance 00416ac0 (+ catch funclet 00416b89),
// CComCreator<CComAggObject<CContent>>::CreateInstance 00416d20 (+ catch funclet 00416dbe) and the
// CComCreator2 dispatcher 00416df0 (DECLARE_AGGREGATABLE of CComCoClass<CContent, &CLSID_Content>).
template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator<ATL::CComAggObject<CContent> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator2<ATL::CComCreator<ATL::CComObject<CContent> >,
                                          ATL::CComCreator<ATL::CComAggObject<CContent> > >::CreateInstance(void*, REFIID,
                                                                                                          LPVOID*);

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
    frame->Create(windowClass.lpszClassName, "ROBLOX", WS_OVERLAPPEDWINDOW,
                  CFrameWnd::rectDefault, NULL, NULL, 0, NULL);
}

#include <string>

extern std::string g_00970b88; // INFERRED: global version string at 0x970b88 (std::string, assigned via MSVCP90 operator=(const char*))

extern "C" void fn_0049eb30();
extern "C" void fn_0049eba0();
extern "C" void fn_00491360();
extern "C" void fn_0049a8a0();
extern "C" void fn_0049ec10();
extern "C" void fn_0049ec80();
extern "C" void fn_0049e890();

void __cdecl nativeSetVersion(const char* version)
{
    g_00970b88 = version;
    fn_0049eb30();
    fn_0049eba0();
    fn_00491360();
    fn_0049a8a0();
    fn_0049ec10();
    fn_0049ec80();
    fn_0049e890();
}

// 0042b330: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

void __cdecl f(void *a, void *b)
{
	typedef void (__cdecl *Fn)(void *, void *, void *);
	void **p = (void **)a;
	Fn fn = (Fn)p[0];
	fn(b, p[1], p[2]);
}

// INFERRED: sub_00449d20 (placeholder name for 00449d20 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "CAboutRobloxDialog.h"

void sub_00449d20()
{
    CAboutRobloxDialog dlg(NULL);
    dlg.DoModal();
}
